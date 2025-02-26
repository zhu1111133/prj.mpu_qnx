//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file dlt_msg_hdr.h
/// @brief Hard code configuration and type for dlt message
//==============================================================================

#ifndef BOSCH_VRTE_LOG_DLT_DLT_MSG_HDR_H_
#define BOSCH_VRTE_LOG_DLT_DLT_MSG_HDR_H_

#include <dlt/dlt_common.h>
#include <dlt/dlt_user_shared.h>
#include <dlt/dlt_user_shared_cfg.h>

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

/**
 * This is the message content to for registering an application.
 */
typedef struct {
    DltUserHeader header;
    DltUserControlMsgRegisterApplication regAppMsg;
} DLT_PACKED RegisterAppMsg;

/**
 * This is the message content to for unregistering an application.
 */
typedef struct {
    DltUserHeader header;
    DltUserControlMsgUnregisterApplication unregAppMsg;
} DLT_PACKED UnregisterAppMsg;

/**
 * This is the message content to for registering a context.
 */
typedef struct {
    DltUserHeader header;
    DltUserControlMsgRegisterContext regCtxMsg;
} DLT_PACKED RegisterCtxMsg;

/**
 * This is the message content to for unregistering an application.
 */
typedef struct {
    DltUserHeader header;
    DltUserControlMsgUnregisterContext unregCtxMsg;
} DLT_PACKED UnregisterCtxMsg;

/**
 * This is the message content to for sending Log Level Trace Status.
 */
typedef struct {
    DltUserHeader header;
    DltUserControlMsgAppLogLevelTraceStatus lltsMsg;
} DLT_PACKED LltsMsg;

/**
 * This is the message content to for sending Log Message.
 */
typedef struct {
    DltUserHeader usrHeader;
    DltStandardHeader stdHeader;
    DltStandardHeaderExtra exStdHeader;
    DltExtendedHeader exHeader;
} DLT_PACKED LogsMsg;

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_DLT_DLT_MSG_HDR_H_
