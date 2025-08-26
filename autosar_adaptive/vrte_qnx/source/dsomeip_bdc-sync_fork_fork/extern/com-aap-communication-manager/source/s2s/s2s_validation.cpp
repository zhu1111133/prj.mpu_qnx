//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "s2s/s2s_validation.hpp"

#include "s2s/s2s_utils.hpp"
#include "utils/Logger.hpp"

#include <algorithm>
#include <set>

namespace com
{
namespace s2s
{
/**
 * @brief Function that will validate the signal configurations
 * @param eventConfig S2SEventConfig structure that will be validated
 * @return TRUE if all signal configurations are valid
 */
static bool validateEventConfig(const S2SEventConfig& eventConfig);

/**
 * @brief Function to verify only one signal configuration
 * @param[in] eventConfig S2SEventConfig structure that will be validated
 * @param[in] idx Index of config to validate
 * @return
 *  - TRUE : if signal configuration is valid
 *  - FALSE : if signal configuration is invalid
 */
static bool validateOneEventConfig(const S2SEventConfig& eventConfig, const uint32_t idx);

/**
 * @brief Get maxAllowed(If the byte order of the signal is mostSignificantByteFirst)
 * @param[in] nextConfig The following config for the validation target
 * @param[in] lastPosOfCurrentConfig Last pdu position in current config
 * @param[out] ret Whether maxAllowed has been obtained
 * @return maxAllowed
 */
static PduPosition getMaxAllowedByteFirst(const ISignalConfig& nextConfig,
                                          const PduPosition lastPosOfCurrentConfig,
                                          bool& ret);

/**
 * @brief Check if nextConfig is enabled
 * @param[in] nextConfig The following config for the validation target
 * @param[in] startPosOfCurrentConfig Start pdu position in current config
 * @return
 *  - TRUE : If nextConfig is valid
 *  - FALSE : If nextConfig is invalid
 */
static bool checkNextConfig(const ISignalConfig& nextConfig, const PduPosition startPosOfCurrentConfig);

/**
 * @brief Get maxAllowed(If the byte order of the signal is mostSignificantByteLast or opaque)
 * @param[in] eventConfig S2SEventConfig structure that will be validated
 * @param[in] idx Index of config to validate
 * @param[in] startPosOfCurrentConfig Start pdu position in current config
 * @return maxAllowed
 */
static PduPosition getMaxAllowedByteLast(const S2SEventConfig& eventConfig,
                                         const uint32_t idx,
                                         const PduPosition startPosOfCurrentConfig);

/**
 * @brief Search for the right most signal in the next byte or bytes.
 * If no signals are found on the next bytes, then return the right most
 * signal on the current byte
 * @param nextIndex Index where to start the search from
 * @param eventConfig All event configurations
 * @param currentPos Current possition of the current event
 * @return Right most signal configuration
 */
static const ISignalConfig* getRightMostSignal(uint32_t nextIndex,
                                               const S2SEventConfig& eventConfig,
                                               PduPosition currentPos);

S2SEventConfig getAndValidateEventConfig(
    const flatbuffers::Vector<flatbuffers::Offset<COMCLIENTFlatBuffer::SignalTriggeringToEventMap>>&
        triggerToEventMappings,
    const std::string& eventName)
{
    S2SEventConfig eventConfig;
    auto& log = utils::Logger::GetInstance();

    // Initially start with invalid configuration
    eventConfig.isConfigurationValid = false;

    const COMCLIENTFlatBuffer::ISignalIPdu* pdu = nullptr;
    std::set<std::string> signalsSoFar;

    for (const auto& mapping : triggerToEventMappings)
    {
        auto iSignalTriggering = mapping->iSignalTrigerring();
        if ((!mapping->eventName()) || (mapping->eventName()->str().compare(eventName) != 0)
            || (iSignalTriggering == nullptr))
        {
            // Continue to next mapping
            continue;
        }

        const auto* signal = iSignalTriggering->iSignal();
        if (!signal)
        {
            // continue to next mapping
            continue;
        }

        const auto& signalName         = signal->name()->c_str();
        const auto* signalToPduMapping = signal->iSignalIPduMapping();
        if (signalToPduMapping == nullptr)
        {
            // continue to next mapping
            continue;
        }

        const auto* iSignalIPdu = signalToPduMapping->iSignalIPdu();
        if (iSignalIPdu == nullptr)
        {
            // continue to next mapping
            continue;
        }

        if (pdu != nullptr && pdu != iSignalIPdu)
        {
            log.LogWarn() << "Mix of pdu mappings which is currently not supported! EventName: " << eventName;
            return eventConfig;
        }

        if (pdu == nullptr)
        {
            pdu                          = iSignalIPdu;
            eventConfig.pduLength        = pdu->length();
            eventConfig.unusedBitPattern = pdu->unusedBitPattern();
            if (eventConfig.pduLength == 0U)
            {
                log.LogWarn() << "PDU length is 0 for EventName: " << eventName;
                return eventConfig;
            }
        }

        if (signalsSoFar.find(signalName) != signalsSoFar.end())
        {
            log.LogWarn() << "Duplicate signal found for EventName: " << eventName << " Signal: " << signalName;
            return eventConfig;
        }
        signalsSoFar.insert(signalName);

        if (signal->length() == 0U)
        {
            log.LogWarn() << "Event signal (" << signalName << ") has length 0 for EventName: " << eventName;
            return eventConfig;
        }

        eventConfig.iSignalConfigs.push_back(ISignalConfig{signalName,
                                                           signalToPduMapping->startPosition(),
                                                           signal->length(),
                                                           signalToPduMapping->packingByteOrder(),
                                                           signal->type()});
    }

    // If eventName was not found we return an invalid configuration
    if (pdu == nullptr)
    {
        log.LogWarn() << "Event information was not found in the s2s event mapping. EventName: " << eventName;
        return eventConfig;
    }

    // Sort the list of signal config based on the starting position - to be easier to validate
    std::sort(eventConfig.iSignalConfigs.begin(),
              eventConfig.iSignalConfigs.end(),
              [&](const ISignalConfig& val1, const ISignalConfig& val2) {
                  PduPosition val1Pos = getPosition(val1.startPosition);
                  PduPosition val2Pos = getPosition(val2.startPosition);
                  if (val1Pos.PduByte < val2Pos.PduByte)
                  {
                      return true;
                  }
                  else if (val1Pos.PduByte == val2Pos.PduByte)
                  {
                      return val1Pos.PduBit > val2Pos.PduBit;
                  }
                  // Return false because val1Pos.PduByte > val2Post.PduByte
                  return false;
              });

    log.LogDebug() << "Printing ISignalsConfigs for EventName: " << eventName;
    for (uint32_t i = 0U; i < eventConfig.iSignalConfigs.size(); i++)
    {
        auto& cfg = eventConfig.iSignalConfigs[i];
        log.LogDebug() << "EventName: " << eventName << " " << cfg;
    }

    // Validate the event configuration
    eventConfig.isConfigurationValid = validateEventConfig(eventConfig);
    return eventConfig;
}

bool validateEventConfig(const S2SEventConfig& eventConfig)
{
    const size_t iSignalConfigSize = eventConfig.iSignalConfigs.size();

    for (uint32_t i = 0U; i < iSignalConfigSize; i++)
    {
        bool ret = validateOneEventConfig(eventConfig, i);

        if (!ret)
        {
            return false;
        }
    }

    // All configuration checks have passed.
    return true;
}

static bool validateOneEventConfig(const S2SEventConfig& eventConfig, const uint32_t idx)
{
    const size_t iSignalConfigSize = eventConfig.iSignalConfigs.size();
    uint32_t threshold{0U};
    if (iSignalConfigSize == threshold)
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [iSignalConfigSize:" << iSignalConfigSize << "]";
        return false;
    }

