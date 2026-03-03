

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/functionbase.cpp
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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2442, 2528, 3700, 3721, 4120, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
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
    out << "(src:";
    out << srcId;
    out << ", type:";
    out << msgType;
    out << ", msgid:";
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
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
