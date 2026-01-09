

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
#include <ostream>

#include <map>
#include <vector>
#include <future>
#include <string>
#include <optional>
#include <variant>
#include <array>
#include <functional>
// #include <span>  // c++20
#ifdef UNIT_TEST
#include "ara/core/string_view.h"
using ara::core::StringView;
#endif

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

using String = std::string;
//using StringView = std::string_view;

template <typename T>
using Promise = std::promise<T>;

template <typename T>
using Future = std::future<T>;

template <typename K, typename V>
using Map = std::map<K, V>;

// template <typename K>
// using Optional = std::optional<K>;

template <typename T>
using Vector = std::vector<T>;

template <typename T, std::size_t N>
using Array = std::array<T, N>;

///*PRQA S 0045 EOF*/
template <typename... Types>
using Variant = std::variant<Types...>;
/*PRQA S 0045 EOF*/

//template <typename T>
//using Span = std::span<T>;

using result_type = std::future_status;

template <typename T>
using Set = std::set<T>;

using ClockType = std::chrono::system_clock;

using InstallTriggerCallback = std::function<void()>;

/* PRQA S 1034 EOF #RB_DEVIATION_PJ-W3_qacpp_1034 */
#define STUB [[maybe_unused]] const swupdate::debug::Monkey m(__builtin_FILE(), __builtin_FUNCTION(), static_cast<Int32>(__builtin_LINE()), logComponentName())

}  // namespace bsw
}  // namespace bosch

#endif  //TYPESDEFINE_HPP
