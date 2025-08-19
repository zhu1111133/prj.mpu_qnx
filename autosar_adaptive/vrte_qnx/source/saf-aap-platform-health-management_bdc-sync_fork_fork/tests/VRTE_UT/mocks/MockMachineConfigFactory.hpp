//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCK_MACHINE_CONFIG_FACTORY_HPP_INCLUDED
#define MOCK_MACHINE_CONFIG_FACTORY_HPP_INCLUDED

#include "bosch/vrte/saf/factory/MachineConfigFactory.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

/// @brief Comparison operator for SupervisionBufferConfig type
/// Comparing two instances of this type would only ever be needed for unit tests
/// @param [in] lhs The instance on the left side of ==
/// @param[in] rhs The instance on the right side of ==
/// @returns true, if both instances have the same attribute values, else false
bool operator==(const MachineConfigFactory::SupervisionBufferConfig& lhs,
                const MachineConfigFactory::SupervisionBufferConfig& rhs)
{
    return (lhs.bufferSizeAliveSupervision == rhs.bufferSizeAliveSupervision) &&
           (lhs.bufferSizeDeadlineSupervision == rhs.bufferSizeDeadlineSupervision) &&
           (lhs.bufferSizeGlobalSupervision == rhs.bufferSizeGlobalSupervision) &&
           (lhs.bufferSizeLocalSupervision == rhs.bufferSizeLocalSupervision) &&
           (lhs.bufferSizeLogicalSupervision == rhs.bufferSizeLogicalSupervision) &&
           (lhs.bufferSizeSupervisedEntity == rhs.bufferSizeSupervisedEntity);
}

class MockMachineConfigFactory : public MachineConfigFactory
{
public:
    MockMachineConfigFactory() noexcept(true) : MachineConfigFactory()
    {
    }

    virtual ~MockMachineConfigFactory() = default;

    MOCK_METHOD(bool, init, (), (noexcept(false)));
    MOCK_METHOD((ara::core::Optional<watchdog::IDeviceConfigFactory::DeviceConfigurations>), getDeviceConfigurations,
                (), (const, override));
    MOCK_METHOD(timers::NanoSecondType, getCycleTimeInNs, (), (const, noexcept(true)));
    MOCK_METHOD(bool, isPhmShutdownEnabled, (), (const, noexcept(true)));
    MOCK_METHOD(const SupervisionBufferConfig&, getSupervisionBufferConfig, (), (const, noexcept(true)));
};

MockMachineConfigFactory* s_mockMachineConfigFactory_p = new MockMachineConfigFactory;

MachineConfigFactory::MachineConfigFactory() noexcept(true) :
    watchdog::IDeviceConfigFactory(), logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory))
{
}

bool MachineConfigFactory::init() noexcept(false)
{
    return s_mockMachineConfigFactory_p->init();
}

ara::core::Optional<watchdog::IDeviceConfigFactory::DeviceConfigurations>
MachineConfigFactory::getDeviceConfigurations() const
{
    return s_mockMachineConfigFactory_p->getDeviceConfigurations();
}
timers::NanoSecondType MachineConfigFactory::getCycleTimeInNs() const noexcept(true)
{
    return s_mockMachineConfigFactory_p->getCycleTimeInNs();
}

bool MachineConfigFactory::isPhmShutdownEnabled() const noexcept(true)
{
    return s_mockMachineConfigFactory_p->isPhmShutdownEnabled();
}
const MachineConfigFactory::SupervisionBufferConfig& MachineConfigFactory::getSupervisionBufferConfig() const
    noexcept(true)
{
    return s_mockMachineConfigFactory_p->getSupervisionBufferConfig();
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
