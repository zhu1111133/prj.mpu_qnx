/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "blockdriver.h"
#include "redundancy.h"

#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/per/per_error_domain.h>

#include <cstdlib>
#include <utility>

namespace pipeline
{

using ara::core::Result;
using ara::per::PerErrc;

using config::RedundancyHandling;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::GlobalConstants;
using utils::Log;

Redundancy::Redundancy()
{ }

Result<void>
Redundancy::parseConfig(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;
    m_storageName = storageConfig.name();

    // check the storage has the redundancy
    if (!storageConfig.redundancyHandlings().empty())
    {
        auto crcFactory = std::make_shared<CCrcFactory>();

        // check if MOutOfN is configured
        auto mnOpt = storageConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N);
        if (mnOpt.has_value())
        {
            auto mn = *mnOpt->asMOutOfN();
            m_redunEnabled = true;
            m_redunM = mn.mike();
            m_redunN = mn.november();
            Log.LogInfo() << "Redundancy::parseConfig: MOutOfN configured M:" << m_redunM << " N:" << m_redunN;
            auto crc = crcFactory->create(static_cast<uint32_t>(CRC_DEFAULT_LENGTH_BITS), CrcAlgo::CRC_ETHERNET);
            if (crc)
            {
                m_blockCrc = crc.Value();
            }
            else
            {
                Log.LogError() << "Redundancy::parseConfig: CRC32 object creation failed";
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }

        // check if CRC is configured
        auto crcOpt = storageConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC);
        if (crcOpt.has_value())
        {
            auto crc = *crcOpt->asCrc();
            m_crcEnabled = true;
            auto crcAlgo = crc.algorithmFamily();
            m_crcAlgoLenBits = crc.length();

            Log.LogInfo() << "Redundancy::parseConfig: CRC configured Algo:"
                          << static_cast<typename std::underlying_type<CrcAlgo>::type>(crcAlgo)
                          << " length:" << m_crcAlgoLenBits;

            auto crcRes = crcFactory->create(m_crcAlgoLenBits, crcAlgo);
            if (crcRes.HasValue())
            {
                m_elementCrc = crcRes.Value();
            }
            else
            {
                Log.LogError() << "Redundancy::parseConfig: CRC object creation failed";
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
    }
    return Result<void>::FromValue();
}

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

Result<uint32_t>
Redundancy::read(uint8_t* block, const uint32_t blockId, bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result = 0;

    if (!block)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(appInitiatedRecoveryInProgress))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // forwad call to the next pipe if there is one
    if (m_next)
    {
        Log.LogDebug() << "Redundancy::read: fwd to m_next blockId:" << blockId;
        result = m_next->read(block, blockId, appInitiatedRecoveryInProgress);
    }
    // read the block from blockdriver ourselves
    else if (m_driver)
    {
        Log.LogDebug() << "Redundancy::read: fwd to m_driver blockId:" << blockId;
        result = m_driver->read(DRIVER_FILE_INDEX_ORIG, block, blockId);
    }
    else
    {
        // no next pipe nor a blockdriver available - some error in pipe construction, report error
        Log.LogError() << "Redundancy::read: neither m_next nor m_driver is valid blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    // perform redundancy check and implicit recovery, even if a block failed for a master or golden copy
    // it is possible to be recovered from M out of N
    if (m_crcEnabled || m_redunEnabled)
    {
        Log.LogDebug() << "Redundancy::read: check redundancy and perform implicit recover";
        result = implicitRecovery(block, blockId, result);
    }

    return result;
}

Result<uint32_t>
Redundancy::write(uint8_t* block, const uint32_t blockId, uint32_t datasize, bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result = 0;

    if (!block)
    {
        Log.LogError() << "Redundancy::write: buffer block is null blockId:" << blockId << " datasize:" << datasize;
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(appInitiatedRecoveryInProgress))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // forwad call to the next pipe if there is one
    if (m_next)
    {
        Log.LogDebug() << "Redundancy::write: fwd to m_next blockId:" << blockId << " datasize:" << datasize;
        result = m_next->write(block, blockId, datasize, appInitiatedRecoveryInProgress);
    }
    else if (m_driver)
    {
        // write the block via blockdriver ourselves
        Log.LogDebug() << "Redundancy::write: fwd to m_driver blockId:" << blockId << " datasize:" << datasize;
        result = m_driver->write(DRIVER_FILE_INDEX_ORIG, block, blockId, datasize);
    }
    else
    {
        // no next pipe nor a blockdriver available - some error in pipe construction and report error
        Log.LogError() << "Redundancy::write: neither m_next nor m_driver is valid";

        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    if (result)
    {
        Result<void> redunFnResult;
        // write the element CRC if configured
        if (m_crcEnabled)
        {
            Log.LogDebug() << "Redundancy::write: CRC configured call writeBlockCrc";
            redunFnResult = writeBlockCrc(block, blockId, datasize);
            // error occurred propogate it
            if (!redunFnResult)
            {
                Log.LogError() << "Redundancy::write: writeBlockCrc failed with error:" << redunFnResult.Error().Value();

                result.EmplaceError(redunFnResult.Error());
            }
        }

        // write the MoN redundancy if configured
        if (m_redunEnabled)
        {
            Log.LogDebug() << "Redundancy::write: CRC configured call writeBlockMOutOfN";
            redunFnResult = writeBlockMOutOfN(block, blockId, datasize);
            // error occurred propogate it
            if (!redunFnResult)
            {
                Log.LogError() << "Redundancy::write: writeBlockMOutOfN failed with error:"
                               << redunFnResult.Error().Value();

                result.EmplaceError(redunFnResult.Error());
            }
        }
    }
    else
    {
        // obtaining the block returned an error
        Log.LogError() << "Redundancy::write: fwd to m_next or m_driver failed with error:" << result.Error().Value();
    }

    return result;
}

Result<uint32_t>
Redundancy::recover(uint8_t* block, const uint32_t blockId, bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result = 0;

    if (!block)
    {
        Log.LogError() << "Redundancy::recover: block is null blockId:" << blockId;
        return Result<uint32_t>::FromError(PerErrc::kExtParameter);
    }

    if (!open(appInitiatedRecoveryInProgress))
    {
        return Result<uint32_t>::FromError(ara::per::PerErrc::kIntegrityCorrupted);
    }

    // read the block with implicit recovery
    result = read(block, blockId, appInitiatedRecoveryInProgress);

    // if read failed, try with best effort recovery
    if (!result)
    {
        // call bestEffortRecovery over block
        result = bestEffortRecovery(block, blockId);
    }

    return result;
}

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
                ExtnOpenMode* openMode = static_cast<ExtnOpenMode*>(args);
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
                    Log.LogDebug() << "Redundancy: CRC configured, reading the metadata crc file";

                    result = readBlockCrcTable();
                }
                else
                {
                    Log.LogDebug() << "Redundancy: CRC not configured, nothing to do";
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

Result<void>
Redundancy::seek_p(const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    if (m_next)
    {
        Log.LogDebug() << "Redundancy::seek_p: fwd to m_next blockId:" << blockId;
        return m_next->seek_p(blockId);
    }
    else if (m_driver)
    {
        Log.LogDebug() << "Redundancy::seek_p: fwd to m_driver blockId:" << blockId;
        return m_driver->seek(blockId);
    }

    return Result<void>::FromError(PerErrc::kExtInternal);
}

Result<uint32_t>
Redundancy::tell_p()
{
    CHRONO_MEASUREMENT;
    if (m_next)
    {
        Log.LogDebug() << "Redundancy::tell_p: fwd to m_next";
        return m_next->tell_p();
    }
    else if (m_driver)
    {
        Log.LogDebug() << "Redundancy::tell_p: fwd to m_driver";
        return m_driver->tell();
    }

    return Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

Result<void>
Redundancy::readBlockCrcTable()
{
    CHRONO_MEASUREMENT;
    ara::core::Array<uint8_t, GlobalConstants::driverBlockSize> block;
    uint32_t crcBlockId = 0U;
    uint32_t readBytes = 0U;
    Result<void> result = Result<void>::FromValue();
    m_crcBlockVector.clear();
    do {
        auto driverResult = m_driver->read(DRIVER_FILE_INDEX_CRC, block.data(), crcBlockId);

        if (driverResult)
        {
            readBytes = driverResult.Value();
        }
        else
        {
            // The integrity of the storage could not be established. This can happen when the structure of a key value
            // database is corrupted, or a read-only file has no content crc file could have had a problem
            result.EmplaceError(ara::per::PerErrc::kIntegrityCorrupted);

            Log.LogError() << "Redundancy::readBlockCrcTable: unable to read from the metadata crc file block:"
                           << crcBlockId << " error:" << result.Error().Value();

            break;
        }

        // helper for filling the vector
        auto bArray = reinterpret_cast<uint64_t*>(block.data());
        uint32_t bNum = readBytes / static_cast<uint32_t>(sizeof(uint64_t));
        m_crcBlockVector.insert(m_crcBlockVector.end(), bArray, bArray + bNum);

        ++crcBlockId;
    }
    while (readBytes == GlobalConstants::driverBlockSize);

    return result;
}

Result<void>
Redundancy::checkBlockCrc(uint8_t* block, const uint32_t blockId, const Result<uint32_t> origResult) const
{
    CHRONO_MEASUREMENT;
    Result<void> result(ara::per::PerErrc::kValidationFailed);

    // check if Element CRC was configured
    if (origResult)
    {
        if (m_elementCrc != nullptr)
        {
            auto crc = m_elementCrc->calc(block, origResult.Value(), 0U, true);
            if (!crc)
            {
                Log.LogError() << "Redundancy::checkBlockCrc: crc calc failed for blockId:" << blockId
                               << " length:" << origResult.Value();
            }
            else if (m_crcBlockVector.size() <= blockId)
            {
                // blockId is out of bounds
                if (origResult.Value() == 0U)
                {
                    // no data is read for the block to actually perform CRC, non existent block
                    result.EmplaceValue();
                }
                else
                {
                    // crc entry not found - validation error returned
                    Log.LogError() << "Redundancy::checkBlockCrc: entry in meta data crc file not found blockId:"
                                   << blockId << " length:" << origResult.Value();
                }
            }
            else
            {
                auto crcTableResult = m_crcBlockVector.at(blockId);

                if (crcTableResult == crc.Value())
                {
                    result.EmplaceValue();
                }
                else
                {
                    // validation error returned
                    Log.LogError() << "Redundancy::checkBlockCrc: crc mismatch, crc from meta data file:"
                                   << crcTableResult << " calculated crc:" << crc.Value();
                }
            }
        }
        else
        {
            // element crc is null
            Log.LogError() << "Redundancy::checkBlockCrc: element crc is null blockId:" << blockId
                           << " length:" << origResult.Value();
            result.EmplaceError(PerErrc::kExtInternal);
        }
    }
    else
    {
        // error in reading master copy, cannot be verified
        Log.LogError() << "Redundancy::checkBlockCrc: master copy read failed blockId:" << blockId
                       << " error:" << origResult.Error().Value();

        // Propogate the kValidationFailed
        // TODO: check what to do propogate master copy error?
    }

    return result;
}

Result<uint32_t>
Redundancy::checkBlockMOutOfN(uint8_t* block, const uint32_t blockId, const Result<uint32_t> origResult) const
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result(ara::per::PerErrc::kValidationFailed);

    if (m_blockCrc != nullptr)
    {
        // mapping the crc and occurrence counter
        ara::core::Map<uint64_t, uint32_t> blockMap;
        uint64_t crcOrigvalue = 0U;
        bool crcOrigflag = false;

        if (origResult)
        {
            auto crcOrig = m_blockCrc->calc(block, origResult.Value(), 0U, true);
            if (crcOrig)
            {
                // add the original file CRC block to the map
                blockMap[crcOrig.Value()] = 1U;
                crcOrigvalue = crcOrig.Value();
                crcOrigflag = true;
            }
        }

        // starting at 1 because index 0 was master and already read from the driver
        for (uint32_t i = 1U; i <= m_redunN; i++)
        {
            // use of static cast because we are just using non-negative numbers here
            auto len = m_driver->read(static_cast<int32_t>(i), block, blockId);

            if (len)
            {
                auto crc = m_blockCrc->calc(block, len.Value(), 0U, true);
                if (crc)
                {
                    // element not found - add it
                    auto it = blockMap.find(crc.Value());
                    if (it == blockMap.end())
                    {
                        blockMap[crc.Value()] = 1U;
                    }
                    else
                    {
                        blockMap[crc.Value()] += 1U;
                    }

                    // correct numbers of blocks reaches the goal, found the one block
                    if (blockMap[crc.Value()] >= m_redunM)
                    {
                        Log.LogDebug() << "Redundancy::checkBlockMOutOfN: minimum valid count found blockId:" << blockId
                                       << " length:" << len.Value() << " crc:" << crc.Value();

                        // at this point the buffer is already filled with recovered data
                        result.EmplaceValue(len.Value());
                        if ((!crcOrigflag) || (crc.Value() != crcOrigvalue))
                        {
                            m_recoveredFlag = true;
                        }
                        break;
                    }
                }
                else
                {
                    Log.LogError() << "Redundancy::checkBlockMOutOfN: crc calc failed for copy:" << i
                                   << " blockId:" << blockId << " length:" << len.Value();
                }
            }
            else
            {
                Log.LogError() << "Redundancy::checkBlockMOutOfN: read failed for copy:" << i << " blockId:" << blockId;
            }
        }
    }
    else
    {
        // block crc is null
        Log.LogError() << "Redundancy::checkBlockCrc: block crc is null blockId:" << blockId;
        result.EmplaceError(PerErrc::kExtInternal);
    }

    return result;
}

Result<uint32_t>
Redundancy::implicitRecovery(uint8_t* block, const uint32_t blockId, const Result<uint32_t> origResult)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result(origResult);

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

    // validate the element CRC if configured and read original file was successful
    if (m_crcEnabled)
    {
        auto crcResult = checkBlockCrc(block, blockId, origResult);
        if (!crcResult)
        {
            Log.LogError() << "Redundancy::implicitRecovery: CRC failed blockId:" << blockId;
            result.EmplaceError(crcResult.Error());
        }
    }

    // recover if redundancy is configured, if CRC is also configured and passed then skip the recovery
    if (m_redunEnabled && (!(m_crcEnabled && result)))
    {
        result = checkBlockMOutOfN(block, blockId, origResult);
        if (!result)
        {
            Log.LogError() << "Redundancy::implicitRecovery: M out of N failed blockId:" << blockId;
        }
        else if (result && m_crcEnabled)
        {
            m_recoveredFlag = true;
        }
    }
    return result;
}

Result<uint32_t>
Redundancy::bestEffortRecovery(uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;
    Result<uint32_t> result(ara::per::PerErrc::kValidationFailed);

    if (!(m_crcEnabled && m_redunEnabled))
    {
        // crc and moon both needed for recovery
        Log.LogError() << "Redundancy::bestEffortRecovery: either crc or moon is not configured";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    if (m_elementCrc != nullptr)
    {
        // starting at 1 because index 0 was master and already read from the driver
        for (uint32_t i = 0U; i <= m_redunN; i++)
        {
            auto len = m_driver->read(static_cast<int32_t>(i), block, blockId);

            if (len)
            {
                auto crc = m_elementCrc->calc(block, len.Value(), 0U, true);
                if (!crc)
                {
                    Log.LogError() << "Redundancy::bestEffortRecovery: crc calc failed for redundant file: " << i
                                   << " length:" << len.Value();
                }
                else if (m_crcBlockVector.size() <= blockId)
                {
                    // blockId is out of bounds
                    if (len.Value() == 0U)
                    {
                        // no data is read for the block to actually perform CRC, non existent block
                        result.EmplaceValue(len.Value());
                    }
                    else
                    {
                        // crc entry not found - validation error returned
                        Log.LogError() << "Redundancy::bestEffortRecovery: entry in meta data crc file not found "
                                          "blockId:"
                                       << blockId << ", redundant file: " << i << " length:" << len.Value();
                    }
                }
                else
                {
                    if (m_crcBlockVector.at(blockId) == crc.Value())
                    {
                        result.EmplaceValue(len.Value());
                        break;
                    }
                    else
                    {
                        Log.LogError() << "Redundancy::bestEffortRecovery: redundant file : " << i
                                       << " is not a golden copy";
                    }
                }
            }
            else
            {
                Log.LogError() << "Redundancy::bestEffortRecovery: read failed for file:" << i << " blockId:" << blockId;
            }
        }
    }
    else
    {
        // element crc is null
        Log.LogError() << "Redundancy::bestEffortRecovery: element crc is null blockId:" << blockId;
        result.EmplaceError(PerErrc::kExtInternal);
    }

    return result;
}

Result<void>
Redundancy::writeBlockCrc(uint8_t* block, const uint32_t blockId, const uint32_t length)
{
    CHRONO_MEASUREMENT;
    Result<void> result = Result<void>::FromValue();

    if (m_elementCrc != nullptr)
    {
        // perform the crc calculation if the crc pointer is not null
        auto crcResult = m_elementCrc->calc(block, length, 0U, true);
        if (!crcResult)
        {
            Log.LogError() << "Redundancy::writeBlockCrc: CRC calc failed blockId:" << blockId << " length:" << length;

            result.EmplaceError(PerErrc::kExtInternal);
            return result;
        }

        uint64_t crcVal = crcResult.Value();
        if (blockId >= m_crcBlockVector.size())
        {
            m_crcBlockVector.push_back(crcVal);
        }
        else
        {
            m_crcBlockVector[blockId] = crcVal;
        }

        uint32_t l_writeBytes = static_cast<uint32_t>(m_crcBlockVector.size()) * static_cast<uint32_t>(sizeof(uint64_t));
        uint8_t* l_crcData = reinterpret_cast<uint8_t*>(const_cast<uint64_t*>(m_crcBlockVector.data()));

        // There is 2 method to write/update the computed crc value
        // 1. only the block of CRC file which should contain the entry for block to be written
        // 2. write the entire CRC file
        // at the moment existing impl of method 2

        for (uint32_t i = 0U; l_writeBytes > 0U; ++i)
        {
            uint32_t l_writeBlockBytes = l_writeBytes % GlobalConstants::driverBlockSize
                                             ?: GlobalConstants::driverBlockSize;
            auto driverResult = m_driver->write(
                DRIVER_FILE_INDEX_CRC, l_crcData + (i * GlobalConstants::driverBlockSize), i, l_writeBlockBytes);

            if (driverResult)
            {
                if (l_writeBlockBytes != driverResult.Value())
                {
                    // wrote lesser bytes than intended
                    Log.LogError() << "Redundancy::writeBlockCrc: CRC wrote lesser bytes than intended blockId:" << i
                                   << " length to write:" << l_writeBlockBytes
                                   << " length written:" << driverResult.Value();

                    result.EmplaceError(PerErrc::kExtInternal);
                    break;
                }
            }
            else
            {
                // write failed
                Log.LogError() << "Redundancy::writeBlockCrc: CRC write failed blockId:" << i
                               << " length to write:" << l_writeBlockBytes
                               << " write failed with error:" << driverResult.Error().Value();

                result.EmplaceError(PerErrc::kExtInternal);
                break;
            }

            l_writeBytes -= l_writeBlockBytes;
        }
    }
    else
    {
        Log.LogError() << "Redundancy::writeBlockCrc: element crc is null blockId:" << blockId << " length:" << length;

        result.EmplaceError(PerErrc::kExtInternal);
    }

    return result;
}

Result<void>
Redundancy::writeBlockMOutOfN(uint8_t* block, const uint32_t blockId, const uint32_t length) const
{
    CHRONO_MEASUREMENT;
    Result<void> result = Result<void>::FromValue();

    // including m_N since we start from 1 as 0 is golden copy for blockdriver
    for (uint32_t i = 1U; i <= m_redunN; i++)
    {
        auto writeResult = m_driver->write(static_cast<int32_t>(i), block, blockId, length);
        if (writeResult)
        {
            if (writeResult.Value() != length)
            {
                Log.LogError() << "Redundancy::writeBlockMOutOfN: wrote lesser bytes than intended blockId:" << blockId
                               << " length to write:" << length << " length written:" << writeResult.Value();

                result.EmplaceError(PerErrc::kExtInternal);
                break;
            }
        }
        else
        {
            Log.LogError() << "Redundancy::writeBlockMOutOfN: write failed blockId:" << blockId << " length:";
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
    }

    return result;
}

bool
Redundancy::open(bool appInitiatedRecoveryInProgress)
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
                Log.LogDebug() << "Redundancy::open: checking integrity";
                if (!checkIntegrity(appInitiatedRecoveryInProgress))
                {
                    return false;
                }

                Log.LogDebug() << "Redundancy::open: CRC configured, reading the metadata crc file";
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

bool
Redundancy::checkIntegrity(bool appInitiatedRecoveryInProgress) const
{
    CHRONO_MEASUREMENT;
    bool integrityResult(true);
    ara::core::Vector<int32_t> expectedFilesIndex;

    // index of crc meta file if configured
    if (m_crcEnabled)
    {
        expectedFilesIndex.push_back(int32_t(DRIVER_FILE_INDEX_CRC));
    }
    // index of golden copy
    expectedFilesIndex.push_back(int32_t(DRIVER_FILE_INDEX_ORIG));
    // index of redundant meta file if configured
    for (int32_t redunFileIter = 1; redunFileIter <= static_cast<int32_t>(m_redunN); redunFileIter++)
    {
        expectedFilesIndex.push_back(redunFileIter);
    }
    for (auto expectedFileIndex : expectedFilesIndex)
    {
        Log.LogVerbose() << "Redundancy::checkIntegrity expected file index:" << expectedFileIndex;
    }

    // get the file info and check if expected files are open by CIDriver
    auto filesInfoRes = m_driver->getFilesInfo();

    // successfully obtained file info from cidriver
    if (filesInfoRes)
    {
        for (auto existingFileIter : filesInfoRes.Value())
        {
            // using erase-remove idiom
            // remove part of erase-remove idiom, the existing files are removed one by one matching the expected file
            auto removeIter = std::remove(expectedFilesIndex.begin(), expectedFilesIndex.end(), existingFileIter.index);
            if (removeIter == expectedFilesIndex.end())
            {
                // a file is detected which is outside the configuration
                Log.LogError() << "Redundancy::checkIntegrity file index:" << existingFileIter.index
                               << " outside the configuration";
                return false;
            }
            else
            {
                // erase part of erase-remove idiom, restructure the vector
                static_cast<void>(expectedFilesIndex.erase(removeIter, expectedFilesIndex.end()));
            }
        }

        unsigned int errorRedundantFilesCount = 0U;
        for (auto remainExpectedFilesIndex : expectedFilesIndex)
        {
            if (remainExpectedFilesIndex == int32_t(DRIVER_FILE_INDEX_CRC))
            {
                if (appInitiatedRecoveryInProgress)
                {
                    Log.LogVerbose() << "Redundancy::checkIntegrity adding missing file to driver:"
                                     << remainExpectedFilesIndex;

                    // append file in blockdriver
                    if (!m_driver->addDummyFile(DRIVER_FILE_INDEX_CRC))
                    {
                        Log.LogError() << "Redundancy::checkIntegrity failed to add dummy file to driver";
                        return false;
                    }
                }
                else
                {
                    // meta data CRC file not found
                    Log.LogError() << "Redundancy::checkIntegrity CRC file not found";
                    return false;
                }
            }
            else
            {
                Log.LogVerbose() << "Redundancy::checkIntegrity adding missing file to driver:"
                                 << remainExpectedFilesIndex;

                if (appInitiatedRecoveryInProgress)
                {
                    // append file in blockdriver
                    if (!m_driver->addDummyFile(remainExpectedFilesIndex))
                    {
                        Log.LogError() << "Redundancy::checkIntegrity failed to add dummy file to driver";
                        return false;
                    }
                }
                else
                {
                    ++errorRedundantFilesCount;
                }
            }
        }

        if (m_redunN > 0U)
        {
            // check if minimum valid database are present
            // there could be N redundant and 1 golden copy
            if (((m_redunN + 1U) - errorRedundantFilesCount) < m_redunM)
            {
                integrityResult = false;
            }
        }

        Log.LogDebug() << "Redundancy::checkIntegrity integrityResult : " << integrityResult;
    }
    else
    {
        Log.LogError() << "Redundancy::checkIntegrity getFilesInfo failed";
        integrityResult = false;
    }

    return integrityResult;
}

Result<bool>
Redundancy::getRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    bool result = m_recoveredFlag;
    return Result<bool>::FromValue(result);
}

Result<void>
Redundancy::clearRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<void> result = Result<void>::FromValue();
    m_recoveredFlag = false;
    return result;
}

uint64_t
Redundancy::getExtendedSize(const uint64_t masterFileSize) const
{
    CHRONO_MEASUREMENT;
    uint64_t size = 0U;
    Log.LogDebug() << "Redundancy::getExtendedSize: masterFileSize:" << masterFileSize;

    uint64_t fileSize = masterFileSize;
    if (m_next)
    {
        size = m_next->getExtendedSize(fileSize);
        Log.LogDebug() << "Redundancy::getExtendedSize: fwd to m_next extended size:" << size;
    }
    // getExtendedSize from blockdriver ourselves
    else if (m_driver)
    {
        size = m_driver->getExtendedSize(fileSize);
        Log.LogDebug() << "Redundancy::getExtendedSize: fwd to m_driver extended size:" << size;
    }
    else
    {
        // no next pipe nor a blockdriver available - some error in pipe construction, report error
        Log.LogError() << "Redundancy::getExtendedSize: neither m_next nor m_driver is valid masterFileSize:"
                       << masterFileSize;
        return 0U;
    }
    return size + calcExtendedSize(masterFileSize);
}

uint64_t
Redundancy::calcBlockNum(const uint64_t masterFileSize)
{
    return (masterFileSize + (GlobalConstants::driverBlockSize - 1U)) / GlobalConstants::driverBlockSize;
}

uint64_t
Redundancy::calcExtendedSize(const uint64_t masterFileSize) const
{
    CHRONO_MEASUREMENT;
    Log.LogDebug() << "Redundancy::" << __func__ << "masterFileSize:" << masterFileSize;
    // calculate size of N files
    uint64_t mOutOfNFileSize = masterFileSize * static_cast<uint64_t>(m_redunN);
    Log.LogDebug() << "Redundancy::" << __func__ << "mOutOfNFileSize(N=" << m_redunN << "):" << mOutOfNFileSize;
    // calculate size of crc file
    uint64_t crcFileSize = 0U;
    if (m_crcEnabled)
    {
        // Calculate number of CRC blocks from master file size for the CRC file
        uint64_t blockNum = calcBlockNum(masterFileSize);
        uint64_t crcSize = sizeof(uint64_t);
        crcFileSize = crcSize * blockNum;
        Log.LogDebug() << "Redundancy::" << __func__ << "crcFileSize(blockNum[" << blockNum << "] * crcSize[" << crcSize
                       << "]) =" << crcFileSize;
    }
    // calculate total size (w/o Master file)
    uint64_t result = mOutOfNFileSize + crcFileSize;
    Log.LogDebug() << "Redundancy::" << __func__ << "total extended size:" << result;
    return result;
}

}  // namespace pipeline
