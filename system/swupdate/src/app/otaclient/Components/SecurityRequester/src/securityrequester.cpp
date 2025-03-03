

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

/// @file         src/app/otaclient/Components/SecurityRequester/src/securityrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>
#include <iomanip>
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
namespace otaclient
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
    registerEventCallback(MsgId::kSecurityCheck,
                          std::bind(&SecurityRequester::funcSecurityCheckReq, this, std::placeholders::_1));

    registerEventCallback(MsgId::kSecurityLifeCycle,
                          std::bind(&SecurityRequester::funcSecurityLifeCycleReq, this, std::placeholders::_1));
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
    unregisterService();
}

void SecurityRequester::funcSecurityCheckReq(Message& msg)
{
    STUB;
    std::ignore = msg;
    bool hasError{true};
    bool needCheck{true};
    m_hash = "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF";

    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecurityCheckReq* const reqMsg = dynamic_cast<SecurityCheckReq*>(&msg);
    if (reqMsg != nullptr) {
        if (checkProxyReady()) {
            needCheck = OtaPersistence::getSecurityCheckSwitchFlag(m_paraRef.persistence, true);
            if (!needCheck) {
                ara::core::Future<OutputGetLifecycle> future = m_araproxy->GetLifecycle();
                if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
                    Log_Info(m_paraRef.log) << "GetLifecycle timeout, life cycle is not SERIES";
                }
                else {
                    const ara::core::Result<OutputGetLifecycle, ara::core::ErrorCode> result = future.GetResult();
                    if (result.HasValue()) {
                        const OutputGetLifecycle& out = result.Value();
                        if (LifecycleState::RB_LIFECYCLE_STATE_SERIES == out.current_lifecycle_state) {
                            Log_Info(m_paraRef.log) << "Lifecycle is SERIES";
                            needCheck = true;
                        }
                        else {
                            Log_Debug(m_paraRef.log) << "Lifecycle is not SERIES";
                        }
                    }
                    else {
                        Log_Debug(m_paraRef.log) << "Result has no value, life cycle is not SERIES";
                    }
                }
            }
            if (needCheck) {
                if (reqMsg->sigVec().empty()) {
                    Log_Warn(m_paraRef.log) << "sigVec is empty";
                }
                else {
                    Vector<UInt8> hash_vec{};

                    Log_Info(m_paraRef.log) << "Use ServiceInterface GetHash():" << reqMsg->packagePath();
                    {
                        gethashrequest hashrequest{
                            hashalgorithm::SHA_256,
                            reqMsg->packagePath()};

                        ara::core::Future<OutputGetHash> future = m_araproxy->GetHash(std::move(hashrequest));
                        if (future.wait_for(std::chrono::seconds(20 * 60)) == ara::core::future_status::kTimeout) {
                            Log_Warn(m_paraRef.log) << "GetHash timeout(20 minutes)";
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
                                    Log_Info(m_paraRef.log) << "Hash:" << ss.str();
                                    m_hash = ss.str();
                                    hasError = false;
                                }
                                else {
                                    Log_Info(m_paraRef.log) << "crypresult not SUCCESS";
                                }
                            }
                            else {
                                Log_Info(m_paraRef.log) << "GetHash has no value";
                            }
                        }
                    }
                    Log_Info(m_paraRef.log) << "Use ServiceInterface RsaVerify().";
                    {
                        if (!hasError) {
                            rsaverifyrequest rsarequest{
                                rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                                rsaalrorithm::RSA_3072,
                                hash_vec,
                                reqMsg->sigVec()};

                            /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
                            ara::core::Future<OutputRsaVerify> future = m_araproxy->RsaVerify(std::move(rsarequest));
                            if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
                                Log_Warn(m_paraRef.log) << "Verify timeout";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(false, reqMsg->getType(), m_hash));
                                return;
                            }
                            else {
                                const ara::core::Result<OutputRsaVerify, ara::core::ErrorCode> result = future.GetResult();
                                if (result.HasValue()) {
                                    const OutputRsaVerify& out = result.Value();
                                    if (out.rsa_ver_result == crypresult::SUCCESS) {
                                        Log_Info(m_paraRef.log) << "Verify Success";
                                        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(true, reqMsg->getType(), m_hash));
                                        return;
                                    }
                                }
                                else {
                                    Log_Info(m_paraRef.log) << "RsaVerify has no value";
                                }
                            }
                        }
                    }
                }
            }
            else {
                Log_Info(m_paraRef.log) << "Only for debug, skip verify , Verify Success";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(true, reqMsg->getType(), m_hash));
                return;
            }
        }
    }
    Log_Warn(m_paraRef.log) << "Verify Failed";
    if (reqMsg != nullptr) {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(false, reqMsg->getType(), m_hash));
    }
}

void SecurityRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        const ara::com::InstanceIdentifier instanceID("1");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        const auto handles_result = com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy::FindService(instanceID);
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

void SecurityRequester::funcSecurityLifeCycleReq(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecurityLifeCycleReq* const reqMsg = dynamic_cast<SecurityLifeCycleReq*>(&msg);

    if (reqMsg != nullptr) {
        if (checkProxyReady()) {
            Log_Info(m_paraRef.log) << "Use ServiceInterface GetLifecycle():";
            /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
            ara::core::Future<OutputGetLifecycle> future = m_araproxy->GetLifecycle();
            if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
                Log_Info(m_paraRef.log) << "GetLifecycle timeout, life cycle is not SERIES";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(false));
                return;
            }
            const ara::core::Result<OutputGetLifecycle, ara::core::ErrorCode> result = future.GetResult();
            if (result.HasValue()) {
                const OutputGetLifecycle& out = result.Value();
                if (LifecycleState::RB_LIFECYCLE_STATE_SERIES == out.current_lifecycle_state) {
                    Log_Info(m_paraRef.log) << "Lifecycle is SERIES ";
                    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(true));
                }
                else {
                    Log_Debug(m_paraRef.log) << "Lifecycle is not SERIES ";
                    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(false));
                }
            }
            else {
                Log_Debug(m_paraRef.log) << "Result has no value, life cycle is not SERIES";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(false));
            }
        }
        else {
            Log_Info(m_paraRef.log) << "ara_proxy is null, life cycle is not SERIES";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(false));
        }
    }
    else {
        Log_Info(m_paraRef.log) << "Only for debug, skip verify , Verify Success";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityLifeCycleRes>(false));
    }
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
