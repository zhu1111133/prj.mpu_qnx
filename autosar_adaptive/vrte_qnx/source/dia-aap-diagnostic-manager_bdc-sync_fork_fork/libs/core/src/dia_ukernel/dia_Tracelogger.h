/*!
 * \file
 *
 * \brief
 *
 * \details
 * This module contains macros for usage of the tracelogger functionality of QNX.
 * To generate User-Events while running the DiagnosticManager you have to activate the
 * define DIA_DEBUG_TRACELOGGING.
 *
 * Example for perfom tracelogger on startup DiagnosticManager (DM):
 *
 * 1) open two Putty sessions for QNX virtual machine or real target
 * 2) take care that the DM is not running:
 *    perform in one Putty shell > pidin | grep rb-dm
 *    2.1) if the command shows some threads of rb-dm then
 *         perform > slay rb-dm
 *         and check with the pidin command above if the DM is no more running
 * 3) prepare starting the Diagnostic Manager with the shell script
 *    ./2_start_rb-dm.sh
 *    Hint: This script will be copies into /root if you start copy_qnx_scripts_to_target.bat.
 *          The content of the script is the following:
 *
 *          export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/dia-diagnostic-manager/lib
 *          cd /opt/vrte/dia-diagnostic-manager/bin
 *          ./rb-dm
 *
 * 4) prepare starting the tracelogger in your 2nd Putty shell:
 *      tracelogger -s 10 -F1 -F2 -F5 -F6 -F7 -F11 -f /opt/vrte/persistent/log.kev
 *      Hint:
 *         '-s 10' means that the logging will be performed for 10 seconds
 *         '-F1 ... -F11' filters some standard events. This makes it easier to find your User Events later in the Momentics Timeline
 *         '-f /opt/vrte/persistent/log.kev' specifies the path where the log.kev file will be written to
 *
 *      Examples:
 *      log only Contex-Switches:
 *      tracelogger -s 10 -F1 -F2 -F5 -F6 -F7 -f /opt/vrte/persistent/log.kev
 *
 *
 * 5) Start tracelogger in the 2nd Putty session and immediately start the DM in the 1st Putty shell
 * 6) When DM is running and tracelogger returns after 10 seconds you will find the log.kev in '/opt/vrte/persistent/'
 * 7) Copy log.kev i.E. via WinSCP to your PC and import it into your Momentics workspace. Then you can start with analysis.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 *             (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_TRACE_LOGGER_H_INCLUDED
#define DIA_UCORE_TRACE_LOGGER_H_INCLUDED

// set the following define for debugging startup sequence via tracelogger functionality of QNX
#undef DIA_DEBUG_TRACELOGGING

#if defined ( __QNXNTO__ ) && defined ( DIA_DEBUG_TRACELOGGING )
#include <sys/trace.h>
#endif
constexpr uint32_t DIA_TRC_QNX_EVENT_STARTUP_DM_BEGIN    = 1U;
constexpr uint32_t DIA_TRC_QNX_EVENT_STARTUP_DM_FINISHED = 2U;
constexpr uint32_t DIA_TRC_QNX_EVENT_NOTICE              = 2U;

constexpr uint32_t DIA_TRC_QNX_EVENT_HANDLE_RXMSGCOMPLETE       = 3U;
constexpr uint32_t DIA_TRC_QNX_EVENT_DIAGACKTXCONF              = 4U;
constexpr uint32_t DIA_TRC_QNX_EVENT_SENDMSG                    = 5U;
constexpr uint32_t DIA_TRC_QNX_EVENT_RXINDICATION               = 6U;
constexpr uint32_t DIA_TRC_QNX_EVENT_STOPWATCHELAPSED           = 7U;
constexpr uint32_t DIA_TRC_QNX_EVENT_PROCESSREQUEST             = 8U;
constexpr uint32_t DIA_TRC_QNX_EVENT_PROCESSGENERATEDCODE_START = 9U;
constexpr uint32_t DIA_TRC_QNX_EVENT_PROCESSGENERATEDCODE_END   = 10U;

#if defined ( __QNXNTO__ ) && defined ( DIA_DEBUG_TRACELOGGING )
#define DIA_TRC_QNX_EVENT( eventId, text )   TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, eventId, text )
#else
#define DIA_TRC_QNX_EVENT( eventId, text )   do {} while( false )
#endif

#endif // DIA_UCORE_TRACE_LOGGER_H_INCLUDED
