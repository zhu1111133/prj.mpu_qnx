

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

/// @file         src/app/ParameterManager/Components/SecurityRequester/src/securityrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>
#include <iomanip>  // For std::setw and std::setfill
#include "securityrequester.hpp"
#include "messageid.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventinfo.hpp"
#include "message_security.hpp"
#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::EventId;
using com::bosch::wave3::sec_manager::OutputGetHash;
using com::bosch::wave3::sec_manager::OutputGetLifecycle;
using com::bosch::wave3::sec_manager::OutputRsaVerify;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

SecurityRequester::SecurityRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "SecurityReq")
    , RequesterBase(paraRef.log, ota_const::SECURITY_PROXY_NAME)
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create SecurityRequester";

    registerEventCallback(MsgId::kSecurityHashCal,
                          std::bind(&SecurityRequester::funcSecurityHashCalReq, this, std::placeholders::_1));
}
void SecurityRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "Security provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "Security provider is not ready";
    }
}
void SecurityRequester::stop()
{
    Log_Debug(m_paraRef.log) << "SecurityRequester stop";
    EventService::stop();
}

void SecurityRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        ara::com::InstanceIdentifier instanceID("1");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        auto handles_result = com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const std::lock_guard<std::mutex> lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy>(handles[0]);
                }
                else {
                    Log_Debug(m_paraRef.log) << "proxy already set ";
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
void SecurityRequester::funcSecurityHashCalReq(Message& msg)
{
    STUB;
    std::ignore = msg;

    String hashValue{};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecHashValueGetReq* const reqMsg = dynamic_cast<SecHashValueGetReq*>(&msg);
    if (reqMsg != nullptr) {
        if (checkProxyReady()) {
            if (reqMsg->getPackagePath().empty()) {
                Log_Warn(m_paraRef.log) << "path is empty";
            }
            else {
                Vector<UInt8> hash_vec{};

                Log_Info(m_paraRef.log) << "Use ServiceInterface GetHash():" << reqMsg->getPackagePath();
                {
                    gethashrequest hashrequest{
                        hashalgorithm::SHA_256,
                        reqMsg->getPackagePath()};

                    ara::core::Future<OutputGetHash> future = m_araproxy->GetHash(std::move(hashrequest));
                    if (future.wait_for(std::chrono::seconds(1 * 60)) == ara::core::future_status::kTimeout) {
                        Log_Warn(m_paraRef.log) << "GetHash timeout(1 minutes)";
                    }
                    else {
                        const ara::core::Result<OutputGetHash, ara::core::ErrorCode> result = future.GetResult();
                        if (result.HasValue()) {
                            const OutputGetHash& out = result.Value();

                            if (out.hash_result.result == crypresult::SUCCESS) {
                                hash_vec = out.hash_result.hash_str;
                                std::stringstream ss;
                                for (auto& item : hash_vec) {
                                    ss << std::setw(2) << std::setfill('0') << std::hex << static_cast<UInt32>(item);
                                }
                                /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
                                hashValue = ss.str();
                                Log_Info(m_paraRef.log) << "Hash:" << ss.str();
                            }
                        }
                    }
                }
            }
        }
    }
    if (reqMsg != nullptr) {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<SecHashValueGetRes>(hashValue, reqMsg->getPackagePath()));
    }
}
}  // namespace param
}  // namespace bsw
}  // namespace bosch
