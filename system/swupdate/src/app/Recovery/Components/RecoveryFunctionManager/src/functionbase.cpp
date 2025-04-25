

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

#include <cxxabi.h>

#include "event.hpp"
#include "message.hpp"
#include "message_web.hpp"
#include "messageinfo.hpp"
#include "typeconvert.hpp"
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

FuncId FunctionBase::getFuncId() const
{
    return m_funcId;
}
Event& FunctionBase::getEvent() const
{
    return m_event;
}
FunctionBase::FunctionBase(ComponentParameterRef& paraRef, FuncId funcId, Event& event)
    : m_paraRef{paraRef}
    , m_funcId{funcId}
    , m_event{event}
{
}
FuncId FunctionBase::Error(Message& msg) const
{
    const auto msgType = msg.getMsgType();
    const auto seqId = msg.getSeqId();
    const auto srcId = msg.getSrcId();
    const auto msgId = msg.getMsgId();

    //    char* className;
    //
    //    className = abi::__cxa_demangle(typeid(msg).name(), NULL, NULL, &status);

    std::ostringstream out;
    out << "(src:";
    out << srcId;
    out << ", type:";
    out << msgType;
    out << ", msgid:";
    out << msgId;
    out << ", seqId:" << static_cast<std::uint16_t>(seqId) << ")";

    Log_Error(m_paraRef.log) << out.str();

    if (srcId != EventId::EventFunctionManager && msgType == MsgType::kPrcReq) {
        m_event.sendEvent(seqId,
                          srcId,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                    ErrorCode::OperationNotPermitted));
    }
    return FuncId::kError;
}

void FunctionBase::notifyProgress()
{
    Log_Error(m_paraRef.log) << "notifyProgress";

    WebGetResultInd::WebGetResultDef webResult = upgradeResultType2WebResult(m_paraRef.dataMgr->getUpgradeResult());
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getErrorCode();
    UInt32 progress = m_paraRef.dataMgr->getProgress();

    getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventWebProvider, std::make_unique<WebGetResultInd>(webResult, detailInfo, errorCode, progress));
}
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
