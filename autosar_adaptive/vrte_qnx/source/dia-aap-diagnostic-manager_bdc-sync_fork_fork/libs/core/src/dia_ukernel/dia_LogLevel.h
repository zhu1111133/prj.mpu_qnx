/*!
 * \file
 *
 * \brief      Different supported Log-Level types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOG_LEVEL_H_INCLUDED
#define DIA_UCORE_LOG_LEVEL_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <cstdint>

namespace dia {

namespace ukernel {

/*! \enum dia::LogLevel
 *
 *  \ingroup dia_uCore
 *
 *  \brief Different supported Log-Level types
 */
enum class LogLevel : std::uint8_t
{
   Fatal   =  0, // indicates unpredictable behavior, inconsistent state, unrecoverable error, typically application needs to be restarted
   Error   =  1, // indicates an error, malfunction detected, impact to correct functionality
   Warning =  2, // indicates a warning, correct behaviour cannot be ensured
   Minimal =  3, // only minimal info is traced, input from or output to other source, information to provide high level understanding
   Info1   =  4, // detailed information prio 1, reserved for trace output optimization
   Info2   =  5, // detailed information prio 2, reserved for trace output optimization
   Info3   =  6, // detailed information prio 3, reserved for trace output optimization
   Info4   =  7, // detailed information prio 4, reserved for trace output optimization
   Info    =  8, // detailed information prio 5, to be used during normal development
   Debug1  =  9, // debug information on programmer level prio 1, reserved for trace output optimization
   Debug2  = 10, // debug information on programmer level prio 2, reserved for trace output optimization
   Debug3  = 11, // debug information on programmer level prio 3, reserved for trace output optimization
   Debug4  = 12, // debug information on programmer level prio 4, reserved for trace output optimization
   Debug   = 13  // debug information on programmer level prio 5, to be used during normal development
};

constexpr uint8_t UKERNEL_NUM_LOGLEVELS = 14U;

bool operator <( const LogLevel f_lhs , const LogLevel f_rhs );

bool operator <= ( const LogLevel f_lhs , const LogLevel f_rhs );

bool operator > ( const LogLevel f_lhs , const LogLevel f_rhs );

bool operator >= ( const LogLevel f_lhs , const LogLevel f_rhs );

} // namespace ukernel

} // namespace dia

constexpr dia::ukernel::LogLevel TR_LEVEL_FAT  { dia::ukernel::LogLevel::Fatal };
constexpr dia::ukernel::LogLevel TR_LEVEL_ERR  { dia::ukernel::LogLevel::Error };
constexpr dia::ukernel::LogLevel TR_LEVEL_WRN  { dia::ukernel::LogLevel::Warning };
constexpr dia::ukernel::LogLevel TR_LEVEL_MIN  { dia::ukernel::LogLevel::Minimal };

constexpr dia::ukernel::LogLevel TR_LEVEL_INF1 { dia::ukernel::LogLevel::Info1 };
constexpr dia::ukernel::LogLevel TR_LEVEL_INF2 { dia::ukernel::LogLevel::Info2 };
constexpr dia::ukernel::LogLevel TR_LEVEL_INF3 { dia::ukernel::LogLevel::Info3 };
constexpr dia::ukernel::LogLevel TR_LEVEL_INF4 { dia::ukernel::LogLevel::Info4 };
constexpr dia::ukernel::LogLevel TR_LEVEL_INF5 { dia::ukernel::LogLevel::Info };
constexpr dia::ukernel::LogLevel TR_LEVEL_INF  { dia::ukernel::LogLevel::Info };


constexpr dia::ukernel::LogLevel TR_LEVEL_DBG1 { dia::ukernel::LogLevel::Debug1 };
constexpr dia::ukernel::LogLevel TR_LEVEL_DBG2 { dia::ukernel::LogLevel::Debug2 };
constexpr dia::ukernel::LogLevel TR_LEVEL_DBG3 { dia::ukernel::LogLevel::Debug3 };
constexpr dia::ukernel::LogLevel TR_LEVEL_DBG4 { dia::ukernel::LogLevel::Debug4 };
constexpr dia::ukernel::LogLevel TR_LEVEL_DBG5 { dia::ukernel::LogLevel::Debug };
constexpr dia::ukernel::LogLevel TR_LEVEL_DBG  { dia::ukernel::LogLevel::Debug };

constexpr dia::ukernel::LogLevel TR_LEVEL_VRB1 { TR_LEVEL_DBG1 };
constexpr dia::ukernel::LogLevel TR_LEVEL_VRB2 { TR_LEVEL_DBG2 };
constexpr dia::ukernel::LogLevel TR_LEVEL_VRB3 { TR_LEVEL_DBG3 };
constexpr dia::ukernel::LogLevel TR_LEVEL_VRB4 { TR_LEVEL_DBG4 };
constexpr dia::ukernel::LogLevel TR_LEVEL_VRB5 { TR_LEVEL_DBG5 };
constexpr dia::ukernel::LogLevel TR_LEVEL_VRB  { TR_LEVEL_DBG };

#endif // DIA_UCORE_LOG_LEVEL_H_INCLUDED
