//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef E2EFACTORY_HPP
#define E2EFACTORY_HPP

#include "mocks/com/e2e/Mock_E2EFactory.hpp"

namespace com
{
namespace e2e
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_E2EFactory* MockE2EFactory;

} // namespace mock

inline namespace mockin
{
/** @brief Wrapper functions to call the static object's functions. */

static inline std::unique_ptr<IE2EProtector> getE2EProtector(const ProfileConfig& profileConfig)
{
    return mock::MockE2EFactory->getE2EProtector(profileConfig);
}

static inline std::unique_ptr<IE2EChecker> getE2EChecker(const ProfileConfig& profileConfig)
{
    return mock::MockE2EFactory->getE2EChecker(profileConfig);
}

template<typename ProtectionPropsT, typename FactoryT>
auto getE2E(const ProtectionPropsT* protectionProps, uint16_t componentId, FactoryT& factory)
    -> decltype(factory(ProfileConfig_Disabled()))
{
    return mock::MockE2EFactory->getE2E(protectionProps, componentId, factory);
}

template<typename InstanceT, typename EventT>
std::unique_ptr<IE2EProtector> getEventE2EProtector(const InstanceT& instance, const EventT& event)
{
    return mock::MockE2EFactory->getEventE2EProtector_(instance, event);
}

template<typename InstanceT, typename MethodT>
std::unique_ptr<IE2EProtector> getMethodE2EProtector(const InstanceT& instance, const MethodT& method)
{
    return mock::MockE2EFactory->getMethodE2EProtector_(instance, method);
}

template<typename InstanceT, typename EventT>
std::unique_ptr<IE2EChecker> getEventE2EChecker(const InstanceT& instance, const EventT& event)
{
    return mock::MockE2EFactory->getEventE2EChecker_(instance, event);
}

template<typename InstanceT, typename MethodT>
std::unique_ptr<IE2EChecker> getMethodE2EChecker(const InstanceT& instance, const MethodT& method)
{
    return mock::MockE2EFactory->getMethodE2EChecker_(instance, method);
}

} // namespace mockin
} // namespace e2e
} // namespace com

#endif
