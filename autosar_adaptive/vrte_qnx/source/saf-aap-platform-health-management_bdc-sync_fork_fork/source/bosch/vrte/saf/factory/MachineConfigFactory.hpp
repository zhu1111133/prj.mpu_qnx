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

#ifndef MACHINE_CONFIG_FACTORY_HPP_INCLUDED
#define MACHINE_CONFIG_FACTORY_HPP_INCLUDED

#include "ara/core/optional.h"
#include "bosch/vrte/saf/factory/StaticConfig.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "bosch/vrte/saf/watchdog/IDeviceConfigFactory.hpp"

namespace PHMCOREFlatBuffer
{
/* RULECHECKER_comment(1:0,1:0, check_non_pod_struct, "External data type form generated flatbuffer code", true_no_defect) */
struct PHMCOREEcuCfg;
}  // namespace PHMCOREFlatBuffer

namespace flatcfg
{
class FlatCfg;
}

namespace bosch
{
namespace vrte
{
namespace saf
{

namespace logging
{
class PhmLogger;
}

namespace factory
{

/// @brief Factory for loading the PHM Machine Configuration
/// @details Provides methods to retrieve the settings from the PHM Machine configuration if a configuration is
/// provided. If no configuration is provided, the default values are returned.
class MachineConfigFactory : public watchdog::IDeviceConfigFactory
{
public:
    /// @brief Holds different buffer sizes that may be configured in the PHM Machine Config
    /// @details All buffer sizes are initialized with their default value
    struct SupervisionBufferConfig
    {
        /// @brief Configured buffer size for alive supervisions
        std::uint16_t bufferSizeAliveSupervision{StaticConfig::k_DefaultAliveSupCheckpointBufferElements};
        /// @brief Configured buffer size for deadline supervisions
        std::uint16_t bufferSizeDeadlineSupervision{StaticConfig::k_DefaultDeadlineSupCheckpointBufferElements};
        /// @brief Configured buffer size for logical supervisions
        std::uint16_t bufferSizeLogicalSupervision{StaticConfig::k_DefaultLogicalSupCheckpointBufferElements};
        /// @brief Configured buffer size for local supervisions
        std::uint16_t bufferSizeLocalSupervision{StaticConfig::k_DefaultLocalSupStatusUpdateBufferElements};
        /// @brief Configured buffer size for global supervisions
        std::uint16_t bufferSizeGlobalSupervision{StaticConfig::k_DefaultGlobalSupStatusUpdateBufferElements};
        /// @brief Configured buffer size for supervised entities
        std::uint16_t bufferSizeSupervisedEntity{StaticConfig::k_DefaultSupervisedEntityBufferElements};
    };

    /// @brief Constructor
    MachineConfigFactory() noexcept(true);

    /// @brief Destructor
    ~MachineConfigFactory() override = default;

    /// @brief No Copy Constructor
    MachineConfigFactory(const MachineConfigFactory&) = delete;
    /// @brief No Copy Assignment
    MachineConfigFactory& operator=(const MachineConfigFactory&) = delete;
    /// @brief No Move Constructor
    MachineConfigFactory(MachineConfigFactory&&) = delete;
    /// @brief No Move Assignment
    MachineConfigFactory& operator=(MachineConfigFactory&&) = delete;

    /// @brief Load and parse machine configuration
    /// @return True, if either no machine configuration is provided or a valid configuration was successfully loaded.
    ///         False, if an invalid machine configuration was provided.
    /// @note FlatCfg constructor does not define any exception guarantee and may throw a non specified exception
    /// @throws std::bad_alloc in case of insufficient memory
    bool init() noexcept(false);

    /// @copydoc IDeviceConfigFactory::getDeviceConfigurations()
    ara::core::Optional<watchdog::IDeviceConfigFactory::DeviceConfigurations> getDeviceConfigurations() const override;

    /// @brief Returns the configured phm daemon cycle time in nanoseconds
    /// @return Configured cycle time or default cycle time if not configured
    timers::NanoSecondType getCycleTimeInNs() const noexcept(true);

    /// @brief Returns whether phm shutdown is enabled
    /// @return True, if phm daemon should shutdown upon receiving SIGTERM signal
    ///         False, if phm daemon shutdown was disabled in the daemon configuration
    bool isPhmShutdownEnabled() const noexcept(true);

    /// @brief Returns the configured buffer sizes for supervisions
    /// @return Configured buffer sizes or default values if not configured
    const SupervisionBufferConfig& getSupervisionBufferConfig() const noexcept(true);

private:
    /// @brief Get the name of the SW Cluster for phmcore
    /// Since the phm machine config is optional, there may be no error but still no swcluster found.
    /// @param [in] f_cfg_r The flatcfg api
    /// @param [out] f_swClusterName_r The name of the found sw cluster
    /// @throws std::bad_alloc in case of insufficient memory
    /// @return true if no error occurred, else false
    bool getPhmCoreSwClusterName(flatcfg::FlatCfg& f_cfg_r,
                                 ara::core::Optional<ara::core::String>& f_swClusterName_r) noexcept(false);

    /// @brief Loads the phm machine config
    /// @param [in] f_cfg_r The flatcfg api
    /// @param [in] f_swClusterName_r The name of the phmcore sw cluster to load
    /// @throws std::bad_alloc for string allocation in case of insufficient memory
    /// @return true if no error occurred, else false
    bool loadPhmCoreConfig(flatcfg::FlatCfg& f_cfg_r, const ara::core::String& f_swClusterName_r) noexcept(false);

    /// @brief Loads the watchdog device configuration from machine config
    /// @param [in] f_flatBuffer_r The loaded machine config
    void loadWatchdogDevices(const PHMCOREFlatBuffer::PHMCOREEcuCfg& f_flatBuffer_r) noexcept(false);

    /// @brief Load PHM settings from the machine config. I.e. buffer sizes, periodicity, etc.
    /// @param [in] f_flatBuffer_r The flatcfg buffer
    void loadPhmSettings(const PHMCOREFlatBuffer::PHMCOREEcuCfg& f_flatBuffer_r) noexcept(true);

    /// @brief Log all configuration settings
    void logConfiguration() noexcept(true);

    /// @brief Configured watchdog devices
    /// By default, no watchdog device is configured
    watchdog::IDeviceConfigFactory::DeviceConfigurations watchdogConfigs{};

    /// @brief Configured PHM Daemon cycle time
    timers::NanoSecondType cycleTimeNs{StaticConfig::k_phmDaemonDefaultCycleTime};

    /// @brief Configured PHM Daemon shutdown behavior
    bool phmDaemonShutdownEnabled{StaticConfig::k_phmDaemonDefaultShutdownEnabled};

    /// @brief Configured supervision buffer sizes
    SupervisionBufferConfig supBufferCfg{};

    /// Logger object for logging messages
    logging::PhmLogger& logger_r{logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory)};
};

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
