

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

/// @file         src/app/FlashAdapter/Components/EsmRequester/esmrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "esmrequester.hpp"
#include "event.hpp"
#include "message_eth.hpp"
#include "fileUtility.hpp"
#include "commonconst.hpp"

namespace
{
inline std::string toString(const FwUpdateState& fwUpdateState)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static bosch::bsw::Map<FwUpdateCode, bosch::bsw::String> strCodeMap =
        {
            {FwUpdateCode::NORMAL, "NORMAL"},
            {FwUpdateCode::IN_PROGRESS, "IN_PROGRESS"},
            {FwUpdateCode::COMPLETE_WAIT_FOR_REBOOT, "COMPLETE_WAIT_FOR_REBOOT"},
            {FwUpdateCode::FW_FILE_NOT_FOUND, "FW_FILE_NOT_FOUND"},
            {FwUpdateCode::FW_FILE_OPERATION_ERROR, "FW_FILE_OPERATION_ERROR"},
            {FwUpdateCode::FW_FILE_READ_ERROR, "FW_FILE_READ_ERROR"},
        };

    std::ostringstream out;
    out << strCodeMap[fwUpdateState.state] << " ";
    out << static_cast<std::uint32_t>(fwUpdateState.percent) << "%";
    return out.str();
}
}  // namespace
namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;
using swupdate::app::EventService;
using swupdate::com::ErrorCode;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;

EsmRequester::EsmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "EsmRequester"}
    , RequesterBase{paraRef.log, ota_const::ESM_PROXY_NAME}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create EsmRequester";
    registerEventCallback(MsgId::kEthFWStartUpdate, std::bind(&EsmRequester::funcSwitchFwUpdateReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kEthFWResultRead, std::bind(&EsmRequester::funcResultReadReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncEthEfuseStsReadReq, std::bind(&EsmRequester::funcFuseStsReadReq, this, std::placeholders::_1));
}
void EsmRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "esm provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "esm is not ready";
    }
}
void EsmRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}
void EsmRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        const ara::com::InstanceIdentifier instanceID("1");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        const auto handles_result = com::bosch::wave3::esm::proxy::EsmInterfaceProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const std::lock_guard<std::mutex> lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>(handles[0]);

                    if (m_araproxy) {
                        auto futureVersion = m_araproxy->GetEsmSwitchFwVersion();
                        if (result_type::kReady == futureVersion.wait_for(std::chrono::seconds(3))) {
                            const auto result = futureVersion.GetResult();
                            if (result) {
                                auto res = result.Value();
                                m_version = res.switchFwVer;
                                Log_Info(m_paraRef.log) << "GetEsmSwitchFwVersion: " << res.switchFwVer;
                            }
                            else {
                                Log_Error(m_paraRef.log) << "Can't GetEsmSwitchFwVersion";
                            }
                        }
                        else {
                            Log_Error(m_paraRef.log) << "Can't GetEsmSwitchFwVersion";
                        }

                        auto futureEfuseSts = m_araproxy->GetSwitchEfuseStatus();
                        if (result_type::kReady == futureEfuseSts.wait_for(std::chrono::seconds(3))) {
                            const auto result = futureEfuseSts.GetResult();
                            if (result) {
                                m_efuseStatusGetResult = true;
                                m_efuseStatus = result.Value().status;
                                InfoL << "Init(): GetSwitchEfuseStatus: " << static_cast<UInt32>(m_efuseStatus);
                            }
                            else {
                                Log_Error(m_paraRef.log) << "Can't GetSwitchEfuseStatus";
                            }
                        }
                        else {
                            Log_Error(m_paraRef.log) << "Can't GetSwitchEfuseStatus";
                        }
                    }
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

