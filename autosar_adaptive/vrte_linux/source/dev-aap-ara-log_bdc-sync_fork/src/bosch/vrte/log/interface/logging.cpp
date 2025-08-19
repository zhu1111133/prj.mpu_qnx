//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file logging.cpp
/// @brief This file contains the DLT context abstraction for the logging API.
//==============================================================================

#include <ara/log/common.h>

#include "core/log_manager.h"
#include "interface/log_factory.h"

using bosch::vrte::log::AR2111LogFactory;
using bosch::vrte::log::ILogFactory;

namespace ara {
namespace log {

class Logger;

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription) noexcept {
    auto lf = std::shared_ptr<ILogFactory>(new AR2111LogFactory{});
    auto& lm = bosch::vrte::log::GetLogManager();
    auto lc = lm.CreateLogContext(lf, ctxId, ctxDescription);
    return reinterpret_cast<Logger&>(lc->GetLogger());
}

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription,
                     ara::log::LogLevel ctxDefLogLevel) noexcept {
    auto lf = std::shared_ptr<ILogFactory>(new AR2111LogFactory{});
    auto& lm = bosch::vrte::log::GetLogManager();
    auto lc = lm.CreateLogContext(lf, ctxId, ctxDescription, ctxDefLogLevel);
    return reinterpret_cast<Logger&>(lc->GetLogger());
}

void RegisterConnectionStateHandler(ConnectionStateHandler callback) noexcept {
    auto& lm = bosch::vrte::log::GetLogManager();
    return lm.SetConnectionStateHandler(callback);
}

}  // namespace log
}  // namespace ara
