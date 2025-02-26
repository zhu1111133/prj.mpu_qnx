/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "chrono_measurement.h"
#include "file_system_helper.h"
#include "logging.h"
#include "persistency_elmnt_helper.h"

#include "persistency/persistency_container.h"
#include "persistency/persistency_storage_info.h"
#include "update_and_install/backup_file_info.h"
#include "utils/checked_arithmetic.h"
#include "utils/common.h"
#include "utils/global_constants.h"
#include "utils/posix_filehandler.h"

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

namespace utils
{

using utils::FileSystemHelper;

using ara::core::Result;
using ara::core::StringView;
using utils::GlobalConstants;

using ara::per::PerErrc;

using persistency::PersistencyStorageInfo;

/*******************************************************
 *
 *      private methods
 *
 ******************************************************/
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
void
PerElementHelper::computeInternalFiles(const utils::pmr::String perElementPath,
                                       const unsigned int cfgN,
                                       const bool cfgCrc,
                                       utils::pmr::Vector<utils::pmr::String>& perElementInternals)
{
    CHRONO_MEASUREMENT;
    // compute N files path if configured
    for (unsigned int i { 1U }; i <= cfgN; ++i)
    {
        perElementInternals.push_back(computePerMetaFilePath(
            perElementPath,
            ara::core::to_string<ara::core::pmr::polymorphic_allocator<char>>(i, perElementPath.get_allocator())));
    }

    // compute crc file path if configured
    if (cfgCrc == true)
    {
        perElementInternals.push_back(computePerMetaFilePath(
            perElementPath, utils::pmr::String { PerElementHelper::crcFileName, perElementPath.get_allocator() }));
    }

    // compute the master file path
    perElementInternals.push_back(computePerMasterFilePath(perElementPath));

    return;
}

/*******************************************************
 *
 *      public methods
 *
 ******************************************************/
bool
PerElementHelper::setup(const utils::pmr::String perElementPath, const unsigned int cfgN, const bool cfgCrc)
{
    CHRONO_MEASUREMENT;
    utils::pmr::Vector<utils::pmr::String> createFiles { perElementPath.get_allocator() };

    // compute the internal files based on configuration
    computeInternalFiles(perElementPath, cfgN, cfgCrc, createFiles);

    // create all the required files
    for (auto createFile : createFiles)
    {
        if (FileSystemHelper::createRecursive(createFile.c_str(), FileSystemHelper::FileType::E_IS_FILE, false) == false)
        {
            ARA_PER_LOG_ERROR() << "createRecursive failed for : " << createFile;
            return false;
        }
    }

    ARA_PER_LOG_DEBUG() << "successfully set up" << perElementPath << "with n =" << cfgN << "and crc =" << cfgCrc;

    return true;
}

// RULECHECKER_comment(3, 5, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(2, 5, check_max_cyclomatic_complexity, "Complexity is bordering on too much, may need refactoring to make understanding intention easier for reviewers.", true);
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
bool
PerElementHelper::setupFromInitFile(const utils::pmr::String& perElementPath,
                                    StringView initFilePath,
                                    const std::uint32_t cfgN,
                                    ara::core::Optional<config::RedundancyHandling> cfgCrc)
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { perElementPath.get_allocator() };
    utils::pmr::Vector<utils::pmr::String> createFiles { alloc };

    // Create the directory where the file will be copied to
    if (!FileSystemHelper::createRecursive(perElementPath.c_str(), FileSystemHelper::FileType::E_IS_DIRECTORY, false))
    {
        ARA_PER_LOG_ERROR() << "createRecursive failed for" << perElementPath;
        return false;
    }

