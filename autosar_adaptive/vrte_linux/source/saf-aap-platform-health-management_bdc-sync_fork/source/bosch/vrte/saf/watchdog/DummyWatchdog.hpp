//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef DUMMYWATCHDOG_HPP_INCLUDED
#define DUMMYWATCHDOG_HPP_INCLUDED

#include "bosch/vrte/saf/watchdog/IWatchdogIf.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

/// @brief This dummy watchdog implementation is used when watchdog support is disabled
class DummyWatchdog : public IWatchdogIf
{
public:
    /// @brief Initialize Watchdog - does nothing
    /// @returns Always true
    bool init(std::int64_t f_cycleTimeInNs) noexcept override
    {
        static_cast<void>(f_cycleTimeInNs);
        return true;
    }

    /// @brief Enable Watchdog - does nothing
    /// @returns Always true
    bool enable(void) noexcept override
    {
        return true;
    }

    /// @brief Disable Watchdog - does nothing
    void disable(void) noexcept override
    {
    }

    /// @brief Trigger Watchdog - does nothing
    void serviceWatchdog(void) noexcept override
    {
    }

    /// @brief Fire Watchdog - does nothing
    void fireWatchdogReaction(void) noexcept override
    {
    }
};

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif  // IWATCHDOGIF_HPP_INCLUDED
