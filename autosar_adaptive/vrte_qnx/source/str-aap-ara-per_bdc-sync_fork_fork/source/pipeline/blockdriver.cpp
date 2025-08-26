/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/blockdriver.h"

#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/posix_filehandler.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include <ara/core/pmr/memory_resource.h>

#include <glob.h>
#include <sys/stat.h>
#include <unistd.h>

#include <iostream>
#include <string>
#include <utility>

namespace pipeline
{

using ara::core::Result;
using ara::per::PerErrc;
using utils::GlobalConstants;
using utils::PerElementHelper;
using utils::WorkTransaction;

CBlockDriver::CBlockDriver(ara::core::StringView pathName,
                           const utils::ExtnOpenMode& openMode,
                           const ara::core::pmr::polymorphic_allocator<void>& alloc)
    : CIDriver {}
    , m_alloc { alloc }
    , m_isOpen(false)
    , m_openMutex {}
    , m_fileMap { m_alloc }
    , m_filePath(std::move(pathName), m_alloc)
    , m_fileMode(openMode)
    , m_transaction(nullptr)
{
    CHRONO_MEASUREMENT;
}

CBlockDriver::~CBlockDriver()
{
    static_cast<void>(CBlockDriver::close());
}

/// @detail Dynamic Allocations: 0
Result<void>
CBlockDriver::open()
{
    CHRONO_MEASUREMENT;

    ARA_PER_LOG_VERBOSE() << m_filePath;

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

/// @detail Dynamic Allocations: 0
Result<void>
CBlockDriver::reopen(const utils::ExtnOpenMode& openMode)
{
    CHRONO_MEASUREMENT;

    ARA_PER_LOG_VERBOSE() << m_filePath;

    static_cast<void>(close());

    m_fileMode = openMode;

    return open();
}

/// @detail Dynamic Allocations: 3 Path strings
bool
CBlockDriver::init()
{
    CHRONO_MEASUREMENT;
    bool result { false };

    ARA_PER_LOG_INFO() << m_filePath;

    utils::pmr::String masterFilePath { m_filePath, m_alloc };
    masterFilePath += PerElementHelper::fileSep;
    masterFilePath += PerElementHelper::masterFileName;

    // Check if a transaction is already active
    if (m_transaction == nullptr)
    {
        auto pos { m_filePath.rfind(PerElementHelper::userDataDirName) };
        if (pos == utils::pmr::String::npos)
        {
            ARA_PER_LOG_ERROR() << "unexpected file path" << m_filePath;
            return false;
        }

        m_transaction = std::make_unique<utils::WorkTransaction>(m_filePath.substr(0U, pos), m_filePath.substr(pos));

        if (static_cast<bool>(m_fileMode & utils::ExtnOpenMode::kExtnOut))
        {
            // Transaction is only needed when open for writing
            if (!m_transaction->Start())
            {
                // Start of transaction failed - clean up
                static_cast<void>(m_transaction.reset());
                ARA_PER_LOG_INFO() << "transaction could not be started!";
                return false;
            }
        }
        else
        {
            // In Readonly mode, no transaction is needed, but a check has to be performed
            // if an old transaction failed - and a recovery has to be performed if it did
            auto retVal { m_transaction->RecoverFailed() };

            static_cast<void>(m_transaction.reset());

            if (!retVal)
            {
                return retVal;
            }
        }
    }
    else
    {
        ARA_PER_LOG_INFO() << "A transaction for the path already exists: " << m_filePath;
    }

    // Check if master file is present
    if (fileExists(masterFilePath))
    {
        appendFile(0, masterFilePath);
    }

    // Check the redundancy features
    utils::pmr::String dirSubBaseName_str { m_filePath, m_alloc };
    dirSubBaseName_str += PerElementHelper::fileSep;

    // 1. MOutOfN
    // Get all files with a number postfix in the filename
    // TODO no wildcards - we should know how much files we need
    // - needs a rework! Use std::stol instead of std::stoi because of no-throw
    auto fileListMoN_v { getFileList(dirSubBaseName_str + "[0123456789]*") };
    for (auto& filePath_str : fileListMoN_v)
    {
        auto redundancyFileName_str { getFileName(filePath_str) };
        try
        {
            // stoi throws exception
            int redundancyIndex { std::stoi(redundancyFileName_str.c_str()) };
            appendFile(redundancyIndex, filePath_str);
        }
        catch (const std::invalid_argument& e)
        {
            ARA_PER_LOG_ERROR() << "File: " << redundancyFileName_str
                                << " exception thrown when converting to integer:" << e.what();
        }
        catch (const std::out_of_range& e)
        {
            ARA_PER_LOG_ERROR() << "File: " << redundancyFileName_str
                                << " exception thrown when converting to integer:" << e.what();
        }
    }

    // 2. CRC
    // Get all files in the folder (Could be more than one file: eg. for different
    // algorithm)
    utils::pmr::String crcFilePath { m_filePath, m_alloc };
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
        for (auto it { m_fileMap.begin() }; it != m_fileMap.end(); ++it)
        {
            if (it->first != -1)
            {
                // there is at least one redundant copy, maybe sufficient to retrieve the data
                result = true;
                break;
            }
        }
    }

    return result;
}

/// @detail Dynamic Allocations: 0
ara::core::Result<void>
CBlockDriver::close()
{
    CHRONO_MEASUREMENT;

    // Close the associated files and empty the file map

    ARA_PER_LOG_VERBOSE() << "Closing driver for file" << m_filePath;

    for (auto it { m_fileMap.begin() }; it != m_fileMap.end(); ++it)
    {
        ARA_PER_LOG_VERBOSE() << "Close file handler for idx: " << it->first;

        if (!it->second->Close())
        {
            ARA_PER_LOG_ERROR() << "file handler close failed for idx: " << it->first;
        }

        it->second.reset();
    }
    m_fileMap.clear();

    // Commit the transaction and delete the m_transaction object
    if (m_transaction != nullptr)
    {
        if (!m_transaction->Commit())
        {
            ARA_PER_LOG_ERROR() << "transaction could not be finished!";
        }
        static_cast<void>(m_transaction.reset());
    }

    m_isOpen = false;
    return ara::core::Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 0
ara::core::Result<uint32_t>
CBlockDriver::read(const int32_t index, uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;

    // lock-less open and return if open fails
    auto resultOpen { open() };
    if (!resultOpen)
    {
        ARA_PER_LOG_WARN() << "Open failed!";
        return ara::core::Result<uint32_t>::FromError(resultOpen.Error());
    }

    ARA_PER_LOG_VERBOSE() << "Idx: " << index << ", BlockId : " << blockId;

    utils::pmr::Map<int32_t, std::unique_ptr<utils::IFileHandler>>::iterator it { m_fileMap.find(index) };
    if (it == m_fileMap.end())
    {
        ARA_PER_LOG_ERROR() << "File handler not found!";
        return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound);
    }

    // Seek to the beginning of the given block
    auto seekRes { it->second->Seek(
        utils::IFileHandler::Origin::kBeginning,
        static_cast<int64_t>(blockId) * static_cast<int64_t>(GlobalConstants::DRIVER_BLOCK_SIZE)) };
    if (!seekRes)
    {
        ARA_PER_LOG_ERROR() << "Seek failed!";
        return ara::core::Result<uint32_t>::FromError(seekRes.Error());
    }

    // Read the full block into the buffer
    auto readRes { it->second->Read({ block, GlobalConstants::DRIVER_BLOCK_SIZE }) };
    if (!readRes)
    {
        ARA_PER_LOG_ERROR() << "Read failed!";
        return ara::core::Result<uint32_t>::FromError(readRes.Error());
    }

    return ara::core::Result<uint32_t>::FromValue(readRes.Value());
}

/// @detail Dynamic Allocations: path string
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint32_t>
CBlockDriver::write(const int32_t index, uint8_t* block, const uint32_t blockId, const uint32_t dataSize)
{
    CHRONO_MEASUREMENT;

    // lock-less open and return if open fails
    auto resultOpen { open() };
    if (!resultOpen)
    {
        ARA_PER_LOG_ERROR() << "Open failed!";
        return ara::core::Result<uint32_t>::FromError(resultOpen.Error());
    }

    ARA_PER_LOG_VERBOSE() << "Idx: " << index << ", BlockId : " << blockId << " len: " << dataSize;

    utils::pmr::Map<int32_t, std::unique_ptr<utils::IFileHandler>>::iterator it { m_fileMap.find(index) };
    if (it == m_fileMap.end())
    {
        // If the file is not found in the map by the given index, it's because the file was not present when init() was
        // called. Therefore, we need to create a new file handler for it, so that new file content can be written.

        utils::pmr::String filePath { m_alloc };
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
            filePath = m_filePath + PerElementHelper::fileSep;
            filePath += ara::core::to_string(index);
        }

        ARA_PER_LOG_INFO() << "File at path" << filePath << "was not available on initialisation, creating a new handler";

        appendFile(index, filePath);
        it = m_fileMap.find(index);
    }

