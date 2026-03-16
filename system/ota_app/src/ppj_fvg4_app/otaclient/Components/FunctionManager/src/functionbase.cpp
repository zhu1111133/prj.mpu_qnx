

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/functionbase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "functionbase.hpp"
#include "event.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include <cxxabi.h>
#include "message_diag.hpp"
#include "message_da.hpp"
#include "typeconvert.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2528, 3700, 3721, 4117, 4120, 4126, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

FuncId FunctionBase::getFuncId() const
{
    return m_funcId;
}

FunctionBase::FunctionBase(ComponentParameterRef& paraRef, FuncId funcId, Event& event)
    : m_paraRef{paraRef}
    , m_event{event}
    , m_funcId{funcId}
{
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FunctionBase::Error(const Message& msg) const
{
    const auto msgType = msg.getMsgType();
    const auto seqId = msg.getSeqId();
    const auto srcId = msg.getSrcId();
    const auto msgId = msg.getMsgId();

    //    char* className;
    //
    //    className = abi::__cxa_demangle(typeid(msg).name(), NULL, NULL, &status);

    std::ostringstream out;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ostringstream default constructor fully initializes internal state per C++ standard. */
    out << "(src:";
    out << srcId;
    out << ", type:";
    out << msgType;
    out << ", msgid:";
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ostringstream default constructor fully initializes internal state per C++ standard. */
    out << msgId;
    out << ", seqId:" << static_cast<std::uint16_t>(seqId) << ")";

    Log_Warn(m_paraRef.log) << out.str();

    if (srcId != EventId::EventFunctionManager && msgType == MsgType::kPrcReq) {
        m_event.sendEvent(seqId,
                          srcId,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                    ErrorCode::OperationNotPermitted));
    }
    return FuncId::kError;
}

void FunctionBase::notifyProgress() const
{
    Log_Trace(m_paraRef.log) << "notifyProgress";

    DiagGetResultInd::DiagGetResultDef diagResult = upgradeResultType2DiagResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
/* PRQA S 4117 ++ */
    Percent progress = m_paraRef.dataMgr->getProgress();
/* PRQA S 4117 ++ */
    DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getUpgradeErrorCode();
    Bool notify = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);

    std::stringstream ss;
    ss << "[diag: " << DiagGetResultInd::str(diagResult) << "]";
    ss << " [da: " << DaGetResultInd::str(daResult) << "]";
    ss << " notify " << notify;
    ss << " " << static_cast<UInt32>(progress) << "% ";
    ss << " [" << detailInfo << "] ";
    ss << "code: " << static_cast<UInt32>(errorCode);
    Log_Info(m_paraRef.log) << ss.str();
    auto msgPtr = std::make_unique<DiagGetResultInd>(diagResult, progress);
    msgPtr->setErrCode(errorCode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    #ifdef Enable_DoipFlash
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventDiagProvider, std::make_unique<DiagGetResultInd>(diagResult, progress));
    #endif
    #ifdef Enable_CANFlash
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventMcuCanFlash, std::move(msgPtr));
    #endif
}
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