    // Create master file
    const utils::pmr::String masterFilePath { computePerMasterFilePath(perElementPath), alloc };
    if (!FileSystemHelper::copyRecursive(initFilePath.data(), masterFilePath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "failed to copy init file" << initFilePath << "to" << masterFilePath;
        return false;
    }

    // Create redundant copies if configured
    for (unsigned int i { 1U }; i <= cfgN; ++i)
    {
        const utils::pmr::String redundantFilePath
        {
            computePerMetaFilePath(perElementPath, utils::pmr::String(std::to_string(i))),
            alloc
        };
        if (!FileSystemHelper::copyRecursive(initFilePath.data(), redundantFilePath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "failed to copy init file" << initFilePath << "to" << redundantFilePath;
            return false;
        }
    }

    // Create crc file if configured
    if (cfgCrc.has_value())
    {
        // Initialise CRC for the given configuration
        utils::pmr::Vector<uint64_t> crcBlockVec { alloc };
        auto crcFactory { std::make_shared<CCrcFactory>() };
        std::shared_ptr<utils::CICrc> crc {};
        auto crcConfig { cfgCrc->asCrc() };

        if (!crcConfig.has_value())
        {
            ARA_PER_LOG_ERROR() << "failed to find CRC config";
            return false;
        }

        auto crcRes { crcFactory->create(crcConfig->length(), crcConfig->algorithmFamily()) };
        if (!crcRes)
        {
            ARA_PER_LOG_ERROR() << "CRC object creation failed";
            return false;
        }
        crc = crcRes.Value();

        // Construct buffer to use for reading blocks to

        // coverity[autosar_cpp14_a18_5_8_violation] This is by design to reduce dynamic allocations.
        uint8_t buffer[GlobalConstants::DRIVER_BLOCK_SIZE] {};
        ara::core::Span<uint8_t> span { buffer };

        auto masterFileHandler { std::make_unique<utils::PosixFileHandler>(masterFilePath, utils::ExtnOpenMode::kExtnIn) };
        auto readResult { ara::core::Result<std::uint32_t>::FromValue() };

        // Perform crc calculation block by block
        while (true)
        {
            // Read a block from the file into our buffer
            readResult = masterFileHandler->Read(span);
            if (!readResult)
            {
                ARA_PER_LOG_ERROR() << "failed to read master file for calculating crc" << masterFilePath;
                return false;
            }

            if (readResult.Value() == 0U)
            {
                break;
            }

            // Perform the crc calculation for the block that was read
            auto crcResult { crc->calc(span.data(), readResult.Value(), 0U, true) };
            if (!crcResult)
            {
                ARA_PER_LOG_ERROR() << "CRC calc failed for" << masterFilePath;
                return false;
            }

            crcBlockVec.push_back(crcResult.Value());
        }

        const utils::pmr::String crcFilePath { computePerMetaFilePath(perElementPath, PerElementHelper::crcFileName),
                                               alloc };
        auto crcFileHandler { std::make_unique<utils::PosixFileHandler>(crcFilePath, utils::ExtnOpenMode::kExtnOut) };

        // Get the size of the crc data to be written and a pointer to the start of the data
        Result<uint64_t> multiplyResult { utils::CheckedArithmetic<uint64_t>::multiply(
            crcBlockVec.size(), sizeof(uint64_t)) };
        EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                               "tested.");
        if (!multiplyResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "CRC calc overflow";
            return false;
        }
        uint64_t crcSize64 { multiplyResult.Value() };
        if (std::numeric_limits<uint32_t>::max() < crcSize64)
        {
            ARA_PER_LOG_ERROR() << "CRC calc overflow";
            return false;
        }
        EXCLUDE_COVERAGE_END();
        uint32_t crcSize { static_cast<uint32_t>(crcSize64) };
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        uint8_t* crcData { reinterpret_cast<uint8_t*>(crcBlockVec.data()) };

        // Write crc to the file
        while (crcSize > 0U)
        {
            // Get the size of the next block to write - maxes out at full block size
            uint32_t writeSize { std::min(crcSize, uint32_t(GlobalConstants::DRIVER_BLOCK_SIZE)) };

            // Write the next block to the file
            auto writeResult { crcFileHandler->Write(ara::core::Span<uint8_t>(crcData, writeSize)) };
            if (writeResult)
            {
                if (writeSize != writeResult.Value())
                {
                    ARA_PER_LOG_ERROR() << "wrote fewer CRC bytes (" << writeResult.Value() << ") than expected ("
                                        << writeSize << ")";
                    return false;
                }
            }
            else
            {
                ARA_PER_LOG_ERROR() << "CRC write failed with error:" << writeResult.Error().Value();
                return false;
            }

            // Advance the write position and size as appropriate
            crcSize -= writeResult.Value();
            // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "Safe implicit conversion, iterator template.", true)
            crcData = std::next(crcData, writeResult.Value());
        }

        crcFileHandler->Flush();
    }

    ARA_PER_LOG_DEBUG() << "successfully set up" << perElementPath << "from initial file";

    return true;
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
bool
PerElementHelper::verify(const utils::pmr::String perElementPath,
                         const unsigned int cfgM,
                         const unsigned int cfgN,
                         const bool cfgCrc)
{
    CHRONO_MEASUREMENT;
    utils::pmr::Vector<utils::pmr::String> internalFiles { perElementPath.get_allocator() };

    // compute the internal files based on configuration
    computeInternalFiles(perElementPath, cfgN, cfgCrc, internalFiles);

    utils::pmr::String masterPath { computePerMasterFilePath(perElementPath) };
    utils::pmr::String crcPath { computePerMetaFilePath(
        perElementPath, utils::pmr::String { PerElementHelper::crcFileName, perElementPath.get_allocator() }) };
    unsigned int errorRedundantFilesCount { 0U };

    // verify all the required files are present
    for (auto internalFile : internalFiles)
    {
        if (FileSystemHelper::getFileType(internalFile.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
        {
            if ((internalFile == masterPath) && (cfgN == 0U))
            {
                // Master is corrupted and MoN is not configured
                ARA_PER_LOG_ERROR() << "Master is corrupted and MoN is not configured";
                return false;
            }
            else if (internalFile == crcPath)
            {
                ARA_PER_LOG_ERROR() << "crc file doesn't exist";
                return false;
            }
            else
            {
                ++errorRedundantFilesCount;
            }
        }
    }

    if (cfgN > 0U)
    {
        // check if valid files is equal or more than minimum valid database
        // there could be N redundant and 1 golden copy
        int64_t lhs { (static_cast<int64_t>(cfgN) + 1) - static_cast<int64_t>(errorRedundantFilesCount) };
        if (lhs < static_cast<int64_t>(cfgM))
        {
            return false;
        }
    }

    return true;
}

bool
PerElementHelper::remove(const utils::pmr::String perElementPath)
{
    CHRONO_MEASUREMENT;
    return FileSystemHelper::removeRecursive(perElementPath.c_str());
}

utils::pmr::String
PerElementHelper::computePerMetaFilePath(const utils::pmr::String perElementPath, const utils::pmr::String perMetaFile)
{
    CHRONO_MEASUREMENT;
    return perElementPath + PerElementHelper::fileSep + perMetaFile;
}

utils::pmr::String
PerElementHelper::computePerMasterFilePath(const utils::pmr::String perElementPath)
{
    CHRONO_MEASUREMENT;
    return perElementPath + PerElementHelper::fileSep + PerElementHelper::masterFileName;
}

utils::pmr::String
PerElementHelper::getStorageUserDataPath(const utils::pmr::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::userDataDirName;
}

utils::pmr::String
PerElementHelper::getStorageWorkTransactionPath(const utils::pmr::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::workTransactionDirName;
}

utils::pmr::String
PerElementHelper::getStorageBackupDirPath(const utils::pmr::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::backupDirName;
}

}  // namespace utils
