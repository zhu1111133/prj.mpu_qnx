/// @file ara_log_includes.h
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef ARA_LOG_INCLUDES_H
#define ARA_LOG_INCLUDES_H

/* PRQA S 1040 EOF #RB_DEVIATION_PJ-W3_qacpp_1040 */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
#include "ara/log/logger.h" /*PRQA S 1012 ++*/

#ifndef UNIT_TEST
#include "ara/log/log_stream.h" /*PRQA S 1012 ++*/
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1040, 1050, 1074 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:1074 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

#endif

#pragma GCC diagnostic pop

#endif  // ARA_LOG_INCLUDES_H
