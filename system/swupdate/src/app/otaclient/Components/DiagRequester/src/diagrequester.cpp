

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

/// @file         src/app/otaclient/Components/DiagRequester/inc/diagrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "diagrequester.hpp"
#include "message_fun.hpp"
#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::SeqId;

DiagRequester::DiagRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "DiagRequester")
    , RequesterBase(paraRef.log, ota_const::DIAGDTC_PROXY_NAME)
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create DiagRequester";
    registerEventCallback(MsgId::kFuncClearDTC,
                          std::bind(&DiagRequester::clearDTC, this, std::placeholders::_1));
}
void DiagRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "diag dtc provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "diag dtc provider is not ready";
    }
}
void DiagRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}

void DiagRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        const ara::com::InstanceIdentifier instanceID("1");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        const auto handles_result = diag::clear::dtc::proxy::Svi_DiagClearDtcProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const Lock lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<diag::clear::dtc::proxy::Svi_DiagClearDtcProxy>(handles[0]);
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "proxy handles empty";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (1)";
        }
    }
    Log_Info(m_paraRef.log) << "End Init().";
}

void DiagRequester::clearDTC(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncClearDTCReq* const rmsg = dynamic_cast<FuncClearDTCReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncClearDTCReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    if (!checkProxyReady()) {
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
    ara::core::Future<diag::clear::dtc::OutputDiagClearDtc>
        future = m_araproxy->DiagClearDtc();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
        Log_Error(m_paraRef.log) << __func__ << " Timeout";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<diag::clear::dtc::OutputDiagClearDtc, ara::core::ErrorCode> result = future.GetResult();
    if (!result.HasValue()) {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "DiagClearDtc error: " << error;
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
        return;
    }
    const diag::clear::dtc::OutputDiagClearDtc& out = result.Value();

    Log_Info(m_paraRef.log) << "clear dtc resut: " << static_cast<Int32>(out.ret);

    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncClearDTCRes>());
}

void DiagRequester::sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(seqId, dstId, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId), code));
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
