/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/blockdriver.h"

#include "pipeline/posix_filehandler.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <glob.h>
#include <sys/stat.h>
#include <unistd.h>

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace pipeline
{

using ara::core::Result;
using ara::per::PerErrc;
using utils::GlobalConstants;
using utils::Log;
using utils::PerElementHelper;
using utils::WorkTransaction;

CBlockDriver::CBlockDriver(ara::core::StringView pathName, const ExtnOpenMode& openMode)
    : m_isOpen(false)
    , m_openMutex {}
    , m_fileMap {}
    , m_filePath(std::move(pathName))
    , m_fileMode(openMode)
    , m_transaction(nullptr)
{
    CHRONO_MEASUREMENT;
}

CBlockDriver::~CBlockDriver()
{
    static_cast<void>(CBlockDriver::close());
}

Result<void>
CBlockDriver::open()
{
    CHRONO_MEASUREMENT;

    Log.LogVerbose() << "CBlockDriver::open()" << m_filePath;

    if (!m_isOpen)
    {
        // open
        std::lock_guard<std::mutex> lock { m_openMutex };
        if (!m_isOpen)
        {
            if (!init())
            {
                return Result<void>::FromError(PerErrc::kStorageNotFound);
            }
            m_isOpen = true;
        }
    }

    // do nothing, it is already opened
    return Result<void>::FromValue();
}

Result<void>
CBlockDriver::reopen(const ExtnOpenMode& openMode)
{
    CHRONO_MEASUREMENT;

    Log.LogVerbose() << "CBlockDriver::reopen()" << m_filePath;

    static_cast<void>(close());

    m_fileMode = openMode;

    return open();
}

bool
CBlockDriver::init()
{
    CHRONO_MEASUREMENT;
    bool result = false;

    Log.LogInfo() << "CBlockDriver::init() " << m_filePath;

    ara::core::String masterFilePath { m_filePath };
    masterFilePath += PerElementHelper::fileSep;
    masterFilePath += PerElementHelper::masterFileName;

    // Check if a transaction is already active
    if (!m_transaction)
    {
        auto pos = m_filePath.rfind(PerElementHelper::userDataDirName);
        if (pos == ara::core::String::npos)
        {
            Log.LogError() << "CBlockDriver::" << __func__ << "unexpected file path" << m_filePath;
            return false;
        }

        m_transaction = new WorkTransaction(m_filePath.substr(0, pos), m_filePath.substr(pos));

        if (static_cast<bool>(m_fileMode & ExtnOpenMode::kExtnOut))
        {
            // Transaction is only needed when open for writing
            if (!m_transaction->Start())
            {
                // Start of transaction failed - clean up
                delete m_transaction;
                m_transaction = nullptr;
                Log.LogError() << "CBlockDriver::init() transaction could not be started!";
                return false;
            }
        }
        else
        {
            // In Readonly mode, no transaction is needed, but a check has to be performed
            // if an old transaction failed - and a recovery has to be performed if it did
            auto retVal = m_transaction->RecoverFailed();

            delete m_transaction;
            m_transaction = nullptr;

            if (!retVal)
            {
                return retVal;
            }
        }
    }
    else
    {
        Log.LogInfo() << "CBlockDriver::init() A transaction for the path already exists: " << m_filePath;
    }

    // Check if master file is present
    if (fileExists(masterFilePath))
    {
        appendFile(0, masterFilePath);
    }

    // Check the redundancy features
    ara::core::String dirSubBaseName_str { m_filePath };
    dirSubBaseName_str += PerElementHelper::fileSep;

    // 1. MOutOfN
    // Get all files with a number postfix in the filename
    // TODO no wildcards - we should know how much files we need
    // - needs a rework! Use std::stol instead of std::stoi because of no-throw
    auto fileListMoN_v = getFileList(dirSubBaseName_str + "[0123456789]*");
    for (auto& filePath_str : fileListMoN_v)
    {
        auto redundancyFileName_str = getFileName(filePath_str);
        try
        {
            // stoi throws exception
            int redundancyIndex = std::stoi(redundancyFileName_str.c_str());
            appendFile(redundancyIndex, filePath_str);
        }
        catch (const std::exception& e)
        {
            Log.LogError() << "CBlockDriver::init() File: " << redundancyFileName_str
                           << " exception thrown when converting to integer:" << e.what();
        }
    }

    // 2. CRC
    // Get all files in the folder (Could be more than one file: eg. for different
    // algorithm)
    ara::core::String crcFilePath { m_filePath };
    crcFilePath += PerElementHelper::fileSep;
    crcFilePath += PerElementHelper::crcFileName;
    if (fileExists(crcFilePath))
    {
        // the crc file is present, add it to the map
        appendFile(-1, crcFilePath);
    }

    // Check if Master file was found
    if (m_fileMap.find(0) != m_fileMap.end())
    {
        // Master file is present
        result = true;
    }
    else
    {
        // Master file is not present
        // if redundant copies are also not present, then return false
        // since there is no enough information to recover the data

        // loop through and check if redundant copies are there
        for (auto it = m_fileMap.begin(); it != m_fileMap.end(); ++it)
        {
            if (it->first != -1)
            {
                // there is atleast one redundant copy, maybe sufficient to retrieve the data
                result = true;
                break;
            }
        }
    }

    return result;
}

ara::core::Result<void>
CBlockDriver::close()
{
    CHRONO_MEASUREMENT;

    // Close the associated files and empty the file map

    Log.LogVerbose() << "CBlockDriver::close()";
    for (auto entry : m_fileMap)
    {
        Log.LogVerbose() << "CBlockDriver::close() Close file handler for idx: " << entry.first;
        IFileHandler* handler = entry.second;

        if (!handler->Close())
        {
            Log.LogError() << "CBlockDriver::close() file handler close failed for idx: " << entry.first;
        }

        delete handler;
    }
    m_fileMap.clear();

    // Commit the transaction and delete the m_transaction object
    if (m_transaction)
    {
        if (!m_transaction->Commit())
        {
            Log.LogError() << "CBlockDriver::close() transaction could not be finished!";
        }
        delete m_transaction;
        m_transaction = nullptr;
    }

    m_isOpen = false;
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<uint32_t>
CBlockDriver::read(const int32_t index, uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;

    // lock-less open and return if open fails
    auto resultOpen = open();
    if (!resultOpen)
    {
        Log.LogError() << "CBlockDriver::read() Open failed!";
        return ara::core::Result<uint32_t>::FromError(resultOpen.Error());
    }

    Log.LogVerbose() << "CBlockDriver::read() Idx: " << index << ", BlockId : " << blockId;

    ara::core::Map<int32_t, IFileHandler*>::iterator it = m_fileMap.find(index);
    if (it == m_fileMap.end())
    {
        Log.LogError() << "CBlockDriver::read() File handler not found!";
        return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound);
    }

    IFileHandler* handler = it->second;

    // Seek to the beginning of the given block
    auto seekRes = handler->Seek(IFileHandler::Origin::kBeginning,
                                 static_cast<int64_t>(blockId) * static_cast<int64_t>(GlobalConstants::driverBlockSize));
    if (!seekRes)
    {
        Log.LogError() << "CBlockDriver::read() Seek failed!";
        return ara::core::Result<uint32_t>::FromError(seekRes.Error());
    }

    // Read the full block into the buffer
    auto readRes = handler->Read({ reinterpret_cast<char*>(block), GlobalConstants::driverBlockSize });
    if (!readRes)
    {
        Log.LogError() << "CBlockDriver::read() Read failed!";
        return ara::core::Result<uint32_t>::FromError(readRes.Error());
    }

    return ara::core::Result<uint32_t>::FromValue(readRes.Value());
}

ara::core::Result<uint32_t>
CBlockDriver::write(const int32_t index, uint8_t* block, const uint32_t blockId, const uint32_t dataSize)
{
    CHRONO_MEASUREMENT;

    // lock-less open and return if open fails
    auto resultOpen = open();
    if (!resultOpen)
    {
        Log.LogError() << "CBlockDriver::write() Open failed!";
        return ara::core::Result<uint32_t>::FromError(resultOpen.Error());
    }

    Log.LogVerbose() << "CBlockDriver::write() Idx: " << index << ", BlockId : " << blockId << " len: " << dataSize;

    ara::core::Map<int32_t, IFileHandler*>::iterator it = m_fileMap.find(index);
    if (it == m_fileMap.end())
    {
        // If the file is not found in the map by the given index, it's because the file was not present when init() was
        // called. Therefore, we need to create a new file handler for it, so that new file content can be written.

        ara::core::String filePath {};
        if (index == -1)
        {
            filePath = m_filePath + PerElementHelper::fileSep + PerElementHelper::crcFileName;
        }
        else if (index == 0)
        {
            filePath = m_filePath + PerElementHelper::fileSep + PerElementHelper::masterFileName;
        }
        else
        {
            filePath = m_filePath + PerElementHelper::fileSep + ara::core::to_string(index);
        }

        Log.LogInfo() << "File at path" << filePath << "was not available on initialisation, creating a new handler";

        appendFile(index, filePath);
        it = m_fileMap.find(index);
    }

    IFileHandler* handler = it->second;

    // Seek to the beginning of the given block
    auto seekRes = handler->Seek(IFileHandler::Origin::kBeginning,
                                 static_cast<int64_t>(blockId) * static_cast<int64_t>(GlobalConstants::driverBlockSize));
    if (!seekRes)
    {
        Log.LogError() << "CBlockDriver::write() Seek failed!";
        return ara::core::Result<uint32_t>::FromError(seekRes.Error());
    }

    // Write the full block from the buffer into the file
    auto writeRes = handler->Write({ reinterpret_cast<const char*>(block), dataSize });
    if (!writeRes)
    {
        Log.LogError() << "CBlockDriver::write() Write failed!";
        return ara::core::Result<uint32_t>::FromError(writeRes.Error());
    }

    // Flush the write onto the disk
    auto flushRes = handler->Flush();
    if (!flushRes)
    {
        Log.LogError() << "CBlockDriver::write() Flush failed!";
        return ara::core::Result<uint32_t>::FromError(flushRes.Error());
    }

    return ara::core::Result<uint32_t>::FromValue(writeRes.Value());
}

ara::core::Result<void>
CBlockDriver::sync()
{
    CHRONO_MEASUREMENT;
    Log.LogVerbose() << "CBlockDriver::sync()";

    // lock-less open and return if open fails
    auto result = open();
    if (!result)
    {
        return result;
    }

    // flush ouput buffer to the file
    for (auto element : m_fileMap)
    {
        if (!element.second->Flush())
        {
            Log.LogError() << "CBlockDriver::sync() flush failure for Idx " << element.first;
        }
    }

    // Call the POSIX sync() API to sync all fs metadata and cached file data to the filesystem
    ::sync();

    // Store the data also in the transaction (basically Commit & Start in one command, plus
    // some extras)
    if (m_transaction)
    {
        if (!m_transaction->Flush())
        {
            Log.LogError() << "CBlockDriver::sync() transaction could not be flushed!";
        }
    }

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<uint32_t>
CBlockDriver::tell()
{
    CHRONO_MEASUREMENT;
    return ara::core::Result<uint32_t>::FromValue(0U);
}

ara::core::Result<void>
CBlockDriver::seek(const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    (void)blockId;
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<ara::core::Vector<CIDriver::FileInfo>>
CBlockDriver::getFilesInfo()
{
    CHRONO_MEASUREMENT;
    auto result =
        ara::core::Result<ara::core::Vector<CIDriver::FileInfo>>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    ara::core::Vector<CIDriver::FileInfo> filesInfo;

    for (auto element : m_fileMap)
    {
        Log.LogVerbose() << "CBlockDriver::getFilesInfo file idx : " << element.first;
        CIDriver::FileInfo fileInfo;
        fileInfo.index = element.first;
        filesInfo.push_back(fileInfo);
    }

    Log.LogVerbose() << "CBlockDriver::getFilesInfo files count : " << filesInfo.size();
    if (filesInfo.size() > 0U)
    {
        result.EmplaceValue(filesInfo);
    }

    return result;
}

/**
 * \brief Directory name out of the path
 */
ara::core::String
CBlockDriver::getDirName(const ara::core::String& path_str)
{
    CHRONO_MEASUREMENT;
    ara::core::String dirName_str = "";
    std::size_t pos = path_str.find_last_of(PerElementHelper::fileSep);
    if (ara::core::String::npos != pos)
    {
        dirName_str = path_str.substr(0U, pos);
    }
    return dirName_str;
}

ara::core::String
CBlockDriver::getFileName(const ara::core::String& path_str)
{
    CHRONO_MEASUREMENT;
    ara::core::String fileName_str = path_str;
    std::size_t pos = path_str.find_last_of(PerElementHelper::fileSep);
    if (ara::core::String::npos != pos)
    {
        fileName_str = path_str.substr(pos + 1U);
    }

    return fileName_str;
}

bool
CBlockDriver::fileExists(const ara::core::String& path_str)
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat statbuf;
    /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    return (stat(path_str.c_str(), &statbuf) == 0) && (S_ISREG(statbuf.st_mode));
}

bool
CBlockDriver::directoryExists(const ara::core::String& path_str)
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat statbuf;
    /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    return ((stat(path_str.c_str(), &statbuf) == 0) && (S_ISDIR(statbuf.st_mode)));
}

void
CBlockDriver::appendFile(int32_t index, const ara::core::String& filePath)
{
    CHRONO_MEASUREMENT;

    // The actual file mode used to open the file must have the read flag enabled, because redundancy checks need to be
    // done even in write-only mode
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    m_fileMap.insert(std::make_pair(index, new PosixFileHandler(filePath.c_str(), m_fileMode | ExtnOpenMode::kExtnIn)));
}

ara::core::Vector<ara::core::String>
CBlockDriver::getFileList(const ara::core::String& pattern)
{
    CHRONO_MEASUREMENT;
    glob_t glob_result;
    ara::core::Vector<ara::core::String> fileList_v;

    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    if (0 == glob(pattern.c_str(), GLOB_TILDE, NULL, &glob_result))
    {
        for (uint32_t i = 0U; i < glob_result.gl_pathc; ++i)
        {
            fileList_v.push_back(ara::core::String(glob_result.gl_pathv[i]));
        }
        globfree(&glob_result);
    }
    return fileList_v;
}

const ara::core::String&
CBlockDriver::getPathName() const
{
    CHRONO_MEASUREMENT;
    return m_filePath;
}

uint64_t
CBlockDriver::getExtendedSize(const uint64_t masterFileSize) const
{
    (void)masterFileSize;
    // Get the size of the BACKUP file managed by WorkTransaction and return it
    // Need to consider whether to get the actual file size or the same size as the Master file
    return 0U;
}

bool
CBlockDriver::addDummyFile(const int32_t index)
{
    CHRONO_MEASUREMENT;

    ara::core::String filePath {};
    if (index == -1)  // crc file
    {
        filePath = m_filePath + PerElementHelper::fileSep + PerElementHelper::crcFileName;
    }
    else if (index == 0)  // master file
    {
        filePath = m_filePath + PerElementHelper::fileSep + PerElementHelper::masterFileName;
    }
    else  // redundant copy
    {
        filePath = m_filePath + PerElementHelper::fileSep + ara::core::to_string(index);
    }

    appendFile(index, filePath);

    return true;
}

}  // namespace pipeline
