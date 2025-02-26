//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef WATCHDOG_HPP_INCLUDED
#define WATCHDOG_HPP_INCLUDED

#ifndef __QNXNTO__
#    include <linux/watchdog.h>
#else
// Options for watchdog device interaction with ioctl.
// For QNX, these constants are not defined in a dedicated header file so we need to define them manually.
// For Linux, these constants are defined in linux/watchdog.h - we use the same naming here.
// Note that there are slight differences in the datatype of these constants for QNX compared to linux.
constexpr char WATCHDOG_IOCTL_BASE{'W'};
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr std::int32_t WDIOS_ENABLECARD{0x0002};
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr std::int32_t WDIOS_DISABLECARD{0x0001};

/* RULECHECKER_comment(0,4, check_underlying_narrowing_conversion, "No narrowing conversion", false) */
/* RULECHECKER_comment(0,3, check_c_style_cast, "Use of POSIX header functionality", false) */
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETOPTIONS{
    _IOW(WATCHDOG_IOCTL_BASE, 4, int32_t)};

/* RULECHECKER_comment(0,4, check_underlying_narrowing_conversion, "No narrowing conversion", false) */
/* RULECHECKER_comment(0,3, check_c_style_cast, "Use of POSIX header functionality", false) */
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_KEEPALIVE{_IOR(WATCHDOG_IOCTL_BASE, 5, int32_t)};

/* RULECHECKER_comment(0,5, check_underlying_narrowing_conversion, "No narrowing conversion", false) */
/* RULECHECKER_comment(0,4, check_c_style_cast, "Use of POSIX header functionality", false) */
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_SETTIMEOUT{
    _IOWR(WATCHDOG_IOCTL_BASE, 6, int32_t)};

/* RULECHECKER_comment(0,5, check_underlying_narrowing_conversion, "No narrowing conversion", false) */
/* RULECHECKER_comment(0,4, check_c_style_cast, "Use of POSIX header functionality", false) */
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMEOUT{
    _IOR(WATCHDOG_IOCTL_BASE, 7, int32_t)};

/* RULECHECKER_comment(0,5, check_underlying_narrowing_conversion, "No narrowing conversion", false) */
/* RULECHECKER_comment(0,4, check_c_style_cast, "Use of POSIX header functionality", false) */
// coverity[autosar_cpp14_m3_4_1_violation] definition in header is intended to replicate the linux/watchdog.h
constexpr bosch::vrte::saf::watchdog::DeviceIf::IoctlRequestType WDIOC_GETTIMELEFT{
    _IOR(WATCHDOG_IOCTL_BASE, 10, int32_t)};
#endif

#endif