//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_CONFIG_FLATCFG_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CONFIG_FLATCFG_H_

#include <unordered_map>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/log/common.h"
#include "core/config.h"
#include "core/i_log_config.h"
#include "log_flatcfg_generated.h"

namespace bosch {
namespace vrte {
namespace log {
class ILogChannelConfig;

namespace core {

/// @class LogConfigFlatcfg
/// @brief Configuration interface to the flatcfg component
/// @details
///
/// This class is used to interpret, store and make the manifest configuration
/// values available to the LOG library component.
/// It uses the flatcfg component which exposes the relevant
/// parts of the LOG model configuration.
class LogConfigFlatcfg : public ILogConfig {
   public:
    /// @brief Load and sanity check the configuration
    /// @details
    ///
    /// This is done by loading the LOG flatbuffer using
    /// flatcfg and checking the model version.
    LogConfigFlatcfg();

    /// @brief Get all log channel configurations for the given context ID.
    ///
    /// If the context ID is not found, an empty map is returned.
    ///
    /// @param context_id The context_id of the ILogChannelConfig to retrieve.
    /// @return A map of LogMode to ILogChannelConfig shared pointers for the given context ID.
    const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>& GetAllLogChannelConfig(
        ara::core::StringView context_id) const override;

    /// @brief Retrieves the ILogChannelConfig associated with the given context_id and mode.
    ///
    /// @param context_id The context_id of the ILogChannelConfig to retrieve.
    /// @param mode The mode of the ILogChannelConfig to retrieve.
    /// @return A shared pointer to the ILogChannelConfig associated with the given context_id and mode, or nullptr if
    /// not found.
    std::shared_ptr<ILogChannelConfig> GetLogChannelConfigWithMode(ara::core::StringView context_id,
                                                                   ara::log::LogMode mode) const override;

    ara::core::Result<bool> GetDisableLogging() const override;
    ara::core::Result<std::uint32_t> GetLibQueueSize() const override;
    ara::core::Result<ara::core::StringView> GetApplicationId() const override;
    ara::core::Result<ara::core::StringView> GetApplicationDescription() const override;
    bool IsConsoleUsed() const override;
    bool IsDLTDUsed() const override;
    bool IsConfigLoaded() const override;

   private:
    /// @brief Use flatcfg to load the config buffer into memory
    /// @return true on Success
    bool LoadFlatBuffer();

    /// @brief Check the config and create the LogChannelConfigs
    /// @return true on Success
    bool ProcessFlatBuffer();

    /// @brief Parse DltSinkUser buffer and set sink category.
    /// @param DltSinkUser buffer
    void ProcessFlatBufferParseSinks(const flatbuffers::Vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>> *sinks);

    /// @brief Helper function to update an existing log channel with a new log channel.
    ///
    /// This function checks the log level of both the existing and new log channels, and updates the existing channel
    /// with the new channel if the new channel has a higher log level.
    ///
    /// @param existing_channel The existing log channel to update.
    /// @param new_channel The new log channel to update the existing channel with.
    void UpdateExistingLogChannel(std::shared_ptr<ILogChannelConfig>& existing_channel,
                                  const std::shared_ptr<ILogChannelConfig>& new_channel);

    /// @brief  Updates the log channel map for a given mode and context ID.
    ///
    /// If a log channel with the same log mode and context ID already exists, the function will update the existing log
    /// channel with the new one if the new log channel has a higher log level. If the context ID does not exist, it
    /// will be added to the map. If the log mode does not exist for a specific context ID, it will be added to the map.
    ///
    /// @param  ctid The context ID of the log channel configuration.
    /// @param  mode The log mode for which the log channel configuration should be updated.
    /// @param  cfg_lc A shared pointer to the new log channel configuration.
    void UpdateLogChannelMap(const ara::log::internal::StringType& ctid, ara::log::LogMode mode,
                             const std::shared_ptr<ILogChannelConfig>& cfg_lc);
    /// Is set after a LOG flatbuffer is available
    bool is_load_success_ = false;

    /// Set if a sink has the console category
    bool is_console_used_ = false;

    /// Set if a sink has the remote category
    bool is_dltd_used_ = false;

    // Owns the LogChannel configurations and is used for lookup with LogMode information
    std::unordered_map<ara::log::internal::StringType,
                       std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>>
        ctx_mode_channels_map_{};
    const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>> empty_channel_cfg_{};

    // Memory loaded by flatcfg, contains log config
    std::shared_ptr<void> buffer_{};

    /// Entry point into the global librb-aralog configuration model
    const LOGFlatBuffer::UserConfig* cfg_ = nullptr;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CONFIG_FLATCFG_H_