    auto& currentConfig = eventConfig.iSignalConfigs[static_cast<std::size_t>(idx)];
    auto& log           = utils::Logger::GetInstance();

    PduPosition startPosOfCurrentConfig = getPosition(currentConfig.startPosition);
    PduPosition lastPosOfCurrentConfig  = getNewPosition(currentConfig.startPosition,
                                                        currentConfig.length,
                                                        currentConfig.packingByteOrder);

    log.LogDebug() << "Current config Info " << currentConfig << " Start: " << startPosOfCurrentConfig
                   << " End: " << lastPosOfCurrentConfig;

    // coverity[autosar_cpp14_a0_1_1_violation] Changes to this code make it more complex and less readable.
    PduPosition maxAllowed{0U, 0U};

    if ((currentConfig.iSignalType == COMCLIENTFlatBuffer::ISignalTypeEnum::Array)
        && (currentConfig.packingByteOrder != COMCLIENTFlatBuffer::ByteOrderEnum::Opaque))
    {
        // A ComSignal of type uint8[n] shall be configured to
        // have opqaue endianess ( [SWS_Com_00553] )
        log.LogWarn() << "Current signal is of type array and the packingByteOrder is not opaque"
                         " SigName::"
                      << currentConfig.iSignalName;
        return false;
    }