void EsmRequester::funcSwitchFwUpdateReq(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFWStartUpdateReq* const reqmsg = dynamic_cast<EthFWStartUpdateReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not EthFWStartUpdateReq message";

        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
        return;
    }

    if (nullptr == m_araproxy) {
        init();
        if (nullptr == m_araproxy) {
            Log_Error(m_paraRef.log) << "araproxy null";
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
            return;
        }
    }

    auto futureVersion = m_araproxy->GetEsmSwitchFwVersion();
    if (result_type::kReady == futureVersion.wait_for(std::chrono::seconds(3))) {
        const auto result = futureVersion.GetResult();
        if (result) {
            auto res = result.Value();
            m_version = res.switchFwVer;
            Log_Info(m_paraRef.log) << "GetEsmSwitchFwVersion: " << res.switchFwVer;
        }
        else {
            Log_Error(m_paraRef.log) << "Can't GetEsmSwitchFwVersion";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "Can't GetEsmSwitchFwVersion";
    }

    if (swupdate::utl::fileExists(reqmsg->getPackagePath())) {
        Log_Info(m_paraRef.log) << "Start SwitchFwUpdate :" << reqmsg->getPackagePath();
        /* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803 */
        m_araproxy->SwitchFwUpdate(reqmsg->getPackagePath());
        Log_Debug(m_paraRef.log) << "End SwitchFwUpdate :" << reqmsg->getPackagePath();
    }
    else {
        Log_Error(m_paraRef.log) << "File not exist: " << reqmsg->getPackagePath();
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::FW_FILE_NOT_FOUND, 0));
    }
}

void EsmRequester::funcResultReadReq(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFWResultReadReq* const reqmsg = dynamic_cast<EthFWResultReadReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not EthFWResultReadReq message";

        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
        return;
    }

    if (nullptr == m_araproxy) {
        init();
        if (nullptr == m_araproxy) {
            Log_Error(m_paraRef.log) << "araproxy null";
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
            return;
        }
    }

    auto futureUpdateState = m_araproxy->GetSwitchFwUpdateState();
    if (result_type::kReady == futureUpdateState.wait_for(std::chrono::seconds(3))) {
        const auto result = futureUpdateState.GetResult();
        if (result) {
            auto res = result.Value();
            InfoL << "GetSwitchFwUpdateState: " << toString(res.updateState);
            /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFWResultReadRes>(static_cast<EthFWResultReadRes::UpdateCode>(res.updateState.state), res.updateState.percent));
        }
        else {
            Log_Error(m_paraRef.log) << "Can't GetSwitchFwUpdateState";
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "Can't GetSwitchFwUpdateState";
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFWResultReadRes>(EthFWResultReadRes::UpdateCode::GENERIC_ERROR, 0));
    }
}

void EsmRequester::funcFuseStsReadReq(Message& msg)
{
    if (m_efuseStatusGetResult) {
        Log_Warn(m_paraRef.log) << "GetSwitchEfuseStatus: " << static_cast<UInt32>(m_efuseStatus);
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFuseStatusReadRes>(static_cast<EfuseStatus>(m_efuseStatus), true));
        return;
    }
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFuseStatusReadReq* const reqmsg = dynamic_cast<EthFuseStatusReadReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not EthFuseStatusReadReq message";

        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFuseStatusReadRes>(EfuseStatus::NONE_EFUSE, false));
        return;
    }

    if (nullptr == m_araproxy) {
        init();
        if (nullptr == m_araproxy) {
            Log_Error(m_paraRef.log) << "araproxy null";
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFuseStatusReadRes>(EfuseStatus::NONE_EFUSE, false));
            return;
        }
    }

    auto futureEfuseSts = m_araproxy->GetSwitchEfuseStatus();
    if (result_type::kReady == futureEfuseSts.wait_for(std::chrono::seconds(3))) {
        const auto result = futureEfuseSts.GetResult();
        if (result) {
            const auto res = result.Value();
            InfoL << "GetSwitchEfuseStatus: " << static_cast<UInt32>(res.status);
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFuseStatusReadRes>(static_cast<EfuseStatus>(res.status), true));
        }
        else {
            Log_Error(m_paraRef.log) << "Can't GetSwitchEfuseStatus";
            getEvent().sendEvent(msg.getSeqId(),
                                 msg.getSrcId(),
                                 std::make_unique<EthFuseStatusReadRes>(EfuseStatus::NONE_EFUSE, false));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "Can't GetSwitchEfuseStatus";
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<EthFuseStatusReadRes>(EfuseStatus::NONE_EFUSE, false));
    }
}
}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
