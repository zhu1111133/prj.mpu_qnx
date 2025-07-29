//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file abort.cpp
/// @brief Interface to ara::core::Abort
//==============================================================================================

#include <ara/core/abort.h>

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <mutex>

#include "ara/core/extension/mutex.h"

namespace ara {
namespace core {

static std::atomic<AbortHandler> g_abortHandler{nullptr};

AbortHandler SetAbortHandler(AbortHandler handler) noexcept {
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The true-conditional branch cannot be covered in tests as std::atomic<void (*)()> is implemented using lock-free atomic CPU instructions on all our supported variants.
#    pragma CTC SKIP
#endif
    if (!g_abortHandler.is_lock_free()) {
        std::cerr << "SetAbortHandler failed\n";
        // coverity[autosar_cpp14_a15_5_2_violation] Installing a custom abort-handler on a platform with non-lock-free std::atomic<void (*)()> implementation is non-deterministic.
        std::abort();
    }
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

    AbortHandler oldHandler{g_abortHandler.exchange(handler)};
    return oldHandler;
}

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this function cannot be reached by tests after std::abort() is called, but the business logic before it is tested.
#    pragma CTC SKIP
#endif
void Abort(const char* text) noexcept {
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "g_abortMutex is static to guarantee thread safety.", true)
    static std::mutex g_abortMutex{};

    /// @traceid{SWS_CORE_12407}
    std::lock_guard<std::mutex> lock{g_abortMutex};

    /// @traceid{SWS_CORE_12403}
    if (text != nullptr) {
        std::cerr << "Explicit Abort Operation: " << text << "\n";
    } else {
        std::cerr << "Explicit Abort Operation via ara::core::Abort() invocation.\n";
    }

    /// @traceid{SWS_CORE_12404}
    AbortHandler const handler{g_abortHandler.load()};
    if (handler != nullptr) {
        handler();
    }

    /// @traceid{SWS_CORE_12402}
    /// @traceid{SWS_CORE_12405}
    /// @traceid{SWS_CORE_12406}
    // coverity[autosar_cpp14_a15_5_2_violation] This is defined by the AUTOSAR Adaptive specification, and is expected behavior.
    std::abort();
}
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

}  // namespace core
}  // namespace ara
