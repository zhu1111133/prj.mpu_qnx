//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "bosch/vrte/saf/factory/MachineConfigFactory.hpp"

#include <limits>

#include "ara/core/string.h"
#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "flatc/phmcore_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"
#include "flatcfg/flatcfg_error.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

namespace
{
/// @brief Prefix for all log messages
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] Empty namespace ensures uniqueness for cpp file scope
static constexpr char const* kLogPrefix{"Factory for FlatCfg MachineConfig:"};

/// @brief Update a field in case the provided value is not the flatbuffer default value
/// @note In case of optional integer values in flatbuffer files, the flatbuffer API will just return 0 if the value was
/// not set. For all optional integers of the machine config, 0 would be invalid so we can safely use this to recognize
/// the default value.
/// @param [in,out] f_field_r   The field to update
/// @param [in] f_value         The value provided by flatbuffer
void updateNonDefaultValue(std::uint16_t& f_field_r, const std::uint16_t f_value) noexcept(true)
{
    constexpr static std::uint16_t defaultValue{0U};
    if (f_value != defaultValue)
    {
        f_field_r = f_value;
    }
}
}  // namespace

MachineConfigFactory::MachineConfigFactory() noexcept(true) : watchdog::IDeviceConfigFactory()
{
}

bool MachineConfigFactory::init() noexcept(false)
{
    flatcfg::FlatCfg flatCfgPhmCore{flatbuffers::vrte::PHMCORE{}};

    ara::core::Optional<ara::core::String> foundCoreSwCluster{};
    const bool success{getPhmCoreSwClusterName(flatCfgPhmCore, foundCoreSwCluster)};

    if (!success)
    {
        // error while getting the SwCluster name
        return false;
    }
    if (!foundCoreSwCluster)
    {
        // No error, but also no sw cluster found for phmcore
        // This is fine, since the machine config is optional
        return true;
    }

    // No error and found a machine config
    return loadPhmCoreConfig(flatCfgPhmCore, *foundCoreSwCluster);
}

bool MachineConfigFactory::getPhmCoreSwClusterName(
    flatcfg::FlatCfg& f_cfg_r, ara::core::Optional<ara::core::String>& f_swClusterName_r) noexcept(false)
{
    f_swClusterName_r = ara::core::nullopt;
    const ara::core::Result<ara::core::Vector<ara::core::String>> result{f_cfg_r.getSwClusterList()};
    if (result)
    {
        const auto swClusterCount{result.Value().size()};
        if (swClusterCount == 1U)
        {
            f_swClusterName_r = result.Value().front();
        }
        else if (swClusterCount > 1U)
        {
            logger_r.LogError() << kLogPrefix << "Loading of PHM Machine Configuration failed. Found" << swClusterCount
                                << "machine configurations, expected at most 1";
            return false;
        }
        else
        {
            // No Swcl found for phmcore
            // This is fine, since machine config is optional
            logger_r.LogInfo() << kLogPrefix << "No PHM Machine Configuration found. Using default configuration.";
            logConfiguration();
        }
    }
    else
    {
        logger_r.LogError() << kLogPrefix << "Loading of PHM Machine Configuration failed:" << result.Error().Message();
        return false;
    }
    return true;
}

bool MachineConfigFactory::loadPhmCoreConfig(flatcfg::FlatCfg& f_cfg_r,
                                             const ara::core::String& f_swClusterName_r) noexcept(false)
{
    const ara::core::Result<std::shared_ptr<void>> result{f_cfg_r.load(f_swClusterName_r)};
    if (!result)
    {
        logger_r.LogError() << kLogPrefix << "Loading of PHM Machine Configuration failed:" << result.Error().Message();
        return false;
    }
    const std::shared_ptr<void>& buffer{result.Value()};
    if (buffer == nullptr)
    {
        logger_r.LogError() << kLogPrefix << "Loading of PHM Machine Configuration failed.";
        return false;
    }

    const PHMCOREFlatBuffer::PHMCOREEcuCfg* flatBuffer_p{PHMCOREFlatBuffer::GetPHMCOREEcuCfg(buffer.get())};
    assert(flatBuffer_p != nullptr);
    if (flatBuffer_p == nullptr)
    {
        return false;
    }

    loadPhmSettings(*flatBuffer_p);
    loadWatchdogDevices(*flatBuffer_p);
    logger_r.LogInfo() << kLogPrefix << "Loading of PHM Machine Configuration succeeded.";
    logConfiguration();
    return true;
}

