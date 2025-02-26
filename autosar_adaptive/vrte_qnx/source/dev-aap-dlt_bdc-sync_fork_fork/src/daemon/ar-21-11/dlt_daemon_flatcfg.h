//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     dlt_daemon_flatcfg.h
/// @brief    dlt-daemon flatcfg configuration
//=============================================================================

#ifndef DLT_DAEMON_FLATCFG_H_
#define DLT_DAEMON_FLATCFG_H_

struct DltDaemonLocal;

/// @brief Update daemon_local with flatcfg settings
/// @details
/// Reads the flatcfg LOG .bin file using the log-cfg-adaptor
/// and configures dlt-daemon
///
/// @param[in] daemon_local  Local Configuration to update
/// @return    error or 0
int option_flatcfg(DltDaemonLocal *daemon_local);

#endif  // DLT_DAEMON_FLATCFG_H_
