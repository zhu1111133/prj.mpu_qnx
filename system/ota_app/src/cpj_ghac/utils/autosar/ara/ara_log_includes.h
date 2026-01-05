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
#endif

#pragma GCC diagnostic pop

#endif  // ARA_LOG_INCLUDES_H