void MachineConfigFactory::loadWatchdogDevices(const PHMCOREFlatBuffer::PHMCOREEcuCfg& f_flatBuffer_r) noexcept(false)
{
    const auto* watchdogs{f_flatBuffer_r.watchdogs()};
    if ((watchdogs == nullptr) || (watchdogs->size() == 0U))
    {
        // no watchdog devices configured
        return;
    }

    watchdogConfigs.reserve(static_cast<std::size_t>(watchdogs->size()));
    for (const auto& wdg : *watchdogs)
    {
        watchdog::DeviceConfig config{};

        assert(wdg->maxTimeout() <= std::numeric_limits<std::uint16_t>::max());
        // coverity[autosar_cpp14_a4_7_1_violation] SDG definitions guarantee uint16 boundaries
        config.timeoutMax = static_cast<std::uint16_t>(wdg->maxTimeout());

        // coverity[cert_exp34_c_violation] PHMCORE.ecucfgdsl Watchdog.deviceFilePath MANDATORY
        // coverity[dereference] PHMCORE.ecucfgdsl Watchdog.deviceFilePath MANDATORY
        config.fileName = ara::core::String(wdg->deviceFilePath()->begin(), wdg->deviceFilePath()->end());
        if (wdg->hasValueDeactivateOnShutdown())
        {
            config.canBeDeactivated = wdg->deactivateOnShutdown();
        }
        if (wdg->hasValueRequireMagicClose())
        {
            config.needsMagicClose = wdg->requireMagicClose();
        }
        watchdogConfigs.push_back(std::move(config));
    }
}

void MachineConfigFactory::loadPhmSettings(const PHMCOREFlatBuffer::PHMCOREEcuCfg& f_flatBuffer_r) noexcept(true)
{
    const auto* configContainer{f_flatBuffer_r.config()};
    if ((configContainer != nullptr) && (configContainer->size() == 1U))
    {
        const auto* config{configContainer->Get(0U)};
        updateNonDefaultValue(supBufferCfg.bufferSizeAliveSupervision, config->bufferSizeAliveSupervision());
        updateNonDefaultValue(supBufferCfg.bufferSizeDeadlineSupervision, config->bufferSizeDeadlineSupervision());
        updateNonDefaultValue(supBufferCfg.bufferSizeLogicalSupervision, config->bufferSizeLogicalSupervision());
        updateNonDefaultValue(supBufferCfg.bufferSizeLocalSupervision, config->bufferSizeLocalSupervision());
        updateNonDefaultValue(supBufferCfg.bufferSizeGlobalSupervision, config->bufferSizeGlobalSupervision());
        updateNonDefaultValue(supBufferCfg.bufferSizeSupervisedEntity, config->bufferSizeSupervisedEntity());
        if (config->periodicity() != 0U)
        {
            cycleTimeNs = timers::TimeConversion::convertMilliSecToNanoSec(static_cast<double>(config->periodicity()));
        }
        if (config->hasValueEnableTerminationRequest())
        {
            phmDaemonShutdownEnabled = config->enableTerminationRequest();
        }

        // Because the phm-lib will also need to know of a changed shared memory size (which it currently does not).
        // The support for configuring shared memory size is delayed until pipc migration.
        if (supBufferCfg.bufferSizeSupervisedEntity != StaticConfig::k_DefaultSupervisedEntityBufferElements)
        {
            supBufferCfg.bufferSizeSupervisedEntity = StaticConfig::k_DefaultSupervisedEntityBufferElements;
            logger_r.LogWarn() << kLogPrefix
                               << "Configuring Supervised Entity buffer size from machine config is currently not "
                                  "supported. Using default buffer size of"
                               << StaticConfig::k_DefaultSupervisedEntityBufferElements << "checkpoints";
        }
    }
}

