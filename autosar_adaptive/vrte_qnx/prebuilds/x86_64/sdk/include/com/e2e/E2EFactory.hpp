//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2020-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef E2EFACTORY_HPP
#define E2EFACTORY_HPP

#include "config/Service.hpp"
#include "e2e/E2EProfiles.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "utils/Logger.hpp"

#include <functional>

namespace com
{
namespace e2e
{
/**
 * @brief Function to get an E2E-protector , based on the configuration data
 *
 * Creates an instance of an E2E-protector on the heap based on the configuration data and returns a pointer to it.
 * HEAP-usage is assumed to be allowed during the creation of a proxy/skeleton class, but not during the usage of the
 * protector
 *
 * @param cde Configuration data for the E2E-protector
 * @return If provided configuration is valid , return a pointer to the E2E-protector instance  , otherwise return a
 * disabled protector
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EProtector> getE2EProtector(const ProfileConfig& cde);

/**
 * @brief Function to get an E2E-checker , based on the configuration data
 *
 * Creates an instance of an E2E-checker on the heap based on the configuration data and returns a pointer to it.
 * HEAP-usage is assumed to be allowed during the creation of a proxy/skeleton class, but not during the usage of the
 * checker
 *
 * @param cde Configuration data for the E2E-checker
 * @return If provided configuration is valid , return a pointer to the E2E-checker instance , otherwise return a
 * disabled checker
 */
// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> getE2EChecker(const ProfileConfig& cde);

/**
 * @brief Get a E2EProtector or E2EChecker pointer based on the protectionProps configuration.
 *
 * If the protection props contains a profile that is not supported, or if there is no protectionProps,
 * a E2EProtector or E2EChecker with Profile disabled will be returned.
 */
template<typename ProtectionPropsT, typename FactoryT>
auto getE2E(const ProtectionPropsT* protectionProps, uint16_t componentId, FactoryT& factory)
    -> decltype(factory(ProfileConfig_Disabled()))
{
    if (!protectionProps)
    {
        return factory(ProfileConfig_Disabled());
    }
    for (const auto& protection : *protectionProps)
    {
        if (protection->profileConfig()->profileName() && (protection->componentId() == componentId))
        {
            StateMachineConfig sm{
                protection->profileConfig()->windowSizeValid(),         // windowSizeValid
                protection->profileConfig()->windowSizeInvalid(),       // windowSizeInvalid
                protection->profileConfig()->windowSizeInit(),          // windowSizeInit
                protection->profileConfig()->clearFromValidToInvalid(), // clearFromValidToInvalid
                protection->profileConfig()->maxErrorStateInit(),       // maxErrorStateInit
                protection->profileConfig()->maxErrorStateInvalid(),    // maxErrorStateInvalid
                protection->profileConfig()->maxErrorStateValid(),      // maxErrorStateValid
                protection->profileConfig()->minOkStateInit(),          // minOkStateInit
                protection->profileConfig()->minOkStateInvalid(),       // minOkStateInvalid
                protection->profileConfig()->minOkStateValid()          // minOkStateValid
            };
            if (protection->profileConfig()->profileName()->str() == "PROFILE_04")
            {
                uint32_t minDataLength{protection->minDataLength()};
                uint32_t maxDataLength{protection->maxDataLength()};
                uint32_t maxDeltaCounter{protection->profileConfig()->maxDeltaCounter()};

                if ((minDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDeltaCounter <= std::numeric_limits<uint16_t>::max()))
                {
                    ProfileConfig_04 profile_04{protection->dataId(),                   // dataId
                                                static_cast<uint16_t>(minDataLength),   // minDataLength
                                                static_cast<uint16_t>(maxDataLength),   // maxDataLength
                                                static_cast<uint16_t>(maxDeltaCounter), // maxDeltaCounter
                                                0U,                                     // offset
                                                sm};
                    return factory(profile_04);
                }
                else
                {
                    utils::Logger::GetInstance().LogError()
                        << "Value of Profile 4 configuration is too large. minDataLength=" << minDataLength
                        << ", maxDataLength=" << maxDataLength << ", maxDeltaCounter=" << maxDeltaCounter;
                }
            }
            if (protection->profileConfig()->profileName()->str() == "PROFILE_05")
            {
                uint32_t dataId{protection->dataId()};
                uint32_t dataLength{protection->dataLength()};
                uint32_t maxDeltaCounter{protection->profileConfig()->maxDeltaCounter()};

                if ((dataId <= std::numeric_limits<uint16_t>::max())
                    && (dataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDeltaCounter <= std::numeric_limits<uint8_t>::max()))
                {
                    ProfileConfig_05 profile_05{static_cast<uint16_t>(dataId),         // dataId
                                                static_cast<uint16_t>(dataLength),     // dataLength
                                                static_cast<uint8_t>(maxDeltaCounter), // maxDeltaCounter
                                                0U,
                                                sm};
                    return factory(profile_05);
                }
                else
                {
                    utils::Logger::GetInstance().LogError()
                        << "Value of Profile 5 configuration is too large. dataId=" << dataId
                        << ", dataLength=" << dataLength << ", maxDeltaCounter=" << maxDeltaCounter;
                }
            }
            if (protection->profileConfig()->profileName()->str() == "PROFILE_06")
            {
                uint32_t dataId{protection->dataId()};
                uint32_t minDataLength{protection->minDataLength()};
                uint32_t maxDataLength{protection->maxDataLength()};
                uint32_t maxDeltaCounter{protection->profileConfig()->maxDeltaCounter()};

                if ((dataId <= std::numeric_limits<uint16_t>::max())
                    && (minDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDeltaCounter <= std::numeric_limits<uint16_t>::max()))
                {
                    ProfileConfig_06 profile_06{static_cast<uint16_t>(dataId),          // dataId
                                                static_cast<uint16_t>(minDataLength),   // minDataLength
                                                static_cast<uint16_t>(maxDataLength),   // maxDataLength
                                                static_cast<uint16_t>(maxDeltaCounter), // maxDeltaCounter
                                                0U,                                     // offset
                                                sm};
                    return factory(profile_06);
                }
                else
                {
                    utils::Logger::GetInstance().LogError()
                        << "Value of Profile 6 configuration is too large. dataId=" << dataId
                        << ", minDataLength=" << minDataLength << ", maxDataLength=" << maxDataLength
                        << ", maxDeltaCounter=" << maxDeltaCounter;
                }
            }
            if (protection->profileConfig()->profileName()->str() == "PROFILE_07")
            {
                ProfileConfig_07 profile_07{protection->dataId(),                           // dataId
                                            protection->minDataLength(),                    // minDataLength
                                            protection->maxDataLength(),                    // maxDataLength
                                            protection->profileConfig()->maxDeltaCounter(), // maxDeltaCounter
                                            0U,                                             // offset
                                            sm};
                return factory(profile_07);
            }
            if (protection->profileConfig()->profileName()->str() == "PROFILE_11")
            {
                uint32_t dataId{protection->dataId()};
                uint32_t dataLength{protection->dataLength()};
                uint32_t maxDeltaCounter{protection->profileConfig()->maxDeltaCounter()};

                if ((dataId <= std::numeric_limits<uint16_t>::max())
                    && (dataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDeltaCounter <= std::numeric_limits<uint8_t>::max()))
                {
                    ProfileConfig_11 profile_11{static_cast<uint16_t>(dataId),             // dataId
                                                protection->profileConfig()->dataIdMode(), // dataIdMode
                                                static_cast<uint16_t>(dataLength),         // dataLength
                                                static_cast<uint8_t>(maxDeltaCounter),     // maxDeltaCounter
                                                0U,                                        // offset
                                                sm};
                    return factory(profile_11);
                }
                else
                {
                    utils::Logger::GetInstance().LogError()
                        << "Value of Profile 11 configuration is too large. dataId=" << dataId
                        << ", dataLength=" << dataLength << ", maxDeltaCounter=" << maxDeltaCounter;
                }
            }
            if (protection->profileConfig()->profileName()->str() == "PROFILE_04m")
            {
                uint32_t minDataLength{protection->minDataLength()};
                uint32_t maxDataLength{protection->maxDataLength()};
                uint32_t maxDeltaCounter{protection->profileConfig()->maxDeltaCounter()};

                if ((minDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDataLength <= std::numeric_limits<uint16_t>::max())
                    && (maxDeltaCounter <= std::numeric_limits<uint16_t>::max()))
                {
                    ProfileConfig_04m profile_04m{protection->dataId(),                   // dataId
                                                  static_cast<uint16_t>(minDataLength),   // minDataLength
                                                  static_cast<uint16_t>(maxDataLength),   // maxDataLength
                                                  protection->sourceId(),                 // sourceId
                                                  static_cast<uint16_t>(maxDeltaCounter), // maxDeltaCounter
                                                  0U,                                     // offset
                                                  sm};
                    return factory(profile_04m);
                }
                else
                {
                    utils::Logger::GetInstance().LogError()
                        << "Value of Profile 4m configuration is too large. minDataLength=" << minDataLength
                        << ", maxDataLength=" << maxDataLength << ", maxDeltaCounter=" << maxDeltaCounter;
                }
            }

            // Profile not supported! Break and return ProfileConfig_Disabled.
            break;
        }
    }
    return factory(ProfileConfig_Disabled());
}

/**
 * @brief Get a Event E2EProtector.
 *
 * The IPC variant will always return a E2EProtector with Profile disabled.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
// clang-format on
template<typename InstanceT, typename EventT, typename = com::config::EnableIfIpcEvent<EventT>>
std::unique_ptr<IE2EProtector> getEventE2EProtector(const InstanceT&, const EventT&)
{
    return getE2EProtector(ProfileConfig_Disabled());
}

/**
 * @brief Get a Event E2EChecker.
 *
 * The IPC variant will always return a E2EChecker with Profile disabled.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
// clang-format on
template<typename InstanceT, typename EventT, typename = com::config::EnableIfIpcEvent<EventT>>
std::unique_ptr<IE2EChecker> getEventE2EChecker(const InstanceT&, const EventT&)
{
    return getE2EChecker(ProfileConfig_Disabled());
}

/**
 * @brief Get a Method E2EProtector.
 *
 * The IPC variant will always return a E2EProtector with Profile disabled.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
// clang-format on
template<typename InstanceT, typename MethodT, typename = com::config::EnableIfIpcMethod<MethodT>>
std::unique_ptr<IE2EProtector> getMethodE2EProtector(const InstanceT&, const MethodT&)
{
    return getE2EProtector(ProfileConfig_Disabled());
}

/**
 * @brief Get a Method E2EChecker.
 *
 * The IPC variant will always return a E2EChecker with Profile disabled.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
// clang-format on
template<typename InstanceT, typename MethodT, typename = com::config::EnableIfIpcMethod<MethodT>>
std::unique_ptr<IE2EChecker> getMethodE2EChecker(const InstanceT&, const MethodT&)
{
    return getE2EChecker(ProfileConfig_Disabled());
}

/**
 * @brief Get a Event E2EProtector.
 */
template<typename InstanceT, typename EventT, typename = com::config::EnableIfNotIpcEvent<EventT>, typename = EventT>
std::unique_ptr<IE2EProtector> getEventE2EProtector(const InstanceT& instance, const EventT& event)
{
    std::function<std::unique_ptr<IE2EProtector>(const ProfileConfig&)> func = getE2EProtector;
    return getE2E(instance.eventProtectionProps(), event.id(), func);
}

/**
 * @brief Get a Event E2EChecker.
 */
template<typename InstanceT, typename EventT, typename = com::config::EnableIfNotIpcEvent<EventT>, typename = EventT>
std::unique_ptr<IE2EChecker> getEventE2EChecker(const InstanceT& instance, const EventT& event)
{
    std::function<std::unique_ptr<IE2EChecker>(const ProfileConfig&)> func = getE2EChecker;
    return getE2E(instance.eventProtectionProps(), event.id(), func);
}

/**
 * @brief Get a Method E2EProtector.
 */
template<typename InstanceT, typename MethodT, typename = com::config::EnableIfNotIpcMethod<MethodT>, typename = MethodT>
std::unique_ptr<IE2EProtector> getMethodE2EProtector(const InstanceT& instance, const MethodT& method)
{
    std::function<std::unique_ptr<IE2EProtector>(const ProfileConfig&)> func = getE2EProtector;
    return getE2E(instance.methodProtectionProps(), method.id(), func);
}

/**
 * @brief Get a Method E2EChecker.
 */
template<typename InstanceT, typename MethodT, typename = com::config::EnableIfNotIpcMethod<MethodT>, typename = MethodT>
std::unique_ptr<IE2EChecker> getMethodE2EChecker(const InstanceT& instance, const MethodT& method)
{
    std::function<std::unique_ptr<IE2EChecker>(const ProfileConfig&)> func = getE2EChecker;
    return getE2E(instance.methodProtectionProps(), method.id(), func);
}

} // namespace e2e
} // namespace com

#endif
