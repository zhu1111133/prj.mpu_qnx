//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef PHMDAEMONCONFIG_HPP_INCLUDED
#define PHMDAEMONCONFIG_HPP_INCLUDED

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

/// @brief Configuration parameters of the PHM daemon
class PhmDaemonConfig
{
public:
    /// @brief Get the Adaptive platform release as string
    /// @return Adaptive Platform release in the format of Rxx-yy as constant string
    static constexpr const char* getApRelease() noexcept
    {
        return "R21-11";
    }
};

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
