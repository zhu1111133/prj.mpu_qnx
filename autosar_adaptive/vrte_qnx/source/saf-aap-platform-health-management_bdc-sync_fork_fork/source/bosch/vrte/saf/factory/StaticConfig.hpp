//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef STATICCONFIG_HPP_INCLUDED
#define STATICCONFIG_HPP_INCLUDED

#include <ara/core/optional.h>

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "bosch/vrte/saf/watchdog/IDeviceConfigFactory.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

/// @brief Static configurations
/// @details Configuration parameters which are currently not extracted from the configuration
/// and default parameters values for optional configurations.
class StaticConfig
{
public:
    /// Default buffer size of Alive Supervision checkpoint buffer
    static constexpr uint16_t k_DefaultAliveSupCheckpointBufferElements{100U};
    /// Default buffer size of Deadline Supervision checkpoint buffer
    static constexpr uint16_t k_DefaultDeadlineSupCheckpointBufferElements{100U};
    /// Default buffer size of Logical Supervision checkpoint buffer
    static constexpr uint16_t k_DefaultLogicalSupCheckpointBufferElements{100U};
    /// Default buffer size of Local Supervision buffer
    static constexpr uint16_t k_DefaultLocalSupStatusUpdateBufferElements{100U};
    /// Default buffer size of Global Supervision buffer
    static constexpr uint16_t k_DefaultGlobalSupStatusUpdateBufferElements{100U};
    /// Default buffer size of a SupervisedEntity (shared memory)
    static constexpr uint16_t k_DefaultSupervisedEntityBufferElements{ifappl::k_maxCheckpointBufferElements};

    /// @brief By default phm daemon shutdown is disabled
    static constexpr bool k_phmDaemonDefaultShutdownEnabled{false};
    /// @brief By default, 10ms cycle time is used
    static constexpr timers::NanoSecondType k_phmDaemonDefaultCycleTime{10000000U};
};

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
