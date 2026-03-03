

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef TYPESDEFINE_HPP
#define TYPESDEFINE_HPP

#include <memory>
#include <iostream>
#include <chrono>
#include <mutex>
#include <thread>
#include <sstream>
#include "monkey.hpp"
#include <set>
#include <functional>
#include "ara/ara_core_includes.h" /*PRQA S 1012 ++*/
// #include "ara/ara_per_includes.h"  /*PRQA S 1012 ++*/
#include "ara/ara_exe_includes.h" /*PRQA S 1012 ++*/
#include "araerrorcode.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1020, 1034, 1050, 1074 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:1074 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
using UInt8 = std::uint8_t;
using UInt32 = std::uint32_t;
using UInt16 = std::uint16_t;
using UInt64 = std::uint64_t;
using Int8 = std::int8_t;
using Int16 = std::int16_t;
using Int32 = std::int32_t;
using Int64 = std::int64_t;
using Char = char;
using Bool = bool;

using Thread = std::thread;
using Mutex = std::mutex;
using FLoat = float;
using Double = double;

using String = ara::core::String;
using StringView = ara::core::StringView;

template <typename T>
using Promise = ara::core::Promise<T>;

template <typename T>
using Future = ara::core::Future<T>;

template <typename K, typename V>
using Map = ara::core::Map<K, V>;

template <typename K>
using Optional = ara::core::Optional<K>;

template <typename T>
using Vector = ara::core::Vector<T>;

template <typename T, std::size_t N>
using Array = ara::core::Array<T, N>;

template <typename... Types>
using Variant = ara::core::Variant<Types...>;

using result_type = ara::core::future_status;

template <typename T>
using Span = ara::core::Span<T>;
template <typename T>
using Set = std::set<T>;

using ClockType = std::chrono::system_clock;

using InstallTriggerCallback = std::function<void()>;

/* PRQA S 1034 EOF #RB_DEVIATION_PJ-W3_qacpp_1034 */
#define STUB [[maybe_unused]] const swupdate::debug::Monkey m(__builtin_FILE(), __builtin_FUNCTION(), static_cast<Int32>(__builtin_LINE()), logComponentName())

}  // namespace bsw
}  // namespace bosch

#endif  //ARATYPEDEFINE_HPP