ara::core::Optional<watchdog::IDeviceConfigFactory::DeviceConfigurations>
MachineConfigFactory::getDeviceConfigurations() const
{
    return watchdogConfigs;
}

timers::NanoSecondType MachineConfigFactory::getCycleTimeInNs() const noexcept(true)
{
    return cycleTimeNs;
}

bool MachineConfigFactory::isPhmShutdownEnabled() const noexcept(true)
{
    return phmDaemonShutdownEnabled;
}

const MachineConfigFactory::SupervisionBufferConfig& MachineConfigFactory::getSupervisionBufferConfig() const
    noexcept(true)
{
    return supBufferCfg;
}

void MachineConfigFactory::logConfiguration() noexcept(true)
{
    /* RULECHECKER_comment(0, 18, check_conditional_as_sub_expression, "Ternary operation is very simple", true_no_defect) */
    const char* const shutdownBool{isPhmShutdownEnabled() ? "true" : "false"};
    logger_r.LogDebug() << kLogPrefix << "Alive Supervision buffer size:" << supBufferCfg.bufferSizeAliveSupervision;
    logger_r.LogDebug() << kLogPrefix
                        << "Deadline Supervision buffer size:" << supBufferCfg.bufferSizeDeadlineSupervision;
    logger_r.LogDebug() << kLogPrefix
                        << "Logical Supervision buffer size:" << supBufferCfg.bufferSizeLogicalSupervision;
    logger_r.LogDebug() << kLogPrefix << "Local Supervision buffer size:" << supBufferCfg.bufferSizeLocalSupervision;
    logger_r.LogDebug() << kLogPrefix << "Global Supervision buffer size:" << supBufferCfg.bufferSizeGlobalSupervision;
    logger_r.LogDebug() << kLogPrefix << "SupervisedEntity buffer size:" << supBufferCfg.bufferSizeSupervisedEntity;
    logger_r.LogDebug() << kLogPrefix << "Shutdown enabled:" << shutdownBool;
    logger_r.LogDebug() << kLogPrefix << "Periodicity:" << getCycleTimeInNs() << "ns";
    logger_r.LogDebug() << kLogPrefix << "Configured watchdogs:" << watchdogConfigs.size();
    std::uint32_t wdgCount{1U};
    for (const auto& wdgConfig : watchdogConfigs)
    {
        const char* const wdgMagicCloseBool{wdgConfig.needsMagicClose ? "true" : "false"};
        const char* const wdgDeactivatedBool{wdgConfig.canBeDeactivated ? "true" : "false"};
        logger_r.LogDebug() << kLogPrefix << "Watchdog" << wdgCount << "- device file:" << wdgConfig.fileName;
        logger_r.LogDebug() << kLogPrefix << "Watchdog" << wdgCount << "- max timeout:" << wdgConfig.timeoutMax << "ms";
        logger_r.LogDebug() << kLogPrefix << "Watchdog" << wdgCount << "- needs magic close:" << wdgMagicCloseBool;
        logger_r.LogDebug() << kLogPrefix << "Watchdog" << wdgCount
                            << "- deactivate on phm shutdown:" << wdgDeactivatedBool;
        // coverity[autosar_cpp14_a4_7_1_violation] Value limited by amount of watchdog configurations, which is smaller.
        ++wdgCount;
    }

    if (watchdogConfigs.empty())
    {
        logger_r.LogWarn() << kLogPrefix << "No watchdog configured";
    }
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
