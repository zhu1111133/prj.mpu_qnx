/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "file_lock.h"
#include "file_state_info.h"
#include "file_storage_impl.h"

#include "persistency/persistency.h"
#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"
#include "utils/pmr.h"
#include "utils/serializer.h"
#include "utils/string_helper.h"

#include "ara/per/handle_factory.h"

#include <dirent.h>
#include <fcntl.h>
#include <libgen.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>

namespace file_storage
{

using namespace ara::per;

using ara::core::Result;
using ara::core::StringView;
using ara::core::String;
using ara::core::Vector;
using ara::core::Span;
using ara::core::Byte;

using ara::per::FileInfo;
using ara::per::PerErrc;

using utils::Deserializer;
using utils::FileSystemHelper;
using utils::GlobalConstants;
using utils::PerElementHelper;

using persistency::Persistency;
using utils::ExtnOpenMode;

using ara::core::Result;
using ara::per::PerErrc;
using utils::FileSystemHelper;

FileStorageImpl::FileStorageImpl(const config::FileStorage& fsConfig,
                                 std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                                 std::shared_ptr<resource_management::SizeObserver> sizeObserver) noexcept
    : ara::per::FileStorage {}
    , m_alloc { GLOBAL_MEM::get().get_memory_resource() }
    , m_error {}
    , m_fsConfig(fsConfig)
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
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    return GetAllFileNamesImpl();
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX * files
Result<Vector<String>>
FileStorageImpl::GetAllFileNamesImpl() const noexcept
{
    CHRONO_MEASUREMENT;

    Vector<String> list_of_files;
    utils::AbortIfPersistencyNotInitialized();

    errno = 0;
    // do not share returned DIR* between threads, so readdir() is thread safe
    DIR* dir { opendir(m_userDataDirPath.c_str()) };
    if (dir == nullptr)
    {
        if (errno == ENOENT)
        {
            // If ENOENT is returned as error, the filestorage directory might not exist yet, so return empty vector
            return Result<Vector<String>>::FromValue(list_of_files);
        }
        else
        {
            return Result<Vector<String>>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }

    while (true)
    {
        errno = 0;
#if defined(__QNXNTO__) || defined(__GLIBC__)
        // glibc documentation states that readdir() is safe to use as long as the directory stream is not shared between threads. QNX customer support has confirmed that the same applies for QNX.
        struct dirent* entry { readdir(dir) };
#else
        static_assert(false,
                      "you need to check if readdir() used is thread safe unless sharing directory stream between "
                      "threads");
#endif
        if (entry == nullptr)
        {
            if (errno != 0)
            {
                // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
                ARA_PER_LOG_ERROR() << "readdir failed with errno" << errno;
                static_cast<void>(closedir(dir));
                return Result<Vector<String>>::FromError(PerErrc::kPhysicalStorageFailure);
            }
            else
            {
                // end of directory
                break;
            }
        }

        utils::pmr::String str { m_userDataDirPath }; // init from already the correct allocator
        str += PerElementHelper::fileSep;
        str += entry->d_name;
        str += PerElementHelper::fileSep;
        str += PerElementHelper::masterFileName;

        // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
        struct stat path_stat;
        auto statRes { stat(str.c_str(), &path_stat) };
        /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
        /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
        if ((statRes == 0) && (S_ISREG(path_stat.st_mode)))
        {
            try
            {
                list_of_files.push_back(entry->d_name);
            }
            catch (std::bad_alloc&)
            {
                ARA_PER_LOG_ALLOC_FAILED(sizeof(entry->d_name), "ara::core::String element appeneded to a ara::core::Vector");
                return Result<Vector<String>>::FromError(PerErrc::kExtInternal);
            }
        }
    }
    static_cast<void>(closedir(dir));

    return Result<Vector<String>>::FromValue(list_of_files);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
FileStorageImpl::DeleteFile(StringView fileName) noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;

    utils::AbortIfPersistencyNotInitialized();

    return DeleteFileImpl(fileName, true);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
FileStorageImpl::DeleteFileImpl(StringView fileName, bool checkWritable) noexcept
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat sb;

    // Before deleting check whether file has opened already for file operation and throw kResourceBusy if opened
    utils::pmr::String resolvedKey { resolveKey(fileName) };
    if (!acquireFileNameLock(resolvedKey))
    {
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }
    if (stat(resolvedKey.c_str(), &sb) == -1)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kFileNotFound);
        // log StorageLocationNotFoundException
    }

