#include "s2s/s2s_validation.hpp"

#include "s2s/logger/s2s_log.hpp"
#include "s2s/s2s_utils.hpp"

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
                                               const PduPosition& currentPos);

/**
 * @brief Check signal start and end position for E2E
 * @param eventPdu pdu is used by event
 * @param iSignals Signal List information
 * @param iSignalGroups SignalGroup List information
 * @return TRUE if signal position are valid
 */
static bool checkSignalPositionForE2E(const IPdu& eventPdu,
                                      const std::map<std::string, ISignal>& iSignals,
                                      const std::map<std::string, ISignalGroup>& iSignalGroups);

S2SEventConfig getAndValidateEventConfig(
    const uint32_t serviceId,
    const uint32_t instanceId,
    const uint32_t eventId,
    const std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::vector<std::string>>& serviceInstanceToSignalMapping,
    const std::map<std::string, ISignal>& iSignals,
    const std::map<std::string, ISignalGroup>& iSignalGroups,
    const std::vector<IPdu>& iSignalIPdus)
{
    S2SEventConfig eventConfig;
    auto& log = Logger::GetInstance();

    // Initially start with invalid configuration
    eventConfig.isConfigurationValid = false;

    // Get the list of signal names associated to the eventId
    auto eventMappingIt = serviceInstanceToSignalMapping.find(std::make_tuple(serviceId, instanceId, eventId));

    // If eventId was not found we return an invalid configuration
    if (eventMappingIt == serviceInstanceToSignalMapping.end())
    {
        log.LogWarn() << "Event information was not found in the s2s event mapping. ServiceID: " << serviceId
                      << " InstanceID: " << instanceId << " EventID: " << eventId;
        return eventConfig;
    }

    auto& eventSignals = eventMappingIt->second;

    // If the signal list is empty then no point in continuing
    if (eventSignals.size() == 0U)
    {
        log.LogWarn() << "Signal list is empty for ServiceID: " << serviceId << " InstanceID: " << instanceId
                      << " EventID: " << eventId;
        return eventConfig;
    }

    // Check for duplicate signal names. If a duplicate signal is found then return invalid configuration
    if (eventSignals.size() != std::set<std::string>(eventSignals.begin(), eventSignals.end()).size())
    {
        log.LogWarn() << "Duplicate signal found for ServiceID: " << serviceId << " InstanceID: " << instanceId
                      << " EventID: " << eventId;
        return eventConfig;
    }

    // Get the PDU which contains the signal names
    const IPdu* eventPdu = getPdu(eventSignals, iSignalIPdus);

    // If a PDU was not found that contain all of the signal names, then we return
    // an invalid configuration
    if (eventPdu == nullptr)
    {
        log.LogWarn() << "PDU was not found that contains all the signals for ServiceID: " << serviceId
                      << " InstanceID: " << instanceId << " EventID: " << eventId;
        return eventConfig;
    }

    if (!checkSignalPositionForE2E(*eventPdu, iSignals, iSignalGroups))
    {
        log.LogError() << "Signal and SignalGroup position in Pdu is fail. ServiceID: " << serviceId
                       << " InstanceID: " << instanceId << " EventID: " << eventId;
        return eventConfig;
    }

    eventConfig.pduLength        = eventPdu->length;
    eventConfig.unusedBitPattern = eventPdu->unusedBitPattern;

    // If the pdu length has size 0 then no point in continuing
    if (eventConfig.pduLength == 0U)
    {
        log.LogWarn() << "PDU length is 0 for ServiceID: " << serviceId << " InstanceID: " << instanceId
                      << " EventID: " << eventId;
        return eventConfig;
    }

    // Iterate the event signal names list and fill up the S2SEventConfig structure
    for (auto eventSignalsIt = eventSignals.begin(); eventSignalsIt != eventSignals.end(); eventSignalsIt++)
    {
        auto iSignalIt = iSignals.find(*eventSignalsIt);
        auto iPduIt    = eventPdu->iSignalToIPduMappings.find(*eventSignalsIt);

        // If configuration for the current signal name is not found, then we return
        // an invalid configuration
        // No point in checking the iPduIt because of previous checks
        if (iSignalIt == iSignals.end())
        {
            log.LogWarn() << "Event signal (" << *eventSignalsIt
                          << ") was not found in the signal list for ServiceID: " << serviceId
                          << " InstanceID: " << instanceId << " EventID: " << eventId;
            return eventConfig;
        }

        // If the length of the signal is 0 then we return an invalid configuration
        if (iSignalIt->second.length == 0U)
        {
            log.LogWarn() << "Event signal (" << *eventSignalsIt << ") has length 0 for ServiceID: " << serviceId
                          << " InstanceID: " << instanceId << " EventID: " << eventId;
            return eventConfig;
        }

        eventConfig.iSignalConfigs.push_back({*eventSignalsIt,
                                              iPduIt->second.startPosition,
                                              iSignalIt->second.length,
                                              iPduIt->second.packingByteOrder,
                                              iSignalIt->second.iSignalType});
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

    log.LogDebug() << "Printing ISignalsConfigs for ServiceID: " << serviceId << " InstanceID: " << instanceId
                   << " EventID: " << eventId;
    for (uint32_t i = 0U; i < eventConfig.iSignalConfigs.size(); i++)
    {
        auto& cfg = eventConfig.iSignalConfigs[i];
        log.LogDebug() << "SID: " << serviceId << " IID: " << instanceId << " EID: " << eventId << cfg;
    }

    // Validate the event configuration
    eventConfig.isConfigurationValid = validateEventConfig(eventConfig);
    return eventConfig;
}

const IPdu* getPdu(const std::vector<std::string>& signalList, const std::vector<IPdu>& iSignalIPdus)
{
    // Iterate thru all of the pdu's
    for (auto pduIt = iSignalIPdus.begin(); pduIt != iSignalIPdus.end(); pduIt++)
    {
        auto& pduMappings = pduIt->iSignalToIPduMappings;

        // If the current pdu mapping does not have the same size as the signal list
        // no point in proceeding with the current pdu
        if (pduMappings.size() - pduIt->signalNumForE2eHeader == signalList.size())
        {
            bool allSignalsFound = true;

            // Iterate thru all of the signal names
            for (auto signalNameIt = signalList.begin(); signalNameIt != signalList.end(); signalNameIt++)
            {
                // If the signal name is not found in the pdu, then this is not
                // the pdu associated to the event
                if (pduMappings.find(*signalNameIt) == pduMappings.end())
                {
                    allSignalsFound = false;
                    break;
                }
            }
            // If all of the signal names were found in the same pdu, then this
            // is the pdu associated to the event
            if (allSignalsFound)
            {
                return &(*pduIt);
            }
        }
    }

    return nullptr;
}

bool validateEventConfig(const S2SEventConfig& eventConfig)
{
    auto& log                      = Logger::GetInstance();
    const size_t iSignalConfigSize = eventConfig.iSignalConfigs.size();

    for (uint32_t i = 0U; i < iSignalConfigSize; i++)
    {
        auto& currentConfig                 = eventConfig.iSignalConfigs[i];
        PduPosition startPosOfCurrentConfig = getPosition(currentConfig.startPosition);
        PduPosition lastPosOfCurrentConfig  = getNewPosition(currentConfig.startPosition,
                                                            currentConfig.length,
                                                            currentConfig.packingByteOrder);

        log.LogDebug() << "Current config Info " << currentConfig << " Start: " << startPosOfCurrentConfig
                       << " End: " << lastPosOfCurrentConfig;

        PduPosition maxAllowed{0U, 0U};

        if ((currentConfig.iSignalType == ISignalTypeEnum::array) && (currentConfig.packingByteOrder != opaque))
        {
            // A ComSignal of type uint8[n] shall be configured to
            // have opqaue endianess ( [SWS_Com_00553] )
            log.LogWarn() << "Current signal is of type array and the packingByteOrder is not opaque"
                             " SigName::"
                          << currentConfig.iSignalName;
            return false;
        }

        if (currentConfig.packingByteOrder == ByteOrderEnum::mostSignificantByteFirst)
        {
            if (i < (iSignalConfigSize - 1U))
            {
                // Check the next signal configuration
                auto& nextConfig = eventConfig.iSignalConfigs[i + 1U];

                log.LogDebug() << "Next config Info " << nextConfig;

                if (nextConfig.packingByteOrder == ByteOrderEnum::mostSignificantByteFirst)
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
                            log.LogWarn() << "Next LBS overlaps current MSB." << nextConfig
                                          << " Start: " << nextStartPos << " End: " << nextEndPos;
                            return false;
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

            if ((currentConfig.packingByteOrder == ByteOrderEnum::opaque)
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

            if (i < (iSignalConfigSize - 1U))
            {
                // Check the next signal configuration
                {
                    auto& nextConfig = eventConfig.iSignalConfigs[i + 1U];
                    log.LogDebug() << "Next config Info " << nextConfig;

                    if ((nextConfig.packingByteOrder == ByteOrderEnum::mostSignificantByteLast)
                        || (nextConfig.packingByteOrder == ByteOrderEnum::opaque))
                    {
                        PduPosition nextStartPos = getPosition(nextConfig.startPosition);
                        if (nextStartPos.PduByte == startPosOfCurrentConfig.PduByte)
                        {
                            PduPosition nextEndPos = getNewPosition(nextConfig.startPosition,
                                                                    nextConfig.length,
                                                                    nextConfig.packingByteOrder);
                            if ((nextEndPos.PduByte != nextStartPos.PduByte)
                                || (nextEndPos.PduBit >= startPosOfCurrentConfig.PduBit))
                            {
                                // If the next signal is LSB, and if it has the same start byte
                                // as the current signal, then the next signal should not overextend
                                // on multiple bytes, or if it does not overextend, it should not have an end
                                // bit larger or equal to the start bit of the current signal
                                log.LogWarn()
                                    << "Next LSB overlaps with current LSB. Next Config Start: " << nextStartPos
                                    << " Next Config End: " << nextEndPos << " Current Config start "
                                    << startPosOfCurrentConfig;
                                return false;
                            }
                        }
                    }
                }

                if (lastPosOfCurrentConfig.PduByte != startPosOfCurrentConfig.PduByte)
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
                    auto nextConfigPtr = getRightMostSignal(i + 1U, eventConfig, startPosOfCurrentConfig);

                    log.LogDebug() << " Right Most signal Info: " << *nextConfigPtr;

                    PduPosition nextStartPos = getPosition(nextConfigPtr->startPosition);

                    if (nextConfigPtr->packingByteOrder == ByteOrderEnum::mostSignificantByteFirst)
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
                }
                else
                {
                    // No check is necessary if the signal doesn't overextend to next bytes
                    continue;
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
    }

    // All configuration checks have passed.
    return true;
}

const ISignalConfig* getRightMostSignal(uint32_t nextIndex,
                                        const S2SEventConfig& eventConfig,
                                        const PduPosition& currentPos)
{
    size_t iSignalConfigSize = eventConfig.iSignalConfigs.size();
    // From previous checks it's ensured that nextIndex is within rage of the array
    const ISignalConfig* nextConfigPtr = &eventConfig.iSignalConfigs[nextIndex];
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
        const ISignalConfig* tmpPtr = &eventConfig.iSignalConfigs[nextIndex];
        nextStartPos                = getPosition(tmpPtr->startPosition);
        currentDistance             = nextStartPos.PduByte - currentPos.PduByte;
        if ((okDistance == 0U) && (currentDistance > 0U))
        {
            // If there is a MSB signal and if the start byte of that signal is
            // equal with the start start byte of the current signal, and if extends
            // on multiple bytes, and if it's the right most signal on that byte,
            // then we return the MSB signal and no need to search on the other bytes
            if (nextConfigPtr->packingByteOrder == ByteOrderEnum::mostSignificantByteFirst)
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

bool checkSignalPositionForE2E(const IPdu& eventPdu,
                               const std::map<std::string, ISignal>& iSignals,
                               const std::map<std::string, ISignalGroup>& iSignalGroups)
{
    auto& log = Logger::GetInstance();

    for (uint32_t i = 0U; i < eventPdu.e2eConfigs.size(); i++)
    {
        uint32_t targetE2EStartPosition = eventPdu.e2eConfigs[i].startPosition;
        uint32_t targetE2EEndPosition   = eventPdu.e2eConfigs[i].startPosition + eventPdu.e2eConfigs[i].length - 1U;

        for (uint32_t j = i + 1U; j < eventPdu.e2eConfigs.size(); j++)
        {
            uint32_t anotherE2EStartPosition = eventPdu.e2eConfigs[j].startPosition;
            uint32_t anotherE2EEndPosition = eventPdu.e2eConfigs[j].startPosition + eventPdu.e2eConfigs[j].length - 1U;

            if (((targetE2EStartPosition <= anotherE2EStartPosition)
                 && (targetE2EEndPosition >= anotherE2EStartPosition))
                || ((targetE2EStartPosition <= anotherE2EEndPosition) && (targetE2EEndPosition >= anotherE2EEndPosition))
                || ((targetE2EStartPosition >= anotherE2EStartPosition)
                    && (targetE2EEndPosition <= anotherE2EEndPosition)))
            {
                log.LogError() << "SignalGroups position in Pdu is duplicate."
                               << "One start position is " << targetE2EStartPosition << ", One end position is "
                               << targetE2EEndPosition << ", Other start position is " << anotherE2EStartPosition
                               << ", Other end position is " << anotherE2EEndPosition;
                return false;
            }
        }

        auto signalsInGroup = iSignalGroups.find(eventPdu.e2eConfigs[i].signalGroupName)->second.signals;
        for (auto signalMap = eventPdu.iSignalToIPduMappings.begin(); signalMap != eventPdu.iSignalToIPduMappings.end();
             signalMap++)
        {
            if (std::find(signalsInGroup.begin(), signalsInGroup.end(), signalMap->first) == signalsInGroup.end())
            {
                auto signal                  = iSignals.find(signalMap->first);
                uint32_t signalStartPosition = getPosition(signalMap->second.startPosition).PduByte;
                uint32_t signalEndPosition   = getNewPosition(signalMap->second.startPosition,
                                                            signal->second.length,
                                                            signalMap->second.packingByteOrder)
                                                 .PduByte;

                if (((targetE2EStartPosition <= signalStartPosition) && (targetE2EEndPosition >= signalStartPosition))
                    || ((targetE2EStartPosition <= signalEndPosition) && (targetE2EEndPosition >= signalEndPosition))
                    || ((targetE2EStartPosition >= signalStartPosition) && (targetE2EEndPosition <= signalEndPosition)))
                {
                    log.LogError() << "SignalGroup and Signal position in Pdu is duplicate."
                                   << "SignalGroup start position is " << targetE2EStartPosition
                                   << ", SignalGroup end position is " << targetE2EEndPosition
                                   << ", Signal start position is " << signalStartPosition
                                   << ", Signal end position is " << signalEndPosition;
                    return false;
                }
            }
        }
    }

    return true;
}

} // namespace s2s
} // namespace com