    if (currentConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst)
    {
        if (idx < (iSignalConfigSize - 1U))
        {
            const ISignalConfig& nextConfig = eventConfig.iSignalConfigs[static_cast<std::size_t>(idx) + 1U];
            bool ret                        = true;

            maxAllowed = getMaxAllowedByteFirst(nextConfig, lastPosOfCurrentConfig, ret);
            if (!ret)
            {
                return false;
            }
        }
        else
        {
            // If there are no more signals then the current signal can go until
            // the end of the PDU
            maxAllowed = PduPosition{eventConfig.pduLength, 7U};
        }

        if ((lastPosOfCurrentConfig.PduByte > maxAllowed.PduByte)
            || ((lastPosOfCurrentConfig.PduByte == maxAllowed.PduByte)
                && (lastPosOfCurrentConfig.PduBit <= maxAllowed.PduBit)))
        {
            // Current signal is not allowed to pass the maxAllowed byte, or
            // it should not be smaller or equal to maxAllowed bit
            // if the byte is the same
            log.LogWarn() << "Current MSB passing max allowed limits. SigName: " << currentConfig.iSignalName
                          << " Signal: " << lastPosOfCurrentConfig << " MaxAllowed: " << maxAllowed;
            return false;
        }
    }
    else
    {
        // ByteOrderEnum::mostSignificantByteLast or ByteOrderEnum::opaque

        if ((currentConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::Opaque)
            && ((startPosOfCurrentConfig.PduBit != 0U) || (lastPosOfCurrentConfig.PduBit != 7U)))
        {
            // If the order of the current signal is opaque, the length should be
            // multiple of 1 byte and should always start on bit 0
            log.LogDebug() << "Current config is opaque and it doesn't start on bit 0 or it's not a "
                              "multyple of 1 byte. SigName: "
                           << currentConfig.iSignalName
                           << " PDU Start bit: " << static_cast<uint32_t>(startPosOfCurrentConfig.PduBit)
                           << " PDU End bit: " << static_cast<uint32_t>(lastPosOfCurrentConfig.PduBit);
            return false;
        }

        if (idx < (iSignalConfigSize - 1U))
        {
            const ISignalConfig& nextConfig = eventConfig.iSignalConfigs[static_cast<std::size_t>(idx) + 1U];
            bool ret                        = checkNextConfig(nextConfig, startPosOfCurrentConfig);
            if (!ret)
            {
                return false;
            }

            if (lastPosOfCurrentConfig.PduByte != startPosOfCurrentConfig.PduByte)
            {
                maxAllowed = getMaxAllowedByteLast(eventConfig, idx, startPosOfCurrentConfig);
            }
            else
            {
                // No check is necessary if the signal doesn't overextend to next bytes
                return true;
            }
        }
        else
        {
            // If there are no more signals then the current signal can go until
            // the end of the PDU
            maxAllowed = PduPosition{eventConfig.pduLength, 0U};
        }

        if ((lastPosOfCurrentConfig.PduByte > maxAllowed.PduByte)
            || ((lastPosOfCurrentConfig.PduByte == maxAllowed.PduByte)
                && (lastPosOfCurrentConfig.PduBit >= maxAllowed.PduBit)))
        {
            // Current signal is not allowed to pass the maxAllowed byte, or
            // it should not be larger or equal to maxAllowed bit
            // if the byte is the same
            log.LogWarn() << "Current LSB passing max allowed limits. SigName: " << currentConfig.iSignalName
                          << " Signal: " << lastPosOfCurrentConfig << " MaxAllowed: " << maxAllowed;
            return false;
        }
    }

