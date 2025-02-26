/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "blockdriver.h"
#include "redundancy.h"

#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/memory_resource.h>

#include <cstdlib>
#include <limits>
#include <utility>

namespace pipeline
{

using ara::core::Result;
using ara::per::PerErrc;

using config::RedundancyHandling;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::GlobalConstants;

Redundancy::Redundancy(const ara::core::pmr::polymorphic_allocator<void>& alloc) : CIPipe {}, m_alloc { alloc }
{ }

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::parseConfig(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;
    // check the storage has the redundancy
    if (!storageConfig.redundancyHandlings().empty())
    {
        auto crcFactory { std::make_shared<CCrcFactory>() };

        // check if MOutOfN is configured
        auto mnOpt { storageConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N) };
        if (mnOpt.has_value())
        {
            auto mn { *mnOpt->asMOutOfN() };
            m_redunEnabled = true;
            m_redunM = mn.mike();
            m_redunN = mn.november();
            ARA_PER_LOG_INFO() << "MOutOfN configured M:" << m_redunM << " N:" << m_redunN;
            auto crc { crcFactory->create(static_cast<uint32_t>(CRC_DEFAULT_LENGTH_BITS), CrcAlgo::CRC_ETHERNET) };
            if (crc)
            {
                m_blockCrc = crc.Value();
            }
            else
            {
                ARA_PER_LOG_ERROR() << "CRC32 object creation failed";
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }

        // check if CRC is configured
        auto crcOpt { storageConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC) };
        if (crcOpt.has_value())
        {
            auto crc { *crcOpt->asCrc() };
            m_crcEnabled = true;
            auto crcAlgo { crc.algorithmFamily() };
            m_crcAlgoLenBits = crc.length();

            ARA_PER_LOG_INFO()
                << "CRC configured Algo:" << static_cast<typename std::underlying_type<CrcAlgo>::type>(crcAlgo)
                << " length:" << m_crcAlgoLenBits;

            auto crcRes { crcFactory->create(m_crcAlgoLenBits, crcAlgo) };
            if (crcRes.HasValue())
            {
                m_elementCrc = crcRes.Value();
            }
            else
            {
                ARA_PER_LOG_ERROR() << "CRC object creation failed";
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
    }
    return Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::connectDriver(std::shared_ptr<CIDriver> driver)
{
    CHRONO_MEASUREMENT;
    // move is faster than copy here, copy would do additional atomic inc/dec on the pointer
    m_driver = std::move(driver);
    if (!m_driver)
    {
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    return Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    CHRONO_MEASUREMENT;
    m_next = std::move(pipe);
    if (!m_next)
    {
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    return Result<void>::FromValue();
}

/// @detail Dynamic Allocations: 0
Result<uint32_t>
Redundancy::read(uint8_t* block, const uint32_t blockId, CheckValidity checkValidity)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result { 0 };

    if (!block)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(checkValidity))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // forward call to the next pipe if there is one
    if (m_next)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_next blockId:" << blockId;
        result = m_next->read(block, blockId, checkValidity);
    }
    // read the block from blockdriver ourselves
    else if (m_driver)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_driver blockId:" << blockId;
        result = m_driver->read(DRIVER_FILE_INDEX_ORIG, block, blockId);
    }
    else
    {
        // no next pipe nor a blockdriver available - some error in pipe construction, report error
        ARA_PER_LOG_ERROR() << "neither m_next nor m_driver is valid blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    // perform redundancy check and implicit recovery, even if a block failed for a master or golden copy
    // it is possible to be recovered from M out of N
    if (m_crcEnabled || m_redunEnabled)
    {
        ARA_PER_LOG_DEBUG() << "check redundancy and perform implicit recover";
        result = implicitRecovery(block, blockId, result);
    }

    return result;
}

/// @detail Dynamic Allocations: 0
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
Result<uint32_t>
Redundancy::write(uint8_t* block, const uint32_t blockId, uint32_t datasize, CheckValidity checkValidity)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result { 0 };

    if (!block)
    {
        ARA_PER_LOG_ERROR() << "buffer block is null blockId:" << blockId << " datasize:" << datasize;
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(checkValidity))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // forward call to the next pipe if there is one
    if (m_next)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_next blockId:" << blockId << " datasize:" << datasize;
        result = m_next->write(block, blockId, datasize, checkValidity);
    }
    else if (m_driver)
    {
        // write the block via blockdriver ourselves
        ARA_PER_LOG_DEBUG() << "fwd to m_driver blockId:" << blockId << " datasize:" << datasize;
        result = m_driver->write(DRIVER_FILE_INDEX_ORIG, block, blockId, datasize);
    }
    else
    {
        // no next pipe nor a blockdriver available - some error in pipe construction and report error
        ARA_PER_LOG_ERROR() << "neither m_next nor m_driver is valid";

        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    if (result)
    {
        Result<void> redunFnResult {};
        // write the element CRC if configured
        if (m_crcEnabled)
        {
            ARA_PER_LOG_DEBUG() << "CRC configured call writeBlockCrc";
            redunFnResult = writeBlockCrc(block, blockId, datasize);
            // error occurred propagate it
            if (!redunFnResult)
            {
                ARA_PER_LOG_ERROR() << "writeBlockCrc failed with error:" << redunFnResult.Error().Value();

                result.EmplaceError(redunFnResult.Error());
            }
        }

        // write the MoN redundancy if configured
        if (m_redunEnabled)
        {
            ARA_PER_LOG_DEBUG() << "CRC configured call writeBlockMOutOfN";
            redunFnResult = writeBlockMOutOfN(block, blockId, datasize);
            // error occurred propagate it
            if (!redunFnResult)
            {
                ARA_PER_LOG_ERROR() << "writeBlockMOutOfN failed with error:" << redunFnResult.Error().Value();

                result.EmplaceError(redunFnResult.Error());
            }
        }
    }
    else
    {
        // obtaining the block returned an error
        ARA_PER_LOG_ERROR() << "fwd to m_next or m_driver failed with error:" << result.Error().Value();
    }

    return result;
}

/// @detail Dynamic Allocations: 0
Result<uint32_t>
Redundancy::recover(uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result { 0 };

    if (!block)
    {
        ARA_PER_LOG_ERROR() << "block is null blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(CheckValidity::SKIP))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // read the block with implicit recovery
    return read(block, blockId, CheckValidity::SKIP);
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::ioctl(PipeIoctl cmd, void* args)
{
    CHRONO_MEASUREMENT;
    Result<void> result { Result<void>::FromError(PerErrc::kExtInternal) };

    // there is another pipe to call
    if (m_next)
    {
        result = m_next->ioctl(cmd, args);
    }
    // this pipe is the last in line
    else if (m_driver)
    {
        switch (cmd)
        {
            case PipeIoctl::SYNC:
                result = m_driver->sync();
                break;
            case PipeIoctl::REOPEN:
            {
                // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
                utils::ExtnOpenMode* openMode { reinterpret_cast<utils::ExtnOpenMode*>(args) };
                if (openMode)
                {
                    result = m_driver->reopen(*openMode);
                    m_crcBlockVector.clear();
                }
                break;
            }
            case PipeIoctl::RESET:
                if (m_crcEnabled)
                {
                    ARA_PER_LOG_DEBUG() << "CRC configured, reading the metadata crc file";

                    result = readBlockCrcTable();
                }
                else
                {
                    ARA_PER_LOG_DEBUG() << "CRC not configured, nothing to do";
                    result.EmplaceValue();
                }
                break;
            case PipeIoctl::CLOSE:
            {
                result = m_driver->close();
                m_crcBlockVector.clear();
                break;
            }
            default:
                break;
        }
    }
    return result;
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::seek_p(const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    if (m_next)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_next blockId:" << blockId;
        return m_next->seek_p(blockId);
    }
    else if (m_driver)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_driver blockId:" << blockId;
        return m_driver->seek(blockId);
    }

    return Result<void>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations: 0
Result<uint32_t>
Redundancy::tell_p()
{
    CHRONO_MEASUREMENT;
    if (m_next)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_next";
        return m_next->tell_p();
    }
    else if (m_driver)
    {
        ARA_PER_LOG_DEBUG() << "fwd to m_driver";
        return m_driver->tell();
    }

    return Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::readBlockCrcTable()
{
    CHRONO_MEASUREMENT;
    uint32_t crcBlockId { 0U };
    // coverity[autosar_cpp14_a0_1_1_violation] because it complicates the code and reduces readability.
    uint32_t readBytes { 0U };
    Result<void> result { Result<void>::FromValue() };
    m_crcBlockVector.clear();
    do {

        // coverity[autosar_cpp14_a18_5_8_violation] This is by design to reduce dynamic allocations.
        ara::core::Array<uint8_t, GlobalConstants::DRIVER_BLOCK_SIZE> block;

        auto driverResult { m_driver->read(DRIVER_FILE_INDEX_CRC, block.data(), crcBlockId) };

        if (driverResult)
        {
            readBytes = driverResult.Value();
        }
        else
        {
            // The integrity of the storage could not be established. This can happen when the structure of a key value
            // database is corrupted, or a read-only file has no content crc file could have had a problem
            result.EmplaceError(ara::per::PerErrc::kIntegrityCorrupted);

            ARA_PER_LOG_ERROR() << "unable to read from the metadata crc file block:" << crcBlockId
                                << " error:" << result.Error().Value();

            break;
        }

        // RULECHECKER_comment(2, 1, check_underlying_narrowing_conversion, "No narrowing conversion. Uses the size value of the bigger data type, doesn't convert from it.", false)
        // Fill the vector with 64b CRC values from the 8b values in the read array
        constexpr uint32_t block_size { sizeof(uint64_t) };
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] u32 / u32 = u32 but coverity sees as u64.
        size_t valuesInBlock { static_cast<size_t>(readBytes / block_size) };
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
        size_t i { 0 };
        while (i < valuesInBlock)
        {
            // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
            uint64_t crcEntry { 0 };
            memcpy(&crcEntry, &block[i * sizeof(uint64_t)], sizeof(uint64_t));  // copy 64b values from 8b array
            m_crcBlockVector.emplace_back(crcEntry);
            ++i;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        ++crcBlockId;
    }
    while (readBytes == GlobalConstants::DRIVER_BLOCK_SIZE);

    return result;
}

/// @detail Dynamic Allocations: 0
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<uint32_t>
Redundancy::checkBlockCrc(uint8_t* block,
                          const uint32_t blockId,
                          const Result<uint32_t> origResult,
                          const Result<uint64_t> masterFileCrc) const
{
    CHRONO_MEASUREMENT;

    // check if Element CRC was configured
    if (m_elementCrc == nullptr)
    {
        ARA_PER_LOG_ERROR() << "element crc is null for blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    if (m_crcBlockVector.size() <= blockId)
    {
        // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "An implicit conversion changes the underlying signedness of the expression, this has to be addressed and fixed.", true)
        if (origResult && (origResult.Value() == 0))
        {
            // no data is read for the block to actually perform CRC, non existent block
            return Result<uint32_t>::FromValue();
        }
        else
        {
            // crc entry not found - validation error returned
            ARA_PER_LOG_ERROR() << "entry in meta data crc file not found for blockId:" << blockId;
            return Result<uint32_t>::FromError(PerErrc::kValidationFailed);
        }
    }

    if (masterFileCrc && (masterFileCrc == m_crcBlockVector.at(blockId)))
    {
        // Found a valid copy, return the original result
        ARA_PER_LOG_DEBUG() << "master file CRC match at blockId" << blockId;
        return origResult;
    }

    // starting at 1 because index 0 was master and already read from the driver
    for (uint32_t i { 1U }; i <= m_redunN; i++)
    {
        // Read data into the block that was passed as a argument when calling this function. If the function returns
        // successfully, the block contains content from a "golden copy" and can be used as valid data. We use static
        // cast here, because i will always be a non-negative integer
        auto len { m_driver->read(static_cast<int32_t>(i), block, blockId) };
        if (!len)
        {
            ARA_PER_LOG_ERROR() << "read failed for copy:" << i << " blockId:" << blockId;
            continue;
        }

        auto crc { m_elementCrc->calc(block, len.Value(), 0U, true) };
        if (crc && (crc.Value() == m_crcBlockVector.at(blockId)))
        {
            // We have found a valid copy, but it's not the original master file, so we need to notify the user of recovery
            m_recoveredFlag = true;

            ARA_PER_LOG_DEBUG() << "redundant copy" << i << "CRC match at blockId" << blockId;
            return len;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "crc calc failed for redundant copy" << i << "at blockId:" << blockId
                                << " length:" << len.Value();
        }
    }

    ARA_PER_LOG_DEBUG() << "no valid copy found at blockId" << blockId;
    return Result<uint32_t>::FromError(ara::per::PerErrc::kValidationFailed);
}

/// @detail Dynamic Allocations: Map of file index and CRC uint32 uint64
Result<uint32_t>
Redundancy::checkBlockMOutOfN(uint8_t* block, uint32_t blockId, ara::core::Result<uint64_t> masterFileCrc) const
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result { ara::per::PerErrc::kValidationFailed };

    if (m_blockCrc == nullptr)
    {
        ARA_PER_LOG_ERROR() << "block crc is null blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    // mapping the crc and occurrence counter
    utils::pmr::Map<uint64_t, uint32_t> blockMap { m_alloc };
    // coverity[autosar_cpp14_a0_1_1_violation] because it complicates the code and reduces readability.
    bool crcOrigflag { false };

    if (masterFileCrc)
    {
        // add the master file CRC block to the map
        blockMap[masterFileCrc.Value()] = 1U;
        crcOrigflag = true;
    }

    // starting at 1 because index 0 was master and already read from the driver
    for (uint32_t i { 1U }; i <= m_redunN; i++)
    {
        // Read data into the block that was passed as a argument when calling this function. If the function returns
        // successfully, the block contains content from a "golden copy" and can be used as valid data. We use static
        // cast here, because i will always be a non-negative integer
        auto len { m_driver->read(static_cast<int32_t>(i), block, blockId) };
        if (!len)
        {
            ARA_PER_LOG_ERROR() << "read failed for copy:" << i << " blockId:" << blockId;
            continue;
        }

        auto crc { m_blockCrc->calc(block, len.Value(), 0U, true) };
        if (!crc)
        {
            ARA_PER_LOG_ERROR() << "crc calc failed for copy:" << i << " blockId:" << blockId
                                << " length:" << len.Value();
            continue;
        }

        // element not found - add it
        auto it { blockMap.find(crc.Value()) };
        if (it == blockMap.end())
        {
            blockMap[crc.Value()] = 1U;
        }
        else
        {
            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            blockMap[crc.Value()] += 1U;
        }

        // correct numbers of blocks reaches the goal, found the one block
        if (blockMap[crc.Value()] >= m_redunM)
        {
            ARA_PER_LOG_DEBUG() << "minimum valid count found blockId:" << blockId << " length:" << len.Value()
                                << " crc:" << crc.Value();

            // at this point the buffer is already filled with recovered data
            result.EmplaceValue(len.Value());
            if ((!crcOrigflag) || (crc.Value() != masterFileCrc.Value()))
            {
                m_recoveredFlag = true;
            }
            break;
        }
    }

    return result;
}

/// @detail Dynamic Allocations: 0
Result<uint32_t>
Redundancy::implicitRecovery(uint8_t* block, const uint32_t blockId, const Result<uint32_t> origResult)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result { origResult };

    // +--------+--------------------+--------------------+--------------------+
    // | Master |     M out of N     |         CRC        |                    |
    // +--------+------------+-------+------------+-------+      Result        |
    // | Valid  | Configured | Valid | Configured | Valid |                    |
    // +--------+------------+-------+------------+-------+--------------------+
    // | 0      | 0          | x     | 0          | x     | Master             |
    // | 1      | 0          | x     | 0          | x     | Master             |
    // | 0      | 0          | x     | 1          | 0     | kValidationFailed  |
    // | 1      | 0          | x     | 1          | 0     | kValidationFailed  |
    // | 0      | 0          | x     | 1          | 1     | kValidationFailed  |
    // | 1      | 0          | x     | 1          | 1     | Master             |
    // | 0      | 1          | 0     | 0          | x     | kValidationFailed  |
    // | 1      | 1          | 0     | 0          | x     | kValidationFailed  |
    // | 0      | 1          | 1     | 0          | x     | Recover MOutOfN    |
    // | 1      | 1          | 1     | 0          | x     | Master             |
    // | 0      | 1          | 0     | 1          | 0     | kValidationFailed  |
    // | 1      | 1          | 0     | 1          | 0     | kValidationFailed  |
    // | 0      | 1          | 0     | 1          | 1     | kValidationFailed  |
    // | 1      | 1          | 0     | 1          | 1     | Master             |
    // | 0      | 1          | 1     | 1          | 0     | Recover MOutOfN    |
    // | 1      | 1          | 1     | 1          | 0     | Recover MOutOfN    |
    // | 0      | 1          | 1     | 1          | 1     | Recover MOutOfN    |
    // | 1      | 1          | 1     | 1          | 1     | Master             |
    // +--------+------------+-------+------------+-------+--------------------+

    Result<uint64_t> masterFileElementCrc = Result<uint64_t>::FromError(PerErrc::kExtInternal);
    Result<uint64_t> masterFileBlockCrc = Result<uint64_t>::FromError(PerErrc::kExtInternal);

    // If the original read was successful, calculate the block and element CRC for the master file as necessary
    // We do this before entering the chekBlockCrc and checkBlockMOutOfN functions, as they manipulate the block
    if (origResult)
    {
        if (m_crcEnabled)
        {
            if (m_elementCrc == nullptr)
            {
                ARA_PER_LOG_ERROR() << "element crc is null for blockId:" << blockId;
                return Result<uint32_t>::FromError(PerErrc::kExtInternal);
            }

            masterFileElementCrc = m_elementCrc->calc(block, origResult.Value(), 0U, true);
            if (!masterFileElementCrc)
            {
                ARA_PER_LOG_WARN() << "CRC calc failed for master blockId:" << blockId
                                   << " length:" << origResult.Value();
            }
        }

        if (m_redunEnabled)
        {
            if (m_blockCrc == nullptr)
            {
                ARA_PER_LOG_ERROR() << "element crc is null for blockId:" << blockId;
                return Result<uint32_t>::FromError(PerErrc::kExtInternal);
            }

            masterFileBlockCrc = m_blockCrc->calc(block, origResult.Value(), 0U, true);
            if (!masterFileBlockCrc)
            {
                ARA_PER_LOG_WARN() << "CRC calc failed for master blockId:" << blockId
                                   << " length:" << origResult.Value();
            }
        }
    }

    // validate the element CRC if configured and read original file was successful
    if (m_crcEnabled)
    {
        result = checkBlockCrc(block, blockId, origResult, masterFileElementCrc);
        if (!result)
        {
            ARA_PER_LOG_WARN() << "CRC failed blockId:" << blockId;
        }
    }

    // recover if redundancy is configured, if CRC is also configured and passed then skip the recovery
    if (m_redunEnabled && (!(m_crcEnabled && result)))
    {
        result = checkBlockMOutOfN(block, blockId, masterFileBlockCrc);
        if (!result)
        {
            ARA_PER_LOG_WARN() << "M out of N failed blockId:" << blockId;
        }
        else if (result && m_crcEnabled)
        {
            m_recoveredFlag = true;
        }
    }
    return result;
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::writeBlockCrc(uint8_t* block, const uint32_t blockId, const uint32_t length)
{
    CHRONO_MEASUREMENT;
    Result<void> result { Result<void>::FromValue() };
    if (m_elementCrc != nullptr)
    {
        // perform the crc calculation if the crc pointer is not null
        auto crcResult { m_elementCrc->calc(block, length, 0U, true) };
        if (!crcResult)
        {
            ARA_PER_LOG_ERROR() << "CRC calc failed blockId:" << blockId << " length:" << length;

            result.EmplaceError(PerErrc::kExtInternal);
            return result;
        }

        uint64_t crcVal { crcResult.Value() };
        if (blockId >= m_crcBlockVector.size())
        {
            m_crcBlockVector.push_back(crcVal);
        }
        else
        {
            m_crcBlockVector[blockId] = crcVal;
        }

        uint64_t byteCount { m_crcBlockVector.size() * sizeof(uint64_t) };
        if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < byteCount)
        {
            ARA_PER_LOG_ERROR() << "writeBytes range over. byteCount:" << byteCount;
            result.EmplaceError(ara::per::PerErrc::kExtArithmeticOverflow);
            return result;
        }
        uint32_t l_writeBytes { static_cast<uint32_t>(byteCount) };
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        uint8_t* l_crcData { reinterpret_cast<uint8_t*>(m_crcBlockVector.data()) };

        // There is 2 method to write/update the computed crc value
        // 1. only the block of CRC file which should contain the entry for block to be written
        // 2. write the entire CRC file
        // at the moment existing impl of method 2

        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] Guarded with loop conditions, not overflow code
        for (uint32_t i { 0U }; l_writeBytes > 0U; ++i)
        {
            uint32_t l_writeBlockBytes { (l_writeBytes % GlobalConstants::DRIVER_BLOCK_SIZE)
                                             ? (l_writeBytes % GlobalConstants::DRIVER_BLOCK_SIZE)
                                             : GlobalConstants::DRIVER_BLOCK_SIZE };
            // RULECHECKER_comment(1, 5, check_underlying_signedness_conversion, "Safe implicit conversion, iterator template.", true)
            auto driverResult { m_driver->write(
                DRIVER_FILE_INDEX_CRC,
                std::next(l_crcData, (static_cast<uint64_t>(i) * GlobalConstants::DRIVER_BLOCK_SIZE)),
                i,
                l_writeBlockBytes) };

            if (driverResult)
            {
                if (l_writeBlockBytes != driverResult.Value())
                {
                    // wrote lesser bytes than intended
                    ARA_PER_LOG_ERROR() << "CRC wrote lesser bytes than intended blockId:" << i
                                        << " length to write:" << l_writeBlockBytes
                                        << " length written:" << driverResult.Value();

                    result.EmplaceError(PerErrc::kExtInternal);
                    break;
                }
            }
            else
            {
                // write failed
                ARA_PER_LOG_ERROR() << "CRC write failed blockId:" << i << " length to write:" << l_writeBlockBytes
                                    << " write failed with error:" << driverResult.Error().Value();

                result.EmplaceError(PerErrc::kExtInternal);
                break;
            }

            l_writeBytes -= l_writeBlockBytes;
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "element crc is null blockId:" << blockId << " length:" << length;

        result.EmplaceError(PerErrc::kExtInternal);
    }

    return result;
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::writeBlockMOutOfN(uint8_t* block, const uint32_t blockId, const uint32_t length) const
{
    CHRONO_MEASUREMENT;
    Result<void> result { Result<void>::FromValue() };

    // including m_N since we start from 1 as 0 is golden copy for blockdriver
    for (uint32_t i { 1U }; i <= m_redunN; i++)
    {
        auto writeResult { m_driver->write(static_cast<int32_t>(i), block, blockId, length) };
        if (writeResult)
        {
            if (writeResult.Value() != length)
            {
                ARA_PER_LOG_ERROR() << "wrote lesser bytes than intended blockId:" << blockId
                                    << " length to write:" << length << " length written:" << writeResult.Value();

                result.EmplaceError(PerErrc::kExtInternal);
                break;
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "write failed blockId:" << blockId << " length:";
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
    }

    return result;
}

/// @detail Dynamic Allocations: 0
bool
Redundancy::open(const CheckValidity checkValidity)
{
    CHRONO_MEASUREMENT;
    if (!m_isOpen)
    {
        std::lock_guard<std::mutex> lock { m_openLock };
        if (!m_isOpen)
        {
            // if CRC is configured load the blockwise saved CRC data
            if (m_crcEnabled)
            {
                ARA_PER_LOG_DEBUG() << "checking integrity";
                if (!checkIntegrity(checkValidity))
                {
                    return false;
                }

                ARA_PER_LOG_DEBUG() << "CRC configured, reading the metadata crc file";
                if (!readBlockCrcTable())
                {
                    return false;
                }
            }
            m_isOpen = true;
        }
    }
    return true;
}

/// @detail Dynamic Allocations: Vector int32
bool
Redundancy::checkIntegrity(const CheckValidity checkValidity) const
{
    CHRONO_MEASUREMENT;
    bool integrityResult { true };
    utils::pmr::Vector<int32_t> expectedFilesIndex { m_alloc };

    // index of crc meta file if configured
    if (m_crcEnabled)
    {
        expectedFilesIndex.push_back(int32_t(DRIVER_FILE_INDEX_CRC));
    }
    // index of golden copy
    expectedFilesIndex.push_back(int32_t(DRIVER_FILE_INDEX_ORIG));

    if (static_cast<uint64_t>(std::numeric_limits<int32_t>::max()) < m_redunN)
    {
        ARA_PER_LOG_ERROR() << "m_redunN range over. m_redunN:" << m_redunN;
        return false;
    }
    // index of redundant meta file if configured
    for (int32_t redunFileIter { 1 }; redunFileIter <= static_cast<int32_t>(m_redunN); redunFileIter++)
    {
        expectedFilesIndex.push_back(redunFileIter);
    }
    for (auto expectedFileIndex : expectedFilesIndex)
    {
        ARA_PER_LOG_VERBOSE() << "expected file index:" << expectedFileIndex;
    }

    // get the file info and check if expected files are open by CIDriver
    auto filesInfoRes { m_driver->getFilesInfo() };

    // successfully obtained file info from cidriver
    if (filesInfoRes)
    {
        for (auto existingFileIter : filesInfoRes.Value())
        {
            // using erase-remove idiom
            // remove part of erase-remove idiom, the existing files are removed one by one matching the expected file
            auto removeIter { std::remove(expectedFilesIndex.begin(), expectedFilesIndex.end(), existingFileIter.index) };
            if (removeIter == expectedFilesIndex.end())
            {
                // a file is detected which is outside the configuration
                ARA_PER_LOG_ERROR() << "file index:" << existingFileIter.index << " outside the configuration";
                return false;
            }
            else
            {
                // erase part of erase-remove idiom, restructure the vector
                // coverity[autosar_cpp14_a23_0_1_violation] erase-remove idiom requires std::remove iterators, std::remove cannot take const iterators.
                static_cast<void>(expectedFilesIndex.erase(removeIter, expectedFilesIndex.cend()));
            }
        }

        unsigned int errorRedundantFilesCount { 0U };
        for (auto remainExpectedFilesIndex : expectedFilesIndex)
        {
            if (remainExpectedFilesIndex == int32_t(DRIVER_FILE_INDEX_CRC))
            {
                if (checkValidity == CheckValidity::SKIP)
                {
                    // add a dummy file to the driver's file map to avoid errors
                    ARA_PER_LOG_DEBUG() << "real CRC file is missing - adding a dummy file to driver";
                    m_driver->addDummyFile(DRIVER_FILE_INDEX_CRC);
                }
                else
                {
                    // meta data CRC file not found
                    ARA_PER_LOG_ERROR() << " CRC file not found";
                    return false;
                }
            }
            else
            {
                if (checkValidity == CheckValidity::SKIP)
                {
                    // add a dummy file to the driver's file map to avoid errors
                    ARA_PER_LOG_DEBUG() << "real file is missing - adding a dummy file to driver"
                                        << remainExpectedFilesIndex;
                    m_driver->addDummyFile(remainExpectedFilesIndex);
                }
                else
                {
                    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
                    ++errorRedundantFilesCount;
                }
            }
        }

        if (m_redunN > 0U)
        {
            // check if minimum valid database are present
            // there could be N redundant and 1 golden copy
            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            if (((m_redunN + 1U) - errorRedundantFilesCount) < m_redunM)
            {
                integrityResult = false;
            }
        }

        ARA_PER_LOG_DEBUG() << "integrityResult : " << integrityResult;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "getFilesInfo failed";
        integrityResult = false;
    }

    return integrityResult;
}

/// @detail Dynamic Allocations: 0
Result<bool>
Redundancy::getRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    bool result { m_recoveredFlag };
    return Result<bool>::FromValue(result);
}

/// @detail Dynamic Allocations: 0
Result<void>
Redundancy::clearRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<void> result { Result<void>::FromValue() };
    m_recoveredFlag = false;
    return result;
}

}  // namespace pipeline
