//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file abort.h
/// @brief Public Interfaces and Type Declarations of the AbortHandler Framework
//==============================================================================

#ifndef ARA_CORE_ABORT_H_
#define ARA_CORE_ABORT_H_

namespace ara {
namespace core {

/// @brief The type of a handler function and return value of SetAbortHandler().
///
/// This compensates for the fact that the C++ standard (up to and including C++14) prohibits that
/// "noexcept" appears in an alias-declaration.
///
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_222658}
using AbortHandler = void (*)();

/// @brief Set a custom global Abort handler function and return the previously installed one.
///
/// By setting nullptr, the implementation may restore the default handler instead.
///
/// This function can be called from multiple threads simultaneously; these calls are performed in
/// an implementation-defined sequence.
///
/// @param handler a custom Abort handler (or nullptr) description
///
/// @returns the previously installed Abort handler (or nullptr if none was installed)
///
/// @traceid{SWS_CORE_00051}
AbortHandler SetAbortHandler(AbortHandler handler) noexcept;

/// @brief Abort the current operation.
///
/// This function will never return to its caller. The stack is not unwound: destructors of variables
/// with automatic storage duration are not called.
///
/// @warning Destructors of variables with automatic, thread local and static storage durations are not invoked. 
///          Functions registered with std::atexit() and std::at_quick_exit(since C++11) are also not invoked. 
///
/// @param text a custom text to include in the log message being output description
///
/// @traceid{SWS_CORE_00052}
[[noreturn]] void Abort(char const* text) noexcept;

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_ABORT_H_
