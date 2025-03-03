//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file abort.cpp
/// @brief Interface to ara::core::Abort
//==============================================================================

#include <ara/core/abort.h>

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <mutex>

namespace ara {
namespace core {

static std::atomic<AbortHandler> g_abortHandler;

AbortHandler SetAbortHandler(AbortHandler handler) noexcept {
    // Below if-condition cannot be checked in any test, therefore code coverage for the statement below is not
    // possible. Argumentation necessary for RT_8 code coverage metrics
    if (!g_abortHandler.is_lock_free()) {
        std::cerr << "SetAbortHandler failed\n";
        std::abort();
    }

    AbortHandler oldHandler = g_abortHandler.exchange(handler);
    return oldHandler;
}

void Abort(const char* text) noexcept {
    static std::mutex g_abortMutex;

    /// @traceid{SWS_CORE_12407}
    std::lock_guard<std::mutex> lock{g_abortMutex};

    /// @traceid{SWS_CORE_12403}
    if (text != nullptr) {
        std::cerr << "Explicit Operation Abortion: " << text << "\n";
    } else {
        std::cerr << "Explicit Operation Abortion\n";
    }

    /// @traceid{SWS_CORE_12404}
    AbortHandler const handler = g_abortHandler.load();
    if (handler != nullptr) {
        handler();
    }

    /// @traceid{SWS_CORE_12402}
    /// @traceid{SWS_CORE_12405}
    /// @traceid{SWS_CORE_12406}
    std::abort();
    // The end of this function can technically never be reached, so code coverage tools will never be able to fully
    // cover this function.
    // Argumentation necessary for RT_8 code coverage metrics
}

}  // namespace core
}  // namespace ara
