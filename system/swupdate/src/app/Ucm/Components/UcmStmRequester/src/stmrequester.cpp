

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/StmRequester/stmrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include <fstream>

#include "stmrequester.hpp"
#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "commonconst.hpp"
#include "message_stm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

StmRequester::StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "StmRequester")
    , RequesterBase(paraRef.log, ota_const::STM_UPDATE_REQUEST_PROXY_NAME)
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create StmRequester";
    registerEventCallback(MsgId::kStmRequestUpdateSession, std::bind(&StmRequester::requestUpdateSession, this, std::placeholders::_1));
    registerEventCallback(MsgId::kStmStopUpdateSession, std::bind(&StmRequester::stopUpdateSession, this, std::placeholders::_1));
}

void StmRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "lcm update requester provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "lcm update requester is not ready";
    }
}
void StmRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}

void StmRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        ara::com::InstanceIdentifier instanceID("1");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        auto handles_result = ara::sm::update_request::proxy::UpdateRequestProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                Lock lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<ara::sm::update_request::proxy::UpdateRequestProxy>(handles[0]);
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

void StmRequester::requestUpdateSession(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const StmRequestUpdateSessionReq* const rmsg = dynamic_cast<StmRequestUpdateSessionReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not StmRequestUpdateSessionReq message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for StmRequestUpdateSessionReq";
        return;
    }

    Log_Info(m_paraRef.log) << "Use ServiceInterface RequestUpdateSession()";
    ara::core::Future<ara::sm::update_request::OutputRequestUpdateSession> future = m_araproxy->RequestUpdateSession();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
        Log_Error(m_paraRef.log) << __func__ << " Timeout";
        return;
    }
    const ara::core::Result<ara::sm::update_request::OutputRequestUpdateSession, ara::core::ErrorCode> result = future.GetResult();
    if (!result.HasValue()) {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "RequestUpdateSession no value error: " << error;
    }
    else {
        const ara::sm::update_request::OutputRequestUpdateSession& out = result.Value();
        Log_Info(m_paraRef.log) << "RequestUpdateSession result: " << static_cast<UInt32>(out.stmerror);
    }
}

void StmRequester::stopUpdateSession(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const StmStopUpdateSessionReq* const rmsg = dynamic_cast<StmStopUpdateSessionReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not StmRequestUpdateSessionReq message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for StmStopUpdateSessionReq";
        return;
    }

    Log_Info(m_paraRef.log) << "Use ServiceInterface StopUpdateSession()";
    ara::core::Future<ara::sm::update_request::OutputStopUpdateSession> future = m_araproxy->StopUpdateSession();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
        Log_Error(m_paraRef.log) << __func__ << " Timeout";
        return;
    }
    const ara::core::Result<ara::sm::update_request::OutputStopUpdateSession, ara::core::ErrorCode> result = future.GetResult();
    if (!result.HasValue()) {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "StopUpdateSession no value error: " << error;
    }
    else {
        const ara::sm::update_request::OutputStopUpdateSession& out = result.Value();
        Log_Info(m_paraRef.log) << "StopUpdateSession result: " << static_cast<UInt32>(out.stmerror);
    }
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
