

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/funcidle.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcidle.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;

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
FuncId FuncIdle::ucmTransferStart(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::ucmGetUpgradeResult(const Message& msg) const
{
    std::ignore = msg;
    // OtaPersistence::UCM_State state = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kIdle);
    // static Map<OtaPersistence::UCM_State, swupdate::com::UpgradeResultType> ucmStateMap{
    //     {OtaPersistence::UCM_State::kIdle, swupdate::com::UpgradeResultType::kIdle},
    //     {OtaPersistence::UCM_State::kInstallSuccessed, swupdate::com::UpgradeResultType::kInstallSucceed},
    //     {OtaPersistence::UCM_State::kInstallFailed, swupdate::com::UpgradeResultType::kInstallFailed},
    //     {OtaPersistence::UCM_State::kActivated, swupdate::com::UpgradeResultType::kActivateSucceed},
    // };

    // if (ucmStateMap.count(state) != 0) {
    //     m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(ucmStateMap[state]));
    // }
    // else {
    //     m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(swupdate::com::UpgradeResultType::kInvalid));
    //     Log_Error(m_paraRef.log) << "this state is not define: " << Int32(state);
    // }
    return getFuncId();
}

FuncId FuncIdle::ucmActivate(const Message& msg)
{
    // TODO: OtaPersistence::getUcmState if wait for activation, then go on, or return error
    std::ignore = msg;

    return FuncId::kCampaign;
}

FuncId FuncIdle::ucmFinish(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::ucmRevert(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::ucmRollBack(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
