//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "log_channel_config_flatcfg.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {
ara::log::LogLevel ParseFlatcfgLogLevel(std::int32_t lvl_int) {
    // lvl_int is cast to an enum with underlying type int32_t. Validation whether
    // lvl_int actually represents a valid log level happens in the function ConvertToLogLevel.
    // If not, Log level kWarn is returned as a default.
    auto flat_level = static_cast<ara::log::internal::FlatcfgLogLevel>(lvl_int);
    return ara::log::internal::ConvertToLogLevel(flat_level);
}

/// @todo: Deprecate the transformation of DLT_LOGSINK_DLT to kRemote during the next AUTOSAR Version update
ara::log::LogMode ParseFlatcfgLogMode(std::int32_t mode_int) {
    auto flat_mode = static_cast<FlatcfgLogMode>(mode_int);
    switch (flat_mode) {
        case FlatcfgLogMode::LOGCFG_LOG_MODE_CONSOLE:
            return LogMode::kConsole;
        case FlatcfgLogMode::LOGCFG_LOG_MODE_FILE:
            return LogMode::kFile;
        case FlatcfgLogMode::LOGCFG_LOG_MODE_DLT:
            /// The DLT_LOGSINK_DLT DltLogSink Category is transformed into this
            /// It should only be consumed by the dlt-daemon, but is needed here
            /// for 20-11 compatibility.
            return LogMode::kRemote;
        case FlatcfgLogMode::LOGCFG_LOG_MODE_REMOTE:
            return LogMode::kRemote;
        default:
            // coverity[autosar_cpp14_a0_1_1_violation] The assigned value is used during error handling.
            WARN_LOG("unknown LogMode enum: " << static_cast<std::underlying_type_t<FlatcfgLogMode>>(flat_mode)
                                              << " Using kConsole");
            return LogMode::kConsole;
    }
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
