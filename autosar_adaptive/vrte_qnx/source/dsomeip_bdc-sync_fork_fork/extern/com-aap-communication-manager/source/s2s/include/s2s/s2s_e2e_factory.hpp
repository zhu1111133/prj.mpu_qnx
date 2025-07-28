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

#ifndef S2S_E2E_FACTORY_HPP
#define S2S_E2E_FACTORY_HPP

#include "e2e/E2EFactory.hpp"
#include "s2s/s2s_types.hpp"
#include "s2s/s2s_utils.hpp"

#include <functional>

namespace com
{
namespace s2s
{
/**
 * @brief Get start position of the E2E header.
 */
template<typename SignalVectorT>
inline uint32_t getStartPosition(const SignalVectorT* iSignals)
{
    uint32_t startPosition{0xFFFFFFFFU};
    for (const auto& signal : *iSignals)
    {
        if ((!signal) || (!signal->iSignal()) || (!signal->iSignal()->iSignalIPduMapping()))
        {
            // Continue to next mapping
            continue;
        }
        uint32_t newStartPosition{signal->iSignal()->iSignalIPduMapping()->startPosition()};
        if (newStartPosition < startPosition)
        {
            startPosition = newStartPosition;
        }
    }
    return startPosition;
}

/**
 * @brief Get the length of signals from a signal group.
 */
template<typename SignalVectorT>
inline uint32_t getLength(const SignalVectorT* iSignals, uint32_t startPos)
{
    uint32_t endPos{0U};
    uint32_t lenOfEnd{0U};
    PduPosition endPosition{0U, 0U};
    for (const auto& signal : *iSignals)
    {
        if ((!signal) || (!signal->iSignal()) || (!signal->iSignal()->iSignalIPduMapping()))
        {
            // Continue to next mapping
            continue;
        }
        auto len{signal->iSignal()->length()};
        auto pos{signal->iSignal()->iSignalIPduMapping()->startPosition()};
        auto order{signal->iSignal()->iSignalIPduMapping()->packingByteOrder()};
        PduPosition newPos{getNewPosition(pos, len, order)};
        if (newPos.PduByte > endPosition.PduByte
            || ((newPos.PduByte == endPosition.PduByte) && (newPos.PduBit > endPosition.PduBit)))
        {
            endPos      = pos;
            lenOfEnd    = len;
            endPosition = newPos;
        }
    }

    // rational for the rulechecker below: endPos, startPos and lenOfEnd will never reach the max of uint32_t. endPos -
    // startPos >=0 due to the logic of the implementation and thus the entire expression is >=0, so it will not reach
    // values beyond the minimal accepted value for size_t data type.
    
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
    return (endPos - startPos + lenOfEnd + 7U) / 8U;
    // clang-format on
}

/**
 * @brief Get S2S protectors.
 */
template<typename TriggerMappingsT>
std::vector<com::s2s::S2SE2EProtectorConfig> getProtectors(const TriggerMappingsT& triggerMappings,
                                                           const std::string& eventName)
{
    std::vector<com::s2s::S2SE2EProtectorConfig> protectors;
    for (const auto& mapping : triggerMappings)
    {
        if ((!mapping->iSignalTrigerring()) || (!mapping->eventName())
            || (mapping->eventName()->str().compare(eventName) != 0))
        {
            // Continue to next mapping
            continue;
        }
        const auto* signalGroup = mapping->iSignalTrigerring()->iSignalGroup();
        if ((!signalGroup) || (!signalGroup->iSignals()) || (!signalGroup->s2sProtectionProps())
            || (signalGroup->iSignals()->size() < 1U))
        {
            // Necessary configuration is missing
            continue;
        }
        uint32_t startPositionInBits{getStartPosition(signalGroup->iSignals())};
        uint32_t startPosition{startPositionInBits / 8U};
        uint32_t length{getLength(signalGroup->iSignals(), startPositionInBits)};
        auto protectionProps{signalGroup->s2sProtectionProps()};
        std::function<std::unique_ptr<com::e2e::IE2EProtector>(const com::e2e::ProfileConfig&)> func
            = com::e2e::getE2EProtector;
        auto protector{com::e2e::getE2E(protectionProps, 0U, func)};
        protectors.push_back(S2SE2EProtectorConfig{startPosition, length, std::move(protector)});
    }
    return protectors;
}

/**
 * @brief Get S2S checkers.
 */
template<typename TriggerMappingsT>
std::vector<com::s2s::S2SE2ECheckerConfig> getCheckers(const TriggerMappingsT& triggerMappings,
                                                       const std::string& eventName)
{
    std::vector<com::s2s::S2SE2ECheckerConfig> checkers;
    for (const auto& mapping : triggerMappings)
    {
        if ((!mapping->iSignalTrigerring()) || (!mapping->eventName())
            || (mapping->eventName()->str().compare(eventName) != 0))
        {
            // Continue to next mapping
            continue;
        }
        const auto* signalGroup = mapping->iSignalTrigerring()->iSignalGroup();
        if ((!signalGroup) || (!signalGroup->iSignals()) || (!signalGroup->s2sProtectionProps())
            || (signalGroup->iSignals()->size() < 1U))
        {
            // Necessary configuration is missing
            continue;
        }

        uint32_t startPositionInBits{getStartPosition(signalGroup->iSignals())};
        uint32_t startPosition{startPositionInBits / 8U};
        uint32_t length{getLength(signalGroup->iSignals(), startPositionInBits)};
        auto protectionProps{signalGroup->s2sProtectionProps()};
        std::function<std::unique_ptr<com::e2e::IE2EChecker>(const com::e2e::ProfileConfig&)> func
            = com::e2e::getE2EChecker;
        auto checker{com::e2e::getE2E(protectionProps, 0U, func)};
        checkers.push_back(S2SE2ECheckerConfig{startPosition, length, std::move(checker)});
    }
    return checkers;
}

} // namespace s2s
} // namespace com

#endif
