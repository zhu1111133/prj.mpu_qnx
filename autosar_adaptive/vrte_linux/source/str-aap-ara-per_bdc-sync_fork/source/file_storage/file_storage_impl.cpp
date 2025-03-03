/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "file_lock.h"
#include "file_state_info.h"
#include "file_storage_impl.h"

#include "persistency/persistency.h"
#include "utils/chrono_measurement.h"
#include "utils/execution_client.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"
#include "utils/serializer.h"
#include "utils/string_helper.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <algorithm>
#include <cstring>
#include <iostream>
#include <memory>
#include <numeric>

namespace file_storage
{

using namespace ara::core;
using namespace ara::per;

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::FileInfo;
using ara::per::PerErrc;

using utils::Deserializer;
using utils::FileSystemHelper;
using utils::GlobalConstants;
using utils::Log;
using utils::PerElementHelper;

using persistency::Persistency;
using pipeline::ExtnOpenMode;

using ara::core::Result;
using ara::per::PerErrc;
using utils::FileSystemHelper;

FileStorageImpl::FileStorageImpl(const config::FileStorage& fsConfig,
                                 std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                                 std::shared_ptr<resource_management::SizeObserver> sizeObserver) noexcept
    : m_fsConfig(fsConfig)
    , m_userDataDirPath(PerElementHelper::getStorageUserDataPath(m_fsConfig.mainDeploymentUri().data()))
    , m_sizeObserver(sizeObserver)
    , m_fileStateInfo(fileStateInfo)
{ }

ara::core::Result<void>
FileStorageImpl::valid() const
{
    return m_error;
}

Result<Vector<String>>
FileStorageImpl::GetAllFileNames() const noexcept
{
    CHRONO_MEASUREMENT;
    auto result = Result<Vector<String>>::FromValue();

    struct dirent** namelist;
    int32_t l_listcount;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat path_stat;
    std::vector<String> list_of_files;
    utils::AbortIfPersistencyNotInitialized();

    l_listcount = scandir(m_userDataDirPath.c_str(), &namelist, 0, alphasort);
    if (l_listcount < 0)
    {
        if (errno == ENOENT)
        {
            // If ENOENT is returned as error, the filestorage directory might not exist yet, so return empty vector
            result = Result<Vector<String>>::FromValue(list_of_files);
        }
        else
        {
            // Otherwise, return an error
            Log.LogError() << "FileStorageImpl::" << __func__ << "scandir failed with errno" << errno;
            result = Result<Vector<String>>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
    else
    {
        for (auto l_count = 0; l_count < l_listcount; l_count++)
        {
            String str(m_userDataDirPath);
            str += PerElementHelper::fileSep;
            str += namelist[l_count]->d_name;
            str += PerElementHelper::fileSep;
            str += PerElementHelper::masterFileName;
            auto statRes = stat(str.c_str(), &path_stat);
            /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
            /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
            if ((statRes == 0) && (S_ISREG(path_stat.st_mode)))
            {
                list_of_files.push_back(namelist[l_count]->d_name);
            }
            free(namelist[l_count]);
        }
        free(namelist);

        result = Result<Vector<String>>::FromValue(list_of_files);
    }
    return result;
}

Result<void>
FileStorageImpl::DeleteFile(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat sb;
    utils::AbortIfPersistencyNotInitialized();
    // Before deleteing check whether file has opened already for file operation and throw
    // kResourceBusy if opened

    auto resolvedKey = resolveKey(fileName);
    if (!acquireFileNameLock(resolvedKey))
    {
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }
    String filePath(resolvedKey);
    if (stat(filePath.c_str(), &sb) == -1)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kFileNotFound);
        // log StorageLocationNotFoundException
    }

    // Calculate the size of the file group to get the negative size to be reserved
    auto sizeResult = calculateFileGroupSize(filePath);
    if (!sizeResult)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    int64_t preSize = static_cast<int64_t>(sizeResult.Value());

    auto rsvResult = reserveStorage(-preSize);
    if (!rsvResult)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // delete the folder containing master and meta files
    auto removeResult = FileSystemHelper::removeRecursive(filePath.c_str());  // change to file system helper
    if (!confirmReservedStorage(rsvResult.Value(), removeResult))
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateInfo->removeFileStateInfo(resolvedKey.c_str());

    releaseFileNameLock(resolvedKey);
    return Result<void>::FromValue();
}

Result<bool>
FileStorageImpl::FileExists(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat path_stat;
    utils::AbortIfPersistencyNotInitialized();
    String filePath = resolveKey(fileName);
    if (stat((filePath.c_str()), &path_stat) == -1)
    {
        if (errno == ENOENT)
        {
            // If ENOENT is returned as error, the file does not exist, so return false
            return Result<bool>::FromValue(false);
        }
        else
        {
            // Otherwise, return an error
            Log.LogError() << "FileStorageImpl::" << __func__ << "stat failed";
            return Result<bool>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
    else
    {
        /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
        /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
        if (S_ISDIR(path_stat.st_mode))
        {
            // File exists and is a directory, return true
            return Result<bool>::FromValue(true);
        }
        else
        {
            // File exists but is not a directory - return error
            Log.LogError() << "FileStorageImpl::" << __func__ << "file" << filePath << "file type is incorrect";
            return Result<bool>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName) noexcept
{
    utils::AbortIfPersistencyNotInitialized();
    return OpenFileReadWrite(fileName, OpenMode::kAtTheBeginning);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<UniqueHandle<ReadWriteAccessor>>;
    utils::AbortIfPersistencyNotInitialized();

    // If we're opening the file in truncate mode, we don't need to verify integrity as the file will be overwritten anyway
    if (!static_cast<bool>(mode & OpenMode::kTruncate))
    {
        auto verifyIntergrityResult = verifyFileIntegrity(fileName);
        if (!verifyIntergrityResult)
        {
            return my_result_t::FromError(verifyIntergrityResult.Error());
        }
    }

    auto accessor = new (std::nothrow) ReadWriteAccessorImpl();
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode = pipeline::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    auto result = accessor->Init(resolveKey(fileName), openMode, m_fsConfig, m_sizeObserver, m_fileStateInfo);

    auto sharedHdlAccessor = UniqueHandle<ReadWriteAccessor>(accessor);
    return result ? my_result_t::FromValue(std::move(sharedHdlAccessor)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;
    return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName) noexcept
{
    utils::AbortIfPersistencyNotInitialized();
    return OpenFileReadOnly(fileName, OpenMode::kAtTheBeginning);
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<UniqueHandle<ReadAccessor>>;
    utils::AbortIfPersistencyNotInitialized();

    auto verifyIntergrityResult = verifyFileIntegrity(fileName);
    if (!verifyIntergrityResult)
    {
        return my_result_t::FromError(verifyIntergrityResult.Error());
    }

    auto accessor = new (std::nothrow) ReadAccessorImpl();
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode = pipeline::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnIn;
    auto result = accessor->Init(resolveKey(fileName), openMode, m_fsConfig);
    auto uniqueHdlAccessor = UniqueHandle<ReadAccessor>(accessor);
    return result ? my_result_t::FromValue(std::move(uniqueHdlAccessor)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadAccessorImpl>>
FileStorageImpl::OpenFileReadOnlyLocal(StringView fileName,
                                       OpenMode mode,
                                       bool isAlreadyLocked,
                                       bool appInitiatedRecoveryInProgress) const noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<UniqueHandle<ReadAccessorImpl>>;

    // malloc used, because "malloc" does only returns nullptr at error -> no exception handling needed
    void* accessorMemory = new (std::nothrow) ReadAccessorImpl();
    if (nullptr == accessorMemory)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    // placement new, cannot fail
    auto accessor = new (accessorMemory) ReadAccessorImpl();
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode = pipeline::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnIn;
    auto result = accessor->Init(
        resolveKey(fileName), openMode, m_fsConfig, isAlreadyLocked, appInitiatedRecoveryInProgress);
    auto uniqueHdlAccessor = UniqueHandle<ReadAccessorImpl>(accessor);
    return result ? my_result_t::FromValue(std::move(uniqueHdlAccessor)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;
    return Result<UniqueHandle<ReadAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnlyLocal(StringView fileName,
                                        OpenMode mode,
                                        bool isAlreadyLocked,
                                        bool appInitiatedRecoveryInProgress) const noexcept
{
    CHRONO_MEASUREMENT;

    using my_result_t = Result<UniqueHandle<ReadWriteAccessor>>;

    // If we're opening the file in truncate mode, we don't need to verify integrity as the file will be overwritten anyway
    if (!static_cast<bool>(mode & OpenMode::kTruncate))
    {
        auto verifyIntergrityResult = verifyFileIntegrity(fileName);
        if (!verifyIntergrityResult)
        {
            return my_result_t::FromError(verifyIntergrityResult.Error());
        }
    }

    auto accessor = new (std::nothrow) ReadWriteAccessorImpl();
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode = pipeline::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnOut;
    auto result = accessor->Init(resolveKey(fileName),
                                 openMode,
                                 m_fsConfig,
                                 m_sizeObserver,
                                 m_fileStateInfo,
                                 isAlreadyLocked,
                                 appInitiatedRecoveryInProgress);

    auto uniqueHdlAccessor = UniqueHandle<ReadWriteAccessor>(accessor);
    return result ? my_result_t::FromValue(std::move(uniqueHdlAccessor)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName) noexcept
{
    utils::AbortIfPersistencyNotInitialized();
    return OpenFileWriteOnly(fileName, OpenMode::kTruncate);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    return OpenFileWriteOnlyLocal(fileName, mode, false);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;
    return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

String
FileStorageImpl::getFileName(const String& key) const
{
    CHRONO_MEASUREMENT;
    auto result = std::mismatch(
        m_userDataDirPath.begin(), m_userDataDirPath.end(), key.begin() /*, file.end()* for C++14*/);
    if (result.first == m_userDataDirPath.end())
    {
        String relative = key;
        static_cast<void>(relative.erase(0U, m_userDataDirPath.size()));
        if (relative.compare(0U, 1U, PerElementHelper::fileSep) == 0)
        {
            static_cast<void>(relative.erase(0U, 1U));
        }
        return relative;
    }
    // otherwise just return key as a result
    return key;
}

String
FileStorageImpl::resolveKey(StringView key) const
{
    CHRONO_MEASUREMENT;
    return m_userDataDirPath + PerElementHelper::fileSep + key.data();
}

// recovers data from a main file using ReadAccessor::RecoverData
// and write it to a tempFile
ara::core::Result<void>
FileStorageImpl::WriteDataToTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal = Result<void>::FromValue();

    auto fileReadAccessorRes = OpenFileReadOnlyLocal(src, OpenMode::kAtTheBeginning, true, true);

    if (!fileReadAccessorRes)
    {
        Log.LogError() << "FileStorageImpl::WriteDataToTempFile: OpenFileReadeOnlyLocal failed";
        retVal.EmplaceError(fileReadAccessorRes.Error());
        return retVal;
    }

    auto file_r = std::move(fileReadAccessorRes).Value();

    std::fstream inFile(dest.data());
    if (!inFile)
    {
        Log.LogError() << "FileStorageImpl::WriteDataToTempFile : failed to open _temRecoveFile file";
        retVal = Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        return retVal;
    }

    // recover till eof not reached
    // here RecoverData will recover block by block
    do {
        auto recoverRes = file_r->RecoverData();

        // if RecoverData of any block fails set recovery to false
        if (!recoverRes)
        {
            retVal.EmplaceError(recoverRes.Error());
            break;
        }

        // recovery of block successfull
        // write the recovered block to the tempFile
        inFile << recoverRes.Value().c_str();
    }
    while (!(file_r->IsEof()));

    // close the tempFile
    inFile.close();

    return retVal;
}

// read data from a tempFile(file created using fstream and not by ara::per functions)
// and write it to the main file using ara::per functions
ara::core::Result<void>
FileStorageImpl::ReadDataFromTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal = Result<void>::FromValue();

    // open the temp file
    std::fstream inFile(src.data());

    if (!inFile)
    {
        Log.LogError() << "FileStorageImpl::ReadDataFromTempFile:: failed to open _temRecoveFile file for reading ";
        retVal = Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        return retVal;
    }

    // open the original file for writing
    auto fileWriteAccessorRes = OpenFileWriteOnlyLocal(dest, OpenMode::kTruncate, true, true);

    if (!fileWriteAccessorRes)
    {
        Log.LogError() << "FileStorageImpl::ReadDataFromTempFile: OpenFileWriteOnly failed";
        retVal.EmplaceError(fileWriteAccessorRes.Error());
        inFile.close();
        return retVal;
    }

    auto file_w = std::move(fileWriteAccessorRes).Value();

    // size of the block to read from tempFile
    Vector<char> readBlock(GlobalConstants::driverBlockSize);

    while (inFile)
    {
        // read the block of data into readBlock
        static_cast<void>(inFile.read(&readBlock[0U], static_cast<int32_t>(GlobalConstants::driverBlockSize)));

        // write the string from initialContent File
        // gcount's return value never uses negative values, so converting from signed to unsigned is safe
        auto result = file_w->WriteText(StringView(readBlock.data(), static_cast<size_t>(inFile.gcount())));
        if (!result)
        {
            Log.LogError() << "FileStorageImpl::ReadDataFromTempFile:: write from _tempRecoveFile file failed";
            retVal = Result<void>::FromError(result.Error());
            break;
        }

        if (inFile.eof())
        {
            break;
        }
    }

    if (inFile.bad())
    {
        Log.LogError() << "FileStorageImpl::ReadDataFromTempFile:: reading _tempRecoveFile file failed";
        retVal.EmplaceError(PerErrc::kExtInternal);
    }

    inFile.close();

    if (retVal)
    {
        retVal = file_w->SyncToFile();
    }

    return retVal;
}

ara::core::Result<void>
FileStorageImpl::ResetFileLocal(ara::core::StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    Result<void> retVal = Result<void>::FromValue();

    auto resolvedKey = resolveKey(fileName);

    // check if Initial Content file is present
    auto fileConfigOpt = m_fsConfig.fileElement(fileName);
    if (!fileConfigOpt.has_value())
    {
        Log.LogError() << "FileStorageImpl::ResetFileLocal: File not found: " << fileName;
        retVal = Result<void>::FromError(PerErrc::kInitValueNotAvailable);
        return retVal;
    }
    else if (fileConfigOpt->updateStrategy() == config::ElementUpdateStrategy::DELETE)
    {
        // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
        struct stat sb;
        String strTemp(resolvedKey);
        if (stat(strTemp.c_str(), &sb) != -1)
        {
            // Calculate the size of the file group to get the negative size to be reserved
            auto sizeResult = calculateFileGroupSize(resolvedKey);
            if (!sizeResult)
            {
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
            int64_t preSize = static_cast<int64_t>(sizeResult.Value());
            auto rsvResult = reserveStorage(-preSize);
            if (!rsvResult)
            {
                return Result<void>::FromError(PerErrc::kExtInternal);
            }

            // REMARK : this function path bypasses the pipeline !!!
            auto removeResult = FileSystemHelper::removeRecursive(resolvedKey.c_str());
            auto posResult = confirmReservedStorage(rsvResult.Value(), removeResult);
            if (!posResult)
            {
                Log.LogError() << "FileStorageImpl::ResetFile: removeRecursive failed for path: " << resolvedKey;
                retVal = Result<void>::FromError(PerErrc::kExtInternal);
            }
            m_fileStateInfo->removeFileStateInfo(resolvedKey.c_str());
        }
        return retVal;
    }
    else if (!fileConfigOpt->contentUri().has_value())
    {
        Log.LogError() << "FileStorageImpl::ResetFileLocal: No initial content file available for file: " << fileName;
        retVal = Result<void>::FromError(PerErrc::kInitValueNotAvailable);
        return retVal;
    }
    else  // required by MISRA 6-4-2
    { }
    const config::FileElement& fileConfig = *fileConfigOpt;

    bool createflag = false;
    if (!m_fileStateInfo->hasFileStateInfo(resolvedKey.c_str()).Value())
    {
        createflag = true;
    }

    // check if initial content file exist in storage
    if (FileSystemHelper::getFileType(fileConfig.contentUri()->data()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        Log.LogError() << "FileStorageImpl::ResetFileLocal: failed Initial Content file doesn't exist in storage: "
                       << *fileConfig.contentUri();
        retVal = Result<void>::FromError(PerErrc::kFileNotFound);
        return retVal;
    }

    // open the file to be reset from database in truncate to overwrite with initial content
    // the last argument is "true"  to signal that the file is already locked
    {
        auto fileWriteAccessorRes = OpenFileWriteOnlyLocal(fileName, OpenMode::kTruncate, true, true);

        if (!fileWriteAccessorRes)
        {
            Log.LogError() << "FileStorageImpl::ResetFileLocal: OpenFileWriteOnly failed - ";
            retVal.EmplaceError(fileWriteAccessorRes.Error());
            return retVal;
        }

        auto file_w = std::move(fileWriteAccessorRes).Value();

        std::fstream inFile(fileConfig.contentUri()->data(), std::ios_base::in);
        if (!inFile)
        {
            Log.LogError() << "FileStorageImpl::ResetFileLocal:: failed to open initial Content file";
            retVal = Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
            return retVal;
        }

        // size of the block to read from initial contentfile
        Vector<char> readBlock(GlobalConstants::driverBlockSize);

        while (inFile)
        {
            // read the block of data into readBlock
            static_cast<void>(inFile.read(&readBlock[0U], static_cast<int32_t>(GlobalConstants::driverBlockSize)));

            // write the string from initialContent File
            // gcount's return value never uses negative values, so converting from signed to unsigned is safe
            auto result = file_w->WriteText(StringView(readBlock.data(), static_cast<size_t>(inFile.gcount())));
            if (!result)
            {
                Log.LogError() << "FileStorageImpl::ResetFileLocal:: write from Initial content failed";
                retVal = Result<void>::FromError(result.Error());
                break;
            }

            if (inFile.eof())
            {
                break;
            }
        }

        if (inFile.bad())
        {
            Log.LogError() << "FileStorageImpl::ResetFileLocal:: reading Initial content file failed";
            retVal = Result<void>::FromError(PerErrc::kExtInternal);
        }

        inFile.close();

        if (retVal)
        {
            retVal = file_w->SyncToFile();
        }
    }

    m_fileStateInfo->updateFileStateInfo(resolvedKey.c_str(), file_storage::FileStateInfoEvent::kReset, createflag);

    return retVal;
}

Result<void>
FileStorageImpl::RecoverFile(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal = Result<void>::FromValue();
    utils::AbortIfPersistencyNotInitialized();

    // get complete file path
    auto resolvedKey = resolveKey(fileName);

    // lock the file
    if (!acquireFileNameLock(resolvedKey))
    {
        Log.LogError() << "FileStorageImpl::RecoverFile : Resource Busy : " << resolvedKey;
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(resolvedKey.c_str()))
    {
        releaseFileNameLock(resolvedKey);
        Log.LogError() << "FileStorageImpl::RecoverFile : File Not exist for ReadOnly operation";
        return Result<void>::FromError(PerErrc::kFileNotFound);
    }

    // create the temp file to store recovered data
    ara::core::String tempFile = resolvedKey;
    tempFile += "_temRecoveFile";

    if (!FileSystemHelper::createRecursive(tempFile.c_str(), FileSystemHelper::FileType::E_IS_FILE))
    {
        Log.LogError() << "RecoverFile: _temRecoveFile creation failed";
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // recover and write into a temp file
    retVal = WriteDataToTempFile(fileName, tempFile);

    // if recovered data is successfully written into tempFile
    if (retVal)
    {
        // write the recovered data from tempFile to main file
        retVal = ReadDataFromTempFile(tempFile, fileName);
    }

    // remove the tempFile at the end
    if (!FileSystemHelper::removeRecursive(tempFile.c_str()))
    {
        Log.LogError() << "RecoverFile: temRecoveFile removal failed";
        retVal = Result<void>::FromError(PerErrc::kExtInternal);
    }

    // if recovery failed or error occurred while reading or writing during recovery
    if (!retVal)
    {
        // reset the file to its initial content
        retVal = ResetFileLocal(fileName);

        if (!retVal)
        {
            // if ResetFile failed
            //
            // if failed due to kInitValueNotAvailable then keep the file as it is
            // as kInitValueNotAvailable means No initial File defined for the given file
            // ans RecoverFile now will keep the un updated file
            // as given in the description  "the file might show outdated or initial content, or might be lost"
            // after recovery
            //
            // else returns the error from ResetFile
            if (retVal.Error() == PerErrc::kInitValueNotAvailable)
            {
                Log.LogWarn() << "RecoverFile: BesteffortRecovery has failed and No initial content available, "
                                 "File contains old data";
                retVal.EmplaceValue();
            }
        }
    }

    // If file still exists after recovery, update FileStateInfo
    if (utils::FileSystemHelper::getFileType(resolvedKey.c_str()) == utils::FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        m_fileStateInfo->updateFileStateInfo(resolvedKey.c_str(), file_storage::FileStateInfoEvent::kRecover);
    }

    releaseFileNameLock(resolvedKey);

    return retVal;
}

Result<void>
FileStorageImpl::ResetFile(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal = Result<void>::FromValue();
    utils::AbortIfPersistencyNotInitialized();

    auto resolvedKey = resolveKey(fileName);

    // Before Reseting check whether file has opened already for file operation and throw
    // kResourceBusyError if opened
    if (!acquireFileNameLock(resolvedKey))
    {
        Log.LogError() << "FileStorageImpl::ResetFile: Resource Busy file:  " << resolvedKey;
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    retVal = ResetFileLocal(fileName);

    releaseFileNameLock(resolvedKey);

    return retVal;
}

Result<uint64_t>
FileStorageImpl::GetCurrentFileSize(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();

    String fileDirPath = resolveKey(fileName);

    // First check if the file directory exists
    if (FileSystemHelper::getFileType(fileDirPath.data()) == FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        const String masterFilePath = fileDirPath + PerElementHelper::fileSep + PerElementHelper::masterFileName;

        // Then verify that the master file is correct
        Result<uint64_t> getFileSizeRes = FileSystemHelper::getFileSize(masterFilePath.data());
        if (!getFileSizeRes && getFileSizeRes.Error() == PerErrc::kFileNotFound)
        {
            // If master file is not found, report as integrity corrupted because structural integrity has been corrupted
            Log.LogError() << "FileStorageImpl::" << __func__ << "master file missing for file" << fileName;
            return Result<uint64_t>::FromError(PerErrc::kIntegrityCorrupted);
        }

        return getFileSizeRes;
    }
    else
    {
        Log.LogError() << "FileStorageImpl::" << __func__ << "could not find file" << fileName;
        return Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }
}

Result<FileInfo>
FileStorageImpl::GetFileInfo(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    // check if the file exists in storage
    auto fileExistsRes = FileStorageImpl::FileExists(fileName);
    if (!fileExistsRes || !fileExistsRes.Value())
    {
        Log.LogError() << "FileStorageImpl::GetFileInfo: File Not Exists";
        return Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    }

    struct FileInfo fileInfo;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat st;

    String filePath = resolveKey(fileName);
    String masterFile = filePath + PerElementHelper::fileSep + PerElementHelper::masterFileName;
    if (stat((masterFile.c_str()), &st) == -1)
    {
        Log.LogError() << "FileStorageImpl::GetFileInfo: failed to open file";
        auto retVal = Result<FileInfo>::FromError(PerErrc::kPhysicalStorageFailure);
        return retVal;
    }

    fileInfo.creationTime = 0U;
    fileInfo.modificationTime = (static_cast<uint64_t>(st.st_mtim.tv_sec) * 1000000000U) +
                                static_cast<uint64_t>(st.st_mtim.tv_nsec);
    fileInfo.accessTime = (static_cast<uint64_t>(st.st_atim.tv_sec) * 1000000000U) +
                          static_cast<uint64_t>(st.st_atim.tv_nsec);

    auto stateInfo = m_fileStateInfo->getFileStateInfo(filePath.c_str());
    if (!stateInfo)
    {
        Log.LogError() << "FileStorageImpl::GetFileInfo: file state info not exists in map";
        return Result<FileInfo>::FromError(PerErrc::kIntegrityCorrupted);
    }
    fileInfo.fileCreationState = stateInfo.Value().creationState;
    fileInfo.fileModificationState = stateInfo.Value().modificationState;

    return Result<FileInfo>::FromValue(fileInfo);
}

ara::core::Result<uint64_t>
FileStorageImpl::calculateFileGroupSize(ara::core::String filePath) noexcept
{
    CHRONO_MEASUREMENT;
    auto result = FileSystemHelper::getOccupiedSize(filePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
    if (!result)
    {
        return Result<uint64_t>::FromError(result.Error());
    }
    return Result<uint64_t>::FromValue(result.Value());
}

Result<std::uint64_t>
FileStorageImpl::GetCurrentFileStorageSize() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    return Result<uint64_t>::FromValue(m_sizeObserver->getStorageSize());
}

std::shared_ptr<SizeObserver>
FileStorageImpl::getSizeObserver() const noexcept
{
    return m_sizeObserver;
}

ara::core::Result<RsvIdT>
FileStorageImpl::reserveStorage(int64_t diffSize) const noexcept
{
    CHRONO_MEASUREMENT;
    // Calculate the difference size and reserve that size
    {
        auto rsvResult = m_sizeObserver->reserveStorage(diffSize);
        if (!rsvResult)
        {
            return Result<RsvIdT>::FromError(rsvResult.Error());
        }
        return rsvResult.Value();
    }
}

ara::core::Result<void>
FileStorageImpl::confirmReservedStorage(RsvIdT rsvid, bool success) const noexcept
{
    CHRONO_MEASUREMENT;
    Result<void> res = Result<void>::FromValue();
    if (!success)
    {
        res = Result<void>::FromError(PerErrc::kExtInternal);
    }
    return confirmReservedStorage(rsvid, res);
}

ara::core::Result<void>
FileStorageImpl::confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) const noexcept
{
    CHRONO_MEASUREMENT;
    if (!success)
    {
        auto result = m_sizeObserver->cancelStorage(rsvid);
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result = m_sizeObserver->confirmStorage(rsvid);
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
    }
    return Result<void>::FromValue();
}

Result<bool>
FileStorageImpl::verifyFileIntegrity(ara::core::StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;

    // If the file has been installed before this check, there should be an entry for it in FileStateInfo
    auto resolvedKey = resolveKey(fileName);
    if (!m_fileStateInfo->hasFileStateInfo(resolvedKey).Value())
    {
        // If there is no entry, the file has not been installed before and therefore cannot be corrupted
        Log.LogDebug() << "FileStorageImpl::verifyFileIntegrity - new file, no need to check integrity";
        return Result<bool>::FromValue();
    }

    // The file is configured and has initial content, so check if the file exists in storage
    auto fileExistsRes = FileStorageImpl::FileExists(fileName);
    if (!fileExistsRes)
    {
        // Some error happened while checking if the file exists, so return the error
        Log.LogError() << "FileStorageImpl::verifyFileIntegrity - failed to check if file exists in storage";
        return Result<bool>::FromError(fileExistsRes.Error());
    }

    if (!fileExistsRes.Value())
    {
        // The file does not exist in storage, so integrity is corrupted
        Log.LogError() << "FileStorageImpl::verifyFileIntegrity - file not found in storage, integrity corrupted";
        return Result<bool>::FromError(PerErrc::kIntegrityCorrupted);
    }

    return Result<bool>::FromValue();
}

}  // namespace file_storage
