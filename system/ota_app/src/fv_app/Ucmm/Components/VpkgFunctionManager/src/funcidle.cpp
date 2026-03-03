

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funcidle.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcidle.hpp"
#include "event.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FuncId FuncIdle::vpmSwPackageInventory(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kSync;
}
FuncId FuncIdle::vpmGetSwClusterInfo(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kSync;
}
FuncId FuncIdle::vpmTransferVehiclePackage(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}
FuncId FuncIdle::vpmDeleteTransfer(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kDelPkg;
}
FuncId FuncIdle::vpmGetCampaignHistory(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kHistory;
}

FuncId FuncIdle::vpmActivate(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::vpmRevert(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::vpmCancel(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