    // Seek to the beginning of the given block
    // coverity[deref_iterator] By design, the iterator is not accessed beyond the end.
    auto seekRes { it->second->Seek(
        utils::IFileHandler::Origin::kBeginning,
        static_cast<int64_t>(blockId) * static_cast<int64_t>(GlobalConstants::DRIVER_BLOCK_SIZE)) };
    if (!seekRes)
    {
        ARA_PER_LOG_ERROR() << "Seek failed!";
        return ara::core::Result<uint32_t>::FromError(seekRes.Error());
    }

    // Write the full block from the buffer into the file
    auto writeRes { it->second->Write({ block, dataSize }) };
    if (!writeRes)
    {
        ARA_PER_LOG_ERROR() << "Write failed!";
        return ara::core::Result<uint32_t>::FromError(writeRes.Error());
    }

    // Flush the write onto the disk
    auto flushRes { it->second->Flush() };
    if (!flushRes)
    {
        ARA_PER_LOG_ERROR() << "Flush failed!";
        return ara::core::Result<uint32_t>::FromError(flushRes.Error());
    }

    return ara::core::Result<uint32_t>::FromValue(writeRes.Value());
}

/// @detail Dynamic Allocations: 0
ara::core::Result<void>
CBlockDriver::sync()
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_VERBOSE() << "";

    // lock-less open and return if open fails
    auto result { open() };
    if (!result)
    {
        return result;
    }

    // flush output buffer to the file
    for (auto it { m_fileMap.begin() }; it != m_fileMap.end(); ++it)
    {
        if (!it->second->Flush())
        {
            ARA_PER_LOG_ERROR() << "flush failure for Idx " << it->first;
        }
    }

    // Call the POSIX sync() API to sync all fs metadata and cached file data to the filesystem
    ::sync();

    // Store the data also in the transaction (basically Commit & Start in one command, plus
    // some extras)
    if (m_transaction != nullptr)
    {
        if (!m_transaction->Flush())
        {
            ARA_PER_LOG_ERROR() << "transaction could not be flushed!";
        }
    }

    return ara::core::Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 0
