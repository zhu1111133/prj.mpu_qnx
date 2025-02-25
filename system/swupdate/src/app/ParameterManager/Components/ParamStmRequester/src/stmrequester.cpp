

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
namespace param
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

StmRequester::StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "StmRequester")
    , RequesterBase(paraRef.log, ota_const::STM_PARAMETER_REQUEST_PROXY_NAME)
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create StmRequester";
    registerEventCallback(MsgId::kStmParamCheckFinish, std::bind(&StmRequester::notifyParamCheckFinish, this, std::placeholders::_1));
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
        // TODO
        auto handles_result = ara::sm::proxy::TriggerIn_Parameter_Update_ResultProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const Lock lock(m_mutex);
                if (m_araproxy == nullptr) {
                    // TODO
                    m_araproxy = std::make_shared<ara::sm::proxy::TriggerIn_Parameter_Update_ResultProxy>(handles[0]);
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
void StmRequester::notifyParamCheckFinish(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const StmParamCheckFinishInd* const rmsg = dynamic_cast<StmParamCheckFinishInd*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not StmParamCheckFinishInd message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for StmParamCheckFinishInd";
        return;
    }

    Log_Info(m_paraRef.log) << "Use ServiceInterface notifyParameterUpdateResult()";
    m_araproxy->notifyParameterUpdateResult(static_cast<ara::sm::PARAMETER_UPDATE_RESULT>(rmsg->getResult()));
    Log_Info(m_paraRef.log) << "success notifyParameterUpdateResult result " << rmsg->getResult();
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