    return true;
}

static PduPosition getMaxAllowedByteFirst(const ISignalConfig& nextConfig,
                                          const PduPosition lastPosOfCurrentConfig,
                                          bool& ret)
{
    auto& log = utils::Logger::GetInstance();
    PduPosition maxAllowed{0U, 0U};

    log.LogDebug() << "Next config Info " << nextConfig;

    if (nextConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst)
    {
        // If the next signal is MSB, then the current signal can go up to the start
        // position of the next one
        maxAllowed = getPosition(nextConfig.startPosition);
    }
    else
    {
        // ByteOrderEnum::mostSignificantByteLast or ByteOrderEnum::opaque
        PduPosition nextStartPos = getPosition(nextConfig.startPosition);
        PduPosition nextEndPos   = getNewPosition(nextConfig.startPosition,
                                                nextConfig.length,
                                                nextConfig.packingByteOrder);

        if (nextStartPos.PduByte == nextEndPos.PduByte)
        {
            // If the next signal is LSB and dosent extend on multiple bytes, then the
            // current signal can go up to the end position of the next one
            maxAllowed = nextEndPos;
        }
        else
        {
            if (lastPosOfCurrentConfig.PduByte == nextStartPos.PduByte)
            {
                // If the next signal is LSB, and extends to multiple bytes, and if the
                // start position byte of the current signal is equal to the start position
                // byte of the next signal, then the next signal will overlap
                // with the current one and the configuration is invalid
                log.LogWarn() << "Next LBS overlaps current MSB." << nextConfig << " Start: " << nextStartPos
                              << " End: " << nextEndPos;
                ret = false;
            }
            else
            {
                // If the next signal is LSB, and extends to multiple bytes, and if the
                // start position byte of the current signal is not equal to the start position
                // byte of the next signal, then the current signal can go up to start byte of
                // the next signal
                maxAllowed = PduPosition{nextStartPos.PduByte, 7U};
            }
        }
    }

    return maxAllowed;
}

static bool checkNextConfig(const ISignalConfig& nextConfig, const PduPosition startPosOfCurrentConfig)
{
    // Check the next signal configuration
    auto& log = utils::Logger::GetInstance();
    log.LogDebug() << "Next config Info " << nextConfig;

    if ((nextConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast)
        || (nextConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::Opaque))
    {
        PduPosition nextStartPos = getPosition(nextConfig.startPosition);
        if (nextStartPos.PduByte == startPosOfCurrentConfig.PduByte)
        {
            PduPosition nextEndPos = getNewPosition(nextConfig.startPosition,
                                                    nextConfig.length,
                                                    nextConfig.packingByteOrder);
            if ((nextEndPos.PduByte != nextStartPos.PduByte) || (nextEndPos.PduBit >= startPosOfCurrentConfig.PduBit))
            {
                // If the next signal is LSB, and if it has the same start byte
                // as the current signal, then the next signal should not overextend
                // on multiple bytes, or if it does not overextend, it should not have an end
                // bit larger or equal to the start bit of the current signal
                log.LogWarn() << "Next LSB overlaps with current LSB. Next Config Start: " << nextStartPos
                              << " Next Config End: " << nextEndPos << " Current Config start "
                              << startPosOfCurrentConfig;
                return false;
            }
        }
    }

    return true;
}

static PduPosition getMaxAllowedByteLast(const S2SEventConfig& eventConfig,
                                         const uint32_t idx,
                                         const PduPosition startPosOfCurrentConfig)
{
    // Because the current signal overextends on multiple bytes, we
    // need to check the next bytes for signals

    // Search for the right most signal in the next byte or bytes.
    // If no signals are found on the next bytes, then return the right most
    // signal on the current byte
    // If there is a MSB signal and if the start byte of that signal is
    // equal with the start start byte of the current signal, and if extends
    // on multiple bytes, and if it's the right most signal on that byte,
    // then we return the MSB signal and no need to search on the other bytes
    PduPosition maxAllowed{0U, 0U};
    auto& log = utils::Logger::GetInstance();
    if (idx == UINT32_MAX)
    {
        log.LogError() << "Variable will be overflow. [idx:" << idx << "]";
        return maxAllowed;
    }
    auto nextConfigPtr = getRightMostSignal(idx + 1U, eventConfig, startPosOfCurrentConfig);
    if (nextConfigPtr == nullptr)
    {
        log.LogError() << "nextConfigPtr is invalid.";
        return maxAllowed;
    }

    log.LogDebug() << " Right Most signal Info: " << *nextConfigPtr;

    PduPosition nextStartPos = getPosition(nextConfigPtr->startPosition);

    if (nextConfigPtr->packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst)
    {
        PduPosition nextEndPos = getNewPosition(nextConfigPtr->startPosition,
                                                nextConfigPtr->length,
                                                nextConfigPtr->packingByteOrder);
        if (nextStartPos.PduByte == startPosOfCurrentConfig.PduByte)
        {
            if (nextStartPos.PduByte == nextEndPos.PduByte)
            {
                // If the next right most signal is MSB, and if it starts on the same byte
                // as the current signal, and if the end position of the next signal
                // is on the same byte, then the current signal can go up to the end of PDU
                maxAllowed = PduPosition{eventConfig.pduLength, 0U};
            }
            else
            {
                uint32_t nextConfigByteSize = nextEndPos.PduByte - nextStartPos.PduByte;
                if (nextConfigByteSize == 1U)
                {
                    // If the next right most signal is MSB, and if it starts on the same byte
                    // as the current signal, and if the next signal extends over 1 byte,
                    // then the current signal can go up to the end of next right most signal
                    maxAllowed = nextEndPos;
                }
                else
                {
                    // If the next right most signal is MSB, and if it starts on the same byte
                    // as the current signal, and if the next signal extends over more than 1 bytes,
                    // then the current signal can go up to the end of its starting position byte
                    maxAllowed = PduPosition{startPosOfCurrentConfig.PduByte + 1U, 0U};
                }
            }
        }
        else if (nextStartPos.PduByte == nextEndPos.PduByte)
        {
            // If the next right most signal is MSB, and if it doesnt starts on the same byte
            // as the current signal, and if the end position of the next signal
            // is on the same byte as its starting position,
            // then the current signal can go up to the end of next right most signal
            maxAllowed = nextEndPos;
        }
        else
        {
            // If the next right most signal is MSB, and if it doesnt starts on the same byte
            // as the current signal, and if the next signal extends over more bytes,
            // then the current signal can go up to the next signal start byte
            maxAllowed = PduPosition{nextStartPos.PduByte, 0U};
        }
    }
    else
    {
        // ByteOrderEnum::mostSignificantByteLast or ByteOrderEnum::opaque
        if (nextStartPos.PduByte == startPosOfCurrentConfig.PduByte)
        {
            // If the next right most signal is LSB, and if it starts on the same byte as the
            // current signal, then the current signal can go to the end of the PDU
            maxAllowed = PduPosition{eventConfig.pduLength, 0U};
        }
        else
        {
            // If the next right most signal is LSB, and if it doesnt start on the same byte as
            // the current signal, then the current signal ca go up to start position of the next
            // right most signal
            maxAllowed = nextStartPos;
        }
    }

    return maxAllowed;
}

const ISignalConfig* getRightMostSignal(uint32_t nextIndex, const S2SEventConfig& eventConfig, PduPosition currentPos)
{
    size_t iSignalConfigSize = eventConfig.iSignalConfigs.size();
    if (nextIndex >= iSignalConfigSize)
    {
        utils::Logger::GetInstance().LogError() << "Variable will be overflow. [nextIndex:" << nextIndex
                                                << ", iSignalConfigSize:" << iSignalConfigSize << "]";
        return nullptr;
    }
    // From previous checks it's ensured that nextIndex is within rage of the array
    const ISignalConfig* nextConfigPtr = &eventConfig.iSignalConfigs[static_cast<std::size_t>(nextIndex)];
    PduPosition nextStartPos           = getPosition(nextConfigPtr->startPosition);
    uint32_t okDistance                = 0U;
    uint32_t currentDistance           = nextStartPos.PduByte - currentPos.PduByte;

    if (currentDistance > 0U)
    {
        okDistance = currentDistance;
    }

    // Search for the right most signal position in the next bytes
    nextIndex++;
    while (nextIndex < iSignalConfigSize)
    {
        const ISignalConfig* tmpPtr = &eventConfig.iSignalConfigs[static_cast<std::size_t>(nextIndex)];
        nextStartPos                = getPosition(tmpPtr->startPosition);
        currentDistance             = nextStartPos.PduByte - currentPos.PduByte;
        if ((okDistance == 0U) && (currentDistance > 0U))
        {
            // If there is a MSB signal and if the start byte of that signal is
            // equal with the start start byte of the current signal, and if extends
            // on multiple bytes, and if it's the right most signal on that byte,
            // then we return the MSB signal and no need to search on the other bytes
            if (nextConfigPtr->packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst)
            {
                PduPosition msbStartPos = getPosition(nextConfigPtr->startPosition);
                PduPosition msbEndPos   = getNewPosition(nextConfigPtr->startPosition,
                                                       nextConfigPtr->length,
                                                       nextConfigPtr->packingByteOrder);
                if (msbStartPos.PduByte != msbEndPos.PduByte)
                {
                    break;
                }
            }
            okDistance = currentDistance;
        }
        else if ((okDistance > 0U) && (currentDistance > okDistance))
        {
            // The iteration went to far and we need to break and return the previous pointer
            break;
        }
        nextConfigPtr = tmpPtr;
        nextIndex++;
    }
    return nextConfigPtr;
}

} // namespace s2s
} // namespace com
