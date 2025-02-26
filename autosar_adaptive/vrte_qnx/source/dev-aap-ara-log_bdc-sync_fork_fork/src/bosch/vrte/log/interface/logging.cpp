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

/// @file logging.cpp
/// @brief This file contains the DLT context abstraction for the logging API.
//============================================================================

#include <ara/log/common.h>

#include "ara/core/abort.h"
#include "core/log_manager.h"
#include "interface/log_factory.h"

using bosch::vrte::log::AR2111LogFactory;
using bosch::vrte::log::ILogFactory;

namespace ara {
namespace log {

class Logger;

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription) noexcept {
    auto& lm = bosch::vrte::log::GetLogManager();
    ara::log::internal::PoolAllocator<AR2111LogFactory, ara::log::internal::MP_TAG> alloc{};

    // coverity[cert_mem56_cpp_violation:FALSE] #58020: shared_ptr is created by wrapping the raw pointer returned by new only once.
    // coverity[autosar_cpp14_a18_5_8_violation] "lm.CreateLogContext()" call already takes care of pointer ownership management.
    std::shared_ptr<ILogFactory> lf = std::allocate_shared<AR2111LogFactory>(alloc);
    auto lc = lm.CreateLogContext(lf, ctxId, ctxDescription);
    if (lc == nullptr) {
        ara::core::Abort("[ARA::LOG][LIB] CreateLogContext() failed since lc is nullptr!");
    }
    // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    return reinterpret_cast<Logger&>(lc->GetLogger());
}

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription,
                     ara::log::LogLevel ctxDefLogLevel) noexcept {
    auto& lm = bosch::vrte::log::GetLogManager();
    ara::log::internal::PoolAllocator<AR2111LogFactory, ara::log::internal::MP_TAG> alloc{};

    // coverity[cert_mem56_cpp_violation:FALSE] #58020: shared_ptr is created by wrapping the raw pointer returned by new only once.
    // coverity[autosar_cpp14_a18_5_8_violation] "lm.CreateLogContext()" call already takes care of pointer ownership management.
    std::shared_ptr<ILogFactory> lf = std::allocate_shared<AR2111LogFactory>(alloc);
    auto lc = lm.CreateLogContext(lf, ctxId, ctxDescription, ctxDefLogLevel);
    if (lc == nullptr) {
        ara::core::Abort("[ARA::LOG][LIB] CreateLogContext() overload failed since lc is nullptr!");
    }
    // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    return reinterpret_cast<Logger&>(lc->GetLogger());
}

void RegisterConnectionStateHandler(ConnectionStateHandler callback) noexcept {
    auto& lm = bosch::vrte::log::GetLogManager();
    return lm.SetConnectionStateHandler(callback);
}

}  // namespace log
}  // namespace ara
