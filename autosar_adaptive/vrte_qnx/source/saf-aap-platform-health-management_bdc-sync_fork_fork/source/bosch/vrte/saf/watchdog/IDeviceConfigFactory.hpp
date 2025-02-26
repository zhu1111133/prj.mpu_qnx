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

#ifndef IDEVICECONFIGFACTORY_HPP_INCLUDED
#define IDEVICECONFIGFACTORY_HPP_INCLUDED

#include <cstdint>

#include "ara/core/optional.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

/// @brief The watchdog device configuration.
/* RULECHECKER_comment(1:0,2:0, check_non_pod_struct, "Intentionally using a struct with non-pod members as alternatives would more complex", true_no_defect) */
/* RULECHECKER_comment(1:0,18:0, check_non_private_non_pod_field, "Intentionally using a struct with non-pod members as alternatives would more complex", true_no_defect) */
struct DeviceConfig final
{
    /// @brief Absolute file path of watchdog device file typically stored under /dev folder.
    /// Example: /dev/watchdog
    ara::core::String fileName{};
    /// @brief Minimum value of the watchdog timeout. If the watchdog does not support
    /// a minumum value it is not a window watchdog and the value is 0.
    /// The timeout is given in [ms].
    /// @todo Consider tolerances of watchdog timer and OS timer
    std::uint16_t timeoutMin{0U};
    /// @brief Maximum value of the watchdog timeout. The timeout is given in [ms].
    /// @todo Consider tolerances of watchdog timer and OS timer
    std::uint16_t timeoutMax{0U};
    /// @brief True if the watchdog device can be deactivated, else false (i.e. nowayout)
    bool canBeDeactivated{true};
    /// @brief True if the watchdog device needs a magic close operation for deactivation, else false
    bool needsMagicClose{false};
};

/// @brief Factory interface for a device configuration
/// The factory interface should abstract from how the configuration is read.
/// Possible implementations include reading the device configuration from flatcfg, environment variables, etc.
class IDeviceConfigFactory
{
public:
    /// @brief List of device configs
    using DeviceConfigurations = ara::core::Vector<DeviceConfig>;
    /// @brief Destructor
    /* RULECHECKER_comment(0, 2, check_min_instructions, "Default destructor has no body", true_no_defect) */
    virtual ~IDeviceConfigFactory() = default;
    /// @brief Returns the list of watchdog device configurations
    /// @returns A value if either no watchdog is configured, or all configurations are valid.
    /// It returns an error code in case at least one watchdog config could not be read.
    virtual ara::core::Optional<DeviceConfigurations> getDeviceConfigurations() const = 0;

protected:
    /// @brief Default constructor.
    /* RULECHECKER_comment(0, 2, check_min_instructions, "Default destructor has no body", true_no_defect) */
    IDeviceConfigFactory() = default;

    /// @brief No copy constructor.
    IDeviceConfigFactory(const IDeviceConfigFactory&) = delete;

    /// @brief No move constructor.
    IDeviceConfigFactory(IDeviceConfigFactory&& f_source_r) noexcept = delete;

    /// @brief No copy assignment operator
    IDeviceConfigFactory& operator=(const IDeviceConfigFactory& f_source_r) & = delete;

    /// @brief No move assignment operator.
    IDeviceConfigFactory& operator=(IDeviceConfigFactory&& f_source_r) & noexcept = delete;
};

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif