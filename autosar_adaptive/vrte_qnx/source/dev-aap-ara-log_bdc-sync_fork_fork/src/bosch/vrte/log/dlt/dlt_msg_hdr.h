//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021-2024 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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

#include <dlt/dlt.h>
#include <dlt/dlt_user_shared.h>
#include <dlt/dlt_user_shared_cfg.h>

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

// This is the message content for registering an application.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct RegisterAppMsg {
    DltUserHeader header;
    DltUserControlMsgRegisterApplication regAppMsg;
};


// This is the message content for unregistering an application.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct UnregisterAppMsg {
    DltUserHeader header;
    DltUserControlMsgUnregisterApplication unregAppMsg;
};


// This is the message content for registering a context.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct RegisterCtxMsg {
    DltUserHeader header;
    DltUserControlMsgRegisterContext regCtxMsg;
};


// This is the message content for unregistering a context.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct UnregisterCtxMsg {
    DltUserHeader header;
    DltUserControlMsgUnregisterContext unregCtxMsg;
};


// This is the message content for sending Log Level & Trace Status info.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct LltsMsg {
    DltUserHeader header;
    DltUserControlMsgAppLogLevelTraceStatus lltsMsg;
};


// This is the message content for sending a framed DLT Log Message.
// clang-format off
// RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
struct LogsMsg {
    DltUserHeader usrHeader;
    DltStandardHeader stdHeader;
    DltStandardHeaderExtra exStdHeader;
    DltExtendedHeader exHeader;
};

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_DLT_DLT_MSG_HDR_H_