ara::core::Result<uint32_t>
CBlockDriver::tell()
{
    CHRONO_MEASUREMENT;
    return ara::core::Result<uint32_t>::FromValue(0U);
}

/// @detail Dynamic Allocations: 0
ara::core::Result<void>
CBlockDriver::seek(const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    (void)blockId;
    return ara::core::Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 4 bytes * files
ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>
CBlockDriver::getFilesInfo()
{
    CHRONO_MEASUREMENT;
    auto result =
        ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo { m_alloc };

    for (auto it { m_fileMap.begin() }; it != m_fileMap.end(); ++it)
    {
        ARA_PER_LOG_VERBOSE() << "file idx : " << it->first;
        CIDriver::FileInfo fileInfo {};
        fileInfo.index = it->first;
        filesInfo.push_back(fileInfo);
    }

    ARA_PER_LOG_VERBOSE() << "files count : " << filesInfo.size();
    if (filesInfo.size() > 0U)
    {
        result.EmplaceValue(filesInfo);
    }

    return result;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: PATH_MAX
utils::pmr::String
CBlockDriver::getFileName(const utils::pmr::String& path_str)
{
    CHRONO_MEASUREMENT;
    ara::core::pmr::polymorphic_allocator<void> alloc = path_str.get_allocator();
    utils::pmr::String fileName_str { path_str, alloc };
    std::size_t pos { path_str.find_last_of(PerElementHelper::fileSep) };
    if (utils::pmr::String::npos != pos)
    {
        fileName_str = path_str.substr(pos + 1U);
    }

    return fileName_str;
}

/// @detail Dynamic Allocations: 0
bool
CBlockDriver::fileExists(const utils::pmr::String& path_str)
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat statbuf;
    /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    return (stat(path_str.c_str(), &statbuf) == 0) && (S_ISREG(statbuf.st_mode));
}

/// @detail Dynamic Allocations: 0
void
CBlockDriver::appendFile(int32_t index, const utils::pmr::String& filePath)
{
    CHRONO_MEASUREMENT;

    // The actual file mode used to open the file must have the read flag enabled, because redundancy checks need to be
    // done even in write-only mode
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "wi 38758 - Exception for BitmaskType.", false) */
    utils::ExtnOpenMode fileMode { m_fileMode | utils::ExtnOpenMode::kExtnIn };

    // In case OpenMode::kAppend was used to open a file, the appending is handled in the blk2io layer, so we should clear the kAppend bit
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "wi 38758 - Exception for BitmaskType.", false) */
    fileMode = (fileMode & ~utils::ExtnOpenMode::kAppend);

    /* RULECHECKER_comment(2, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    m_fileMap.insert(std::make_pair(index, std::make_unique<utils::PosixFileHandler>(filePath.c_str(), fileMode)));
}

/// @detail Dynamic Allocations: Vector of path strings
utils::pmr::Vector<utils::pmr::String>
CBlockDriver::getFileList(const utils::pmr::String& pattern)
{
    CHRONO_MEASUREMENT;
    glob_t glob_result;
    utils::pmr::Vector<utils::pmr::String> fileList_v { pattern.get_allocator() };

    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    if (0 == glob(pattern.c_str(), GLOB_TILDE, NULL, &glob_result))
    {
        for (uint32_t i { 0U }; i < glob_result.gl_pathc; ++i)
        {
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer to list of addresses is not being altered, but the concatenated pointers are being copied as a string
            fileList_v.push_back(utils::pmr::String(glob_result.gl_pathv[i]));
        }
        globfree(&glob_result);
    }
    return fileList_v;
}

/// @detail Dynamic Allocations: 0
const utils::pmr::String&
CBlockDriver::getPathName() const
{
    CHRONO_MEASUREMENT;
    return m_filePath;
}

/// @detail Dynamic Allocations: PATH_MAX
void
CBlockDriver::addDummyFile(const int32_t index)
{
    CHRONO_MEASUREMENT;

    utils::pmr::String filePath { m_alloc };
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
        filePath = m_filePath + PerElementHelper::fileSep;
        filePath += ara::core::to_string(index);
    }

    appendFile(index, filePath);
}

}  // namespace pipeline