    // if it is necessary, check if the FS is writable
    if (!m_fsConfig.writable() && checkWritable)
    {
        ARA_PER_LOG_ERROR() << "tried to modify a File Storage ( name :" << m_fsConfig.name()
                            << ") which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    // Calculate the size of the file group to get the negative size to be reserved
    auto sizeResult { calculateFileGroupSizeFromPath(resolvedKey) };
    if (!sizeResult)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    int64_t preSize { static_cast<int64_t>(sizeResult.Value()) };

    auto rsvResult { reserveStorage(-preSize) };
    if (!rsvResult)
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // delete the folder containing master and meta files
    auto removeResult { FileSystemHelper::removeRecursive(resolvedKey.c_str()) };  // change to file system helper
    if (!confirmReservedStorage(rsvResult.Value(), removeResult))
    {
        releaseFileNameLock(resolvedKey);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateInfo->removeFileStateInfo(resolvedKey.c_str());

    releaseFileNameLock(resolvedKey);
    return Result<void>::FromValue();
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<bool>
FileStorageImpl::FileExists(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;
    return FileExistsImpl(fileName);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<bool>
FileStorageImpl::FileExistsImpl(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat path_stat;
    utils::AbortIfPersistencyNotInitialized();
    utils::pmr::String filePath { resolveKey(fileName) }; // already correct allocator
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
            ARA_PER_LOG_ERROR() << "stat failed";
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
            ARA_PER_LOG_ERROR() << "file" << filePath << "file type is incorrect";
            return Result<bool>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName) noexcept
{
    // the check if the FS is writable will be done at the start of the below called function
    return OpenFileReadWrite(fileName, OpenMode::kAtTheBeginning);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<UniqueHandle<ReadWriteAccessor>>;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName << "," << static_cast<std::uint32_t>(mode);
    utils::AbortIfPersistencyNotInitialized();

    // Verify that the mode is valid -- we can do this check before anything else as it doesn't require any file access
    auto verifyModeResult { verifyOpenMode(mode) };
    if (!verifyModeResult)
    {
        return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kInvalidOpenMode);
    }

    // check if the FS is writable
    if (!m_fsConfig.writable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a File Storage ( name :" << m_fsConfig.name()
                            << ") which is not writable";
        return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kIllegalWriteAccess);
    }

    // If we're opening the file in truncate mode, we don't need to verify integrity as the file will be overwritten anyway
    if (!static_cast<bool>(mode & OpenMode::kTruncate))
    {
        auto verifyIntergrityResult { verifyFileIntegrity(fileName) };
        if (!verifyIntergrityResult)
        {
            return my_result_t::FromError(verifyIntergrityResult.Error());
        }
    }

    auto accessor { new (std::nothrow) ReadWriteAccessorImpl() };
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode { utils::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn };
    auto result { accessor->Init(
        resolveKey(fileName), openMode, m_fsConfig, m_sizeObserver, m_fileStateInfo, CheckValidity::ENABLE) };

    auto uniqueHandle { HandleFactory::CreateUniqueHandle(std::unique_ptr<ReadWriteAccessor>(accessor)) };
    return result ? my_result_t::FromValue(std::move(uniqueHandle)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;

    return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

bool
FileStorageImpl::verifyOpenMode(OpenMode mode) noexcept
{
    // simply return false if an invalid combination of flags is used
    return !((static_cast<bool>(mode & OpenMode::kAtTheBeginning) && static_cast<bool>(mode & OpenMode::kAtTheEnd)) ||
             (static_cast<bool>(mode & OpenMode::kTruncate) && static_cast<bool>(mode & OpenMode::kAtTheEnd)));
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName) noexcept
{
    utils::AbortIfPersistencyNotInitialized();
    return OpenFileReadOnly(fileName, OpenMode::kAtTheBeginning);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<UniqueHandle<ReadAccessor>>;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName << "," << static_cast<std::uint32_t>(mode);
    utils::AbortIfPersistencyNotInitialized();

    // Verify that the mode is valid -- we can do this check before anything else as it doesn't require any file access
    auto verifyModeResult { verifyOpenMode(mode) };
    if (!verifyModeResult)
    {
        return my_result_t::FromError(PerErrc::kInvalidOpenMode);
    }

    auto verifyIntergrityResult { verifyFileIntegrity(fileName) };
    if (!verifyIntergrityResult)
    {
        return my_result_t::FromError(verifyIntergrityResult.Error());
    }

    auto accessor { new (std::nothrow) ReadAccessorImpl() };
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode { utils::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnIn };

    utils::pmr::String file_path { resolveKey(fileName) };

    auto result { accessor->Init(file_path, openMode, m_fsConfig, m_fileStateInfo, CheckValidity::ENABLE) };
    auto uniqueHandle { HandleFactory::CreateUniqueHandle(std::unique_ptr<ReadAccessor>(accessor)) };

    return result ? my_result_t::FromValue(std::move(uniqueHandle)) : my_result_t::FromError(result.Error());
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<std::unique_ptr<ReadAccessorImpl>>
FileStorageImpl::OpenFileReadOnlyLocal(StringView fileName,
                                       OpenMode mode,
                                       CheckValidity checkValidity,
                                       bool isAlreadyLocked) const noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<std::unique_ptr<ReadAccessorImpl>>;

    // malloc used, because "malloc" does only returns nullptr at error -> no exception handling needed
    void* accessorMemory { new (std::nothrow) ReadAccessorImpl() };
    if (nullptr == accessorMemory)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    // placement new, cannot fail
    auto accessor { new (accessorMemory) ReadAccessorImpl() };
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode { utils::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnIn };

    utils::pmr::String file_path = resolveKey(fileName);

    auto result { accessor->Init(file_path, openMode, m_fsConfig, m_fileStateInfo, checkValidity, isAlreadyLocked) };
    auto uniquePtr { std::unique_ptr<ReadAccessorImpl>(accessor) };

    return result ? my_result_t::FromValue(std::move(uniquePtr)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;
    return Result<UniqueHandle<ReadAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<std::unique_ptr<ReadWriteAccessorImpl>>
FileStorageImpl::OpenFileWriteOnlyLocal(StringView fileName,
                                        OpenMode mode,
                                        CheckValidity checkValidity,
                                        bool isAlreadyLocked) const noexcept
{
    CHRONO_MEASUREMENT;
    using my_result_t = Result<std::unique_ptr<ReadWriteAccessorImpl>>;

    // If we're opening the file in truncate mode, we don't need to verify integrity as the file will be overwritten anyway
    if (!static_cast<bool>(mode & OpenMode::kTruncate))
    {
        auto verifyIntergrityResult { verifyFileIntegrity(fileName) };
        if (!verifyIntergrityResult)
        {
            return my_result_t::FromError(verifyIntergrityResult.Error());
        }
    }

    auto accessor { new (std::nothrow) ReadWriteAccessorImpl() };
    if (nullptr == accessor)
    {
        return my_result_t::FromError(PerErrc::kExtInternal);
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    auto openMode { utils::ToExtnOpenMode(mode) | ExtnOpenMode::kExtnOut };
    auto result { accessor->Init(
        resolveKey(fileName), openMode, m_fsConfig, m_sizeObserver, m_fileStateInfo, checkValidity, isAlreadyLocked) };

    auto uniquePtr { std::unique_ptr<ReadWriteAccessorImpl>(accessor) };
    return result ? my_result_t::FromValue(std::move(uniquePtr)) : my_result_t::FromError(result.Error());
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName) noexcept
{
    // the check if the FS is writable will be done at the start of the below called function
    return OpenFileWriteOnly(fileName, OpenMode::kTruncate);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName << "," << static_cast<std::uint32_t>(mode);
    utils::AbortIfPersistencyNotInitialized();

    // Verify that the mode is valid -- we can do this check before anything else as it doesn't require any file access
    auto verifyModeResult { verifyOpenMode(mode) };
    if (!verifyModeResult)
    {
        return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kInvalidOpenMode);
    }

    // check if the FS is writable
    if (!m_fsConfig.writable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a File Storage ( name :" << m_fsConfig.name()
                            << ") which is not writable";
        return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kIllegalWriteAccess);
    }

    auto uniquePtrRes { OpenFileWriteOnlyLocal(fileName, mode, CheckValidity::ENABLE, false) };
    if (uniquePtrRes.HasValue())
    {
        auto uniquePtr { std::unique_ptr<ReadWriteAccessor>(std::move(uniquePtrRes).Value()) };
        return HandleFactory::CreateUniqueHandle(std::move(uniquePtr));
    }
    else
    {
        return Result<UniqueHandle<ReadWriteAccessor>>::FromError(uniquePtrRes.Error());
    }
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    (void)fileName;
    (void)mode;
    (void)buffer;

    return Result<UniqueHandle<ReadWriteAccessor>>::FromError(PerErrc::kExtNotImplemented);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
utils::pmr::String
FileStorageImpl::resolveKey(StringView key) const
{
    CHRONO_MEASUREMENT;
    return m_userDataDirPath + PerElementHelper::fileSep + key.data();
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
// recovers data from a main file using ReadAccessor::RecoverData
// and write it to a tempFile
ara::core::Result<void>
FileStorageImpl::WriteDataToTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal { Result<void>::FromValue() };

    auto fileReadAccessorRes { OpenFileReadOnlyLocal(src, OpenMode::kAtTheBeginning, CheckValidity::SKIP, true) };

    if (!fileReadAccessorRes)
    {
        ARA_PER_LOG_ERROR() << "OpenFileReadOnlyLocal failed";
        retVal.EmplaceError(fileReadAccessorRes.Error());
        return retVal;
    }

    auto file_r { std::move(fileReadAccessorRes).Value() };

    std::fstream outFile { dest.data() };
    if (!outFile)
    {
        ARA_PER_LOG_ERROR() << "failed to open _tempRecoverFile file";
        retVal = Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        return retVal;
    }

    // recover till eof not reached
    // here RecoverData will recover block by block
    do {
        auto recoverRes { file_r->RecoverData() };

        // if RecoverData of any block fails set recovery to false
        if (!recoverRes)
        {
            retVal.EmplaceError(recoverRes.Error());
            break;
        }

        // recovery of block successful
        // write the recovered block to the tempFile
        outFile << recoverRes.Value().c_str();
    }
    while (!(file_r->IsEof()));

    // close the tempFile
    outFile.close();

    // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
    file_r->SetPosition(0);

    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
// read data from a tempFile(file created using fstream and not by ara::per functions)
// and write it to the main file using ara::per functions
ara::core::Result<void>
FileStorageImpl::ReadDataFromTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal { Result<void>::FromValue() };

    // open the temp file
    std::fstream inFile { src.data(), std::ios::in };

    if (!inFile)
    {
        ARA_PER_LOG_ERROR() << "failed to open _temRecoveFile file for reading ";
        retVal = Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        return retVal;
    }

    // open the original file for writing
    auto fileWriteAccessorRes { OpenFileWriteOnlyLocal(dest, OpenMode::kTruncate, CheckValidity::SKIP, true) };

    if (!fileWriteAccessorRes)
    {
        ARA_PER_LOG_ERROR() << "OpenFileWriteOnlyLocal failed";
        retVal.EmplaceError(fileWriteAccessorRes.Error());
        inFile.close();
        return retVal;
    }

    auto file_w { std::move(fileWriteAccessorRes).Value() };

    // size of the block to read from tempFile
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    utils::pmr::Vector<char> readBlock(GlobalConstants::DRIVER_BLOCK_SIZE, m_alloc);

    while (inFile)
    {
        // read the block of data into readBlock
        static_cast<void>(inFile.read(&readBlock[0U], static_cast<int32_t>(GlobalConstants::DRIVER_BLOCK_SIZE)));

        // write the string from initialContent File
        // gcount's return value never uses negative values, so converting from signed to unsigned is safe
        auto result { file_w->WriteText(StringView(readBlock.data(), static_cast<size_t>(inFile.gcount()))) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "write from _tempRecoverFile file failed";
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
        ARA_PER_LOG_ERROR() << "reading _tempRecoverFile file failed";
        retVal.EmplaceError(PerErrc::kExtInternal);
    }

    inFile.close();

    if (retVal)
    {
        retVal = file_w->SyncToFile();
    }

    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
// RULECHECKER_comment(2, 2, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(1, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
ara::core::Result<void>
FileStorageImpl::ResetFileLocal(ara::core::StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    Result<void> retVal { Result<void>::FromValue() };

    utils::pmr::String resolvedKey { resolveKey(fileName) };

    // check if Initial Content file is present
    auto fileConfigOpt { m_fsConfig.fileElement(fileName) };
    if (!fileConfigOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "File not found: " << fileName;
        retVal = Result<void>::FromError(PerErrc::kInitValueNotAvailable);
        return retVal;
    }
    else if (fileConfigOpt->updateStrategy() == config::ElementUpdateStrategy::DELETE)
    {
        // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
        struct stat sb;
        utils::pmr::String strTemp { resolvedKey };
        if (stat(strTemp.c_str(), &sb) != -1)
        {
            // Calculate the size of the file group to get the negative size to be reserved
            auto sizeResult { calculateFileGroupSizeFromPath(resolvedKey) };
            if (!sizeResult)
            {
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
            int64_t preSize { static_cast<int64_t>(sizeResult.Value()) };
            auto rsvResult { reserveStorage(-preSize) };
            if (!rsvResult)
            {
                return Result<void>::FromError(PerErrc::kExtInternal);
            }

            // REMARK : this function path bypasses the pipeline !!!
            auto removeResult { FileSystemHelper::removeRecursive(resolvedKey.c_str()) };

            auto posResult { confirmReservedStorage(rsvResult.Value(), removeResult) };
            if (!posResult)
            {
                ARA_PER_LOG_ERROR() << "confirmReservedStorage failed for confirming removed file group size"
                                    << resolvedKey;
                retVal = Result<void>::FromError(PerErrc::kExtInternal);
            }

            m_fileStateInfo->removeFileStateInfo(resolvedKey.c_str());
        }
        return retVal;
    }
    else if (!fileConfigOpt->contentUri().has_value())
    {
        ARA_PER_LOG_ERROR() << "No initial content file available for file: " << fileName;
        retVal = Result<void>::FromError(PerErrc::kInitValueNotAvailable);
        return retVal;
    }
    else  // required by MISRA 6-4-2
    { }
    const config::FileElement& fileConfig { *fileConfigOpt };

    bool createflag { false };
    if (!m_fileStateInfo->hasFileStateInfo(resolvedKey.c_str()))
    {
        createflag = true;
    }

    // Check if the initial content file exists on the filesystem
    ara::core::StringView initFilePath { fileConfig.contentUri()->data() };
    if (FileSystemHelper::getFileType(initFilePath.data()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        ARA_PER_LOG_ERROR() << "failed Initial Content file doesn't exist in storage: " << *fileConfig.contentUri();
        retVal = Result<void>::FromError(PerErrc::kFileNotFound);
        return retVal;
    }

    // Calculate the size before copying the initial files so that we can deduct that size from the reserved storage
    auto currentSizeRes { calculateFileGroupSizeFromPath(resolvedKey) };
    if ((!currentSizeRes))
    {
        if (currentSizeRes.Error() != PerErrc::kFileNotFound)
        {
            ARA_PER_LOG_ERROR() << "failed to calculate current file group size for" << resolvedKey;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
        else
        {
            currentSizeRes = ara::core::Result<uint64_t>::FromValue(0U);
        }
    }
    int64_t currentSize { static_cast<int64_t>(currentSizeRes.Value()) };

    // Check which files shall be created by checking if the storage has crc and redundancy enabled
    auto mnOpt { m_fsConfig.redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgN { (mnOpt.has_value()) ? mnOpt->asMOutOfN()->november() : 0U };
    ara::core::Optional<config::RedundancyHandling> cfgCrc { m_fsConfig.redundancyHandling(
        config::RedundancyHandling::Kind::CHECKSUM_CRC) };

    // Calculate the size occupied by the file group that we're going to create so we can reserve storage space for it
    auto futureSizeRes { calculateFileGroupSizeFromInitialFile(initFilePath, cfgN, cfgCrc.has_value()) };
    if (!futureSizeRes)
    {
        ARA_PER_LOG_ERROR() << "failed to calculate future file group size for" << resolvedKey;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    int64_t futureSize { static_cast<int64_t>(futureSizeRes.Value()) };

    // Calculate the size needed to create any missing parent directories for the file group
    int64_t parentDirSize { calculateMissingParentDirSize() };

    // Calculate the size to reserve
    int64_t sizeToReserve { futureSize - currentSize };
    sizeToReserve += parentDirSize;

    ARA_PER_LOG_VERBOSE() << "current size of file" << resolvedKey << "=" << currentSize
                          << ", future size =" << futureSize << ", parent dir size =" << parentDirSize
                          << ", size to reserve =" << sizeToReserve;

    // Reserve storage for the files to be created
    auto rsvResult { m_sizeObserver->reserveStorage(sizeToReserve) };
    if (!rsvResult)
    {
        ARA_PER_LOG_ERROR() << "failed to reserve file group size for" << resolvedKey;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Create the file group from the initial file
    if (!utils::PerElementHelper::setupFromInitFile(resolvedKey, initFilePath, cfgN, cfgCrc))
    {
        ARA_PER_LOG_ERROR() << "Setup from initial content failed for" << resolvedKey;

        auto result { m_sizeObserver->cancelStorage(rsvResult.Value()) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "Failed to cancel reserved storage for" << resolvedKey;
        }
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto reserveResult { m_sizeObserver->confirmStorage(rsvResult.Value()) };
    if (!reserveResult)
    {
        ARA_PER_LOG_ERROR() << "confirmReservedStorage failed for confirming new file group size for" << resolvedKey;
        retVal = Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateInfo->updateFileStateInfo(resolvedKey.c_str(), file_storage::FileStateInfoEvent::kReset, createflag);

    return retVal;
}

Result<void>
FileStorageImpl::RecoverFile(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;
    return RecoverFileImpl(fileName);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
Result<void>
FileStorageImpl::RecoverFileImpl(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal { Result<void>::FromValue() };
    utils::AbortIfPersistencyNotInitialized();

    // get complete file path
    auto resolvedKey { resolveKey(fileName) };

    // lock the file
    if (!acquireFileNameLock(resolvedKey))
    {
        ARA_PER_LOG_ERROR() << "Resource Busy : " << resolvedKey;
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    if (!m_fileStateInfo->hasFileStateInfo(resolvedKey))
    {
        releaseFileNameLock(resolvedKey);
        ARA_PER_LOG_ERROR() << "File Not exist for ReadOnly operation";
        return Result<void>::FromError(PerErrc::kFileNotFound);
    }

    // create the temp file to store recovered data
    utils::pmr::String tempFile { resolvedKey };
    tempFile += "_temRecoveFile";

    if (!FileSystemHelper::createRecursive(tempFile.c_str(), FileSystemHelper::FileType::E_IS_FILE))
    {
        ARA_PER_LOG_ERROR() << "_temRecoveFile creation failed";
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
        ARA_PER_LOG_ERROR() << "temRecoveFile removal failed";
        retVal = Result<void>::FromError(PerErrc::kExtInternal);
    }

    // if recovery failed or error occurred while reading or writing during recovery
    if (!retVal)
    {
        // reset the file to its initial content
        ARA_PER_LOG_INFO() << "File recovery failed, attempting to reset it to initial content instead";
        retVal = ResetFileLocal(fileName);

        // If we couldn't reset due to the init value not being available, we can't return that error code from
        // a RecoverFile() call, so set error to kInitValueNotAvailable
        if ((!retVal) && (retVal.Error() == PerErrc::kInitValueNotAvailable))
        {
            retVal = Result<void>::FromError(PerErrc::kExtRecoveryFailed);
        }
    }

    if (retVal)
    {
        m_fileStateInfo->updateFileStateInfo(resolvedKey.c_str(), file_storage::FileStateInfoEvent::kRecover, true);
    }

    releaseFileNameLock(resolvedKey);

    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
FileStorageImpl::ResetFile(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;
    return ResetFileImpl(fileName);
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
FileStorageImpl::ResetFileImpl(StringView fileName) noexcept
{
    CHRONO_MEASUREMENT;

    Result<void> retVal { Result<void>::FromValue() };
    utils::AbortIfPersistencyNotInitialized();

    auto resolvedKey { resolveKey(fileName) };

    // Before Resetting check whether file has opened already for file operation and throw
    // kResourceBusyError if opened
    if (!acquireFileNameLock(resolvedKey))
    {
        ARA_PER_LOG_ERROR() << "Resource Busy file:  " << resolvedKey;
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    retVal = ResetFileLocal(fileName);

    releaseFileNameLock(resolvedKey);

    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
Result<uint64_t>
FileStorageImpl::GetCurrentFileSize(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;
    utils::AbortIfPersistencyNotInitialized();

    utils::pmr::String fileDirPath { resolveKey(fileName) };

    // First check if the file directory exists
    if (FileSystemHelper::getFileType(fileDirPath.data()) == FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        const utils::pmr::String masterFilePath { fileDirPath + PerElementHelper::fileSep +
                                                  PerElementHelper::masterFileName };

        // Then verify that the master file is correct
        Result<uint64_t> getFileSizeRes { FileSystemHelper::getFileSize(masterFilePath.data()) };
        if (!getFileSizeRes && getFileSizeRes.Error() == PerErrc::kFileNotFound)
        {
            // If master file is not found, report as integrity corrupted because structural integrity has been corrupted
            ARA_PER_LOG_ERROR() << "master file missing for file" << fileName;
            return Result<uint64_t>::FromError(PerErrc::kIntegrityCorrupted);
        }

        return getFileSizeRes;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "could not find file" << fileName;
        return Result<uint64_t>::FromError(PerErrc::kFileNotFound);
    }
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
Result<FileInfo>
FileStorageImpl::GetFileInfo(StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fileName;
    utils::AbortIfPersistencyNotInitialized();
    // check if the file exists in storage
    auto fileExistsRes { FileStorageImpl::FileExists(fileName) };
    if (!fileExistsRes || !fileExistsRes.Value())
    {
        ARA_PER_LOG_ERROR() << "File Not Exists";
        return Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    }

    struct FileInfo fileInfo
    { };
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat st;

    utils::pmr::String filePath { resolveKey(fileName) };
    utils::pmr::String masterFile { filePath + PerElementHelper::fileSep + PerElementHelper::masterFileName };
    auto forceAtimeRes { FileSystemHelper::forceAtimeUpdate(masterFile.c_str()) };
    if (!forceAtimeRes.HasValue())
    {
        return Result<FileInfo>::FromError(forceAtimeRes.Error());
    }
    if (stat((masterFile.c_str()), &st) == -1)
    {
        ARA_PER_LOG_ERROR() << "failed to open file";
        auto retVal { Result<FileInfo>::FromError(PerErrc::kPhysicalStorageFailure) };
        return retVal;
    }

    fileInfo.creationTime = 0U;
    fileInfo.modificationTime = (static_cast<uint64_t>(st.st_mtim.tv_sec) * 1000000000U) +
                                static_cast<uint64_t>(st.st_mtim.tv_nsec);
    fileInfo.accessTime = (static_cast<uint64_t>(st.st_atim.tv_sec) * 1000000000U) +
                          static_cast<uint64_t>(st.st_atim.tv_nsec);

    auto stateInfo { m_fileStateInfo->getFileStateInfo(filePath.c_str()) };
    if (!stateInfo)
    {
        ARA_PER_LOG_ERROR() << "file state info not exists in map";
        return Result<FileInfo>::FromError(PerErrc::kIntegrityCorrupted);
    }
    fileInfo.fileCreationState = stateInfo.Value().creationState;
    fileInfo.fileModificationState = stateInfo.Value().modificationState;

    return Result<FileInfo>::FromValue(fileInfo);
}

ara::core::Result<uint64_t>
FileStorageImpl::calculateFileGroupSizeFromPath(utils::pmr::String filePath) noexcept
{
    CHRONO_MEASUREMENT;
    auto result { FileSystemHelper::getOccupiedSize(filePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!result)
    {
        return Result<uint64_t>::FromError(result.Error());
    }

    ARA_PER_LOG_VERBOSE() << "calculated file group size from" << filePath << "is" << result.Value() << "bytes";

    return Result<uint64_t>::FromValue(result.Value());
}

ara::core::Result<uint64_t>
FileStorageImpl::calculateFileGroupSizeFromInitialFile(ara::core::StringView initFilePath,
                                                       std::uint32_t nCopies,
                                                       bool isCrcEnabled) noexcept
{
    CHRONO_MEASUREMENT;

    // The file group size includes the size of the directory where the file group will exist, therefore we need to
    // add the size of the directory
    uint64_t totalSize { GlobalConstants::DIR_METADATA_SIZE };

    // Get the occupied size for the init file
    auto result { FileSystemHelper::getOccupiedSize(initFilePath.data(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "failed to get size of" << initFilePath;
        return Result<uint64_t>::FromError(result.Error());
    }

    auto fileGroupSizeResult { utils::FileSystemHelper::getTotalFileGroupSize(result.Value(), nCopies, isCrcEnabled) };
    if (!fileGroupSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "fileGroupSizeResult calculate error";
        return Result<uint64_t>::FromError(fileGroupSizeResult.Error());
    }

    auto totalSizeResult { utils::CheckedArithmetic<uint64_t>::add(totalSize, fileGroupSizeResult.Value()) };
    if (!totalSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "totalSize calculate error";
        return Result<uint64_t>::FromError(totalSizeResult.Error());
    }
    totalSize = totalSizeResult.Value();
    return ara::core::Result<uint64_t>::FromValue(totalSize);
}

int64_t
FileStorageImpl::calculateMissingParentDirSize() const noexcept
{
    CHRONO_MEASUREMENT;

    int64_t retVal { 0 };

    // If the top level storage directory does not exist, reserve storage for 2 directories to be created (storage dir and user data dir)
    if (FileSystemHelper::getFileType(m_fsConfig.mainDeploymentUri().data()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        retVal = 2 * static_cast<int64_t>(GlobalConstants::DIR_METADATA_SIZE);
    }
    // If the user data directory does not exist, reserve storage for 1 directory to be created (user data dir)
    else if (FileSystemHelper::getFileType(m_userDataDirPath.data()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        retVal = static_cast<int64_t>(GlobalConstants::DIR_METADATA_SIZE);
    }

    ARA_PER_LOG_VERBOSE() << "calculated size of missing parent directories as" << retVal;

    return retVal;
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
        auto rsvResult { m_sizeObserver->reserveStorage(diffSize) };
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
        static_cast<void>(m_sizeObserver->cancelStorage(rsvid));
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result { m_sizeObserver->confirmStorage(rsvid) };
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
    }
    return Result<void>::FromValue();
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
FileStorageImpl::verifyFileIntegrity(ara::core::StringView fileName) const noexcept
{
    CHRONO_MEASUREMENT;

    // If the file has been installed before this check, there should be an entry for it in FileStateInfo
    auto resolvedKey { resolveKey(fileName) };
    if (!m_fileStateInfo->hasFileStateInfo(resolvedKey))
    {
        // If there is no entry, the file has not been installed before and therefore cannot be corrupted
        ARA_PER_LOG_DEBUG() << "new file, no need to check integrity";
        return Result<void>::FromValue();
    }

    // The file is configured and has initial content, so check if the file exists in storage
    auto fileExistsRes { FileStorageImpl::FileExists(fileName) };
    if (!fileExistsRes)
    {
        // Some error happened while checking if the file exists, so return the error
        ARA_PER_LOG_ERROR() << "failed to check if file exists in storage";
        return Result<void>::FromError(fileExistsRes.Error());
    }

    if (!fileExistsRes.Value())
    {
        // The file does not exist in storage, so integrity is corrupted
        ARA_PER_LOG_ERROR() << "file not found in storage, integrity corrupted";
        return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
    }

    return Result<void>::FromValue();
}

}  // namespace file_storage
