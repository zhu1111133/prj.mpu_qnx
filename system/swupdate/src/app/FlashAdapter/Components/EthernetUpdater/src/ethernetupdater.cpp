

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

/// @file         src/app/FlashAdapter/Components/EthernetUpdater/ethernetupdater.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ethernetupdater.hpp"
#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "messageid.hpp"
#include "message_fun.hpp"
#include "message_eth.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

void EthernetUpdater::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}
void EthernetUpdater::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}
EthernetUpdater::EthernetUpdater(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "EthUpdater"}
    , m_paraRef{paraRef}
    , m_startTime{std::chrono::steady_clock::now()}
{
    Log_Debug(m_paraRef.log) << "create EthernetUpdater";
    registerEventCallback(MsgId::kFuncEthEfuseStsReadReq, std::bind(&EthernetUpdater::fmEthEfuseStsReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncEthEfuseStsReadRes, std::bind(&EthernetUpdater::fmEthEfuseStsRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStartUpdating, std::bind(&EthernetUpdater::fmProcessSwPackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStartActivating, std::bind(&EthernetUpdater::fmStartActivating, this, std::placeholders::_1));
    registerEventCallback(MsgId::kEthFWResultRead, std::bind(&EthernetUpdater::funcResultReadRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kEthFWStartUpdate, std::bind(&EthernetUpdater::funcSwitchFwUpdateRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncCancelAsRevert, std::bind(&EthernetUpdater::fmStartReverting, this, std::placeholders::_1));
}

void EthernetUpdater::setEthUpdateType(EthUpdateType type)
{
    m_ethUpdateType = type;
}

EthUpdateType EthernetUpdater::getEthUpdateType() const
{
    return m_ethUpdateType;
}

void EthernetUpdater::fmEthEfuseStsReq(const Message& msg)
{
    Log_Debug(m_paraRef.log) << "EthernetUpdater::fmEthEfuseStsReq";

    getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFuseStatusReadReq>());
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
void EthernetUpdater::getEthEfuseSts(Bool& efuseResult, EfuseStatus& efuseSts) const
{
    efuseResult = m_efuseStsResult;
    efuseSts = m_efuseSts;
}

void EthernetUpdater::setEthEfuseSts(Bool efuseResult, EfuseStatus efuseSts)
{
    m_efuseStsResult = efuseResult;
    m_efuseSts = efuseSts;
}

void EthernetUpdater::fmEthEfuseStsRes(Message& msg)
{
    STUB;
    Log_Debug(m_paraRef.log) << "fmEthEfuseStsRes";
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFuseStatusReadRes* const ethFuseStatusReadRes = dynamic_cast<EthFuseStatusReadRes*>(&msg);
    if (nullptr != ethFuseStatusReadRes) {
        const auto status = ethFuseStatusReadRes->getEfuseStatus();
        const auto result = ethFuseStatusReadRes->getEfuseResult();
        if (result) {
            setEthEfuseSts(result, status);
        }
        else {
            Log_Error(m_paraRef.log) << "eth efuse status get failed!";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "ethFuseStatusReadRes is null!";
    }
}

void EthernetUpdater::fmProcessSwPackage(Message& msg)
{
    Log_Debug(m_paraRef.log) << "EthernetUpdater::fmProcessSwPackage";
    m_startTime = std::chrono::steady_clock::now();
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncStartUpdatingReq* const funcStartUpdatingReq = dynamic_cast<FuncStartUpdatingReq*>(&msg);

    if (nullptr != funcStartUpdatingReq) {
        Vector<Map<String, String>> vMapPkgPath{};
        if (funcStartUpdatingReq->getPkgPath(vMapPkgPath)) {
            setEthUpdateType(EthUpdateType::ETH_UPDATE_NORMAL);
            // get efuse result and status
            Bool result{false};
            EfuseStatus status{EfuseStatusDef::NONE_EFUSE};
            getEthEfuseSts(result, status);
            if (!result) {
                Log_Error(m_paraRef.log) << "eth efuse status get failed, upgrade failed!";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(ArtifactType::Ethnet, FuncStartUpdatingRes::Result::Failed));
                return;
            }

            // get correct pkg path to vector
            Vector<String> vPkgPath{};
            for (auto& item : vMapPkgPath) {
                String strStatus{};
                if (m_mapEfuseSts2Value.count(status) != 0UL) {
                    strStatus = m_mapEfuseSts2Value[status];
                }
                if (item.count(strStatus) != 0UL) {
                    std::ignore = vPkgPath.emplace_back(item[strStatus]);
                }
            }
            for (auto& item : vPkgPath) {
                Log_Debug(m_paraRef.log) << "EthernetUpdater: update pkg : " << item;
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWStartUpdateReq>(item));

                std::this_thread::sleep_for(std::chrono::seconds(5));
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWResultReadReq>());
            }
        }
    }
    else {
        Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq: FuncStartUpdatingReq is null";
    }
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
void EthernetUpdater::fmStartActivating(const Message& msg)
{
    std::ignore = msg;
    // for mcu this function is not necessary
}

void EthernetUpdater::fmStartReverting(Message& msg)
{
    Log_Debug(m_paraRef.log) << "EthernetUpdater::fmStartReverting";
    m_startTime = std::chrono::steady_clock::now();
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertReq* const funcRevertReq = dynamic_cast<FuncCancelAsRevertReq*>(&msg);

    if (nullptr != funcRevertReq) {
        Vector<Map<String, String>> vMapPkgPath{};
        if (funcRevertReq->getPkgPath(vMapPkgPath)) {
            setEthUpdateType(EthUpdateType::ETH_UPDATE_REVERT);
            // get efuse result and status
            Bool result{false};
            EfuseStatus status{EfuseStatusDef::NONE_EFUSE};
            getEthEfuseSts(result, status);
            if (!result) {
                Log_Error(m_paraRef.log) << "eth efuse status get failed, upgrade failed!";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(ArtifactType::Ethnet, FuncCancelAsRevertRes::Result::Failed));
                return;
            }

            // get correct pkg path to vector
            Vector<String> vPkgPath{};
            for (auto& item : vMapPkgPath) {
                String strStatus{};
                if (m_mapEfuseSts2Value.count(status) != 0UL) {
                    strStatus = m_mapEfuseSts2Value[status];
                }
                if (item.count(strStatus) != 0UL) {
                    std::ignore = vPkgPath.emplace_back(item[strStatus]);
                }
            }
            for (auto& item : vPkgPath) {
                Log_Debug(m_paraRef.log) << "EthernetUpdater: update pkg : " << item;
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWStartUpdateReq>(item));

                std::this_thread::sleep_for(std::chrono::seconds(5));
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWResultReadReq>());
            }
        }
    }
    else {
        Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq: FuncCancelAsRevertReq is null";
    }
}

void EthernetUpdater::funcSwitchFwUpdateRes(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFWStartUpdateRes* const ethFwStartUpdateRes = dynamic_cast<EthFWStartUpdateRes*>(&msg);
    if (nullptr != ethFwStartUpdateRes) {
        if (not ethFwStartUpdateRes->getResult()) {
            // call update interface error
            Log_Error(m_paraRef.log) << "Update Failed";
            m_updateCode.store(EthFWResultReadRes::UpdateCode::GENERIC_ERROR);
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(ArtifactType::Ethnet, FuncStartUpdatingRes::Result::Failed));
        }
    }
}

void EthernetUpdater::funcResultReadRes(Message& msg)
{
    STUB;
    const EthUpdateType updateType = getEthUpdateType();
    // check update/revert timeout or not - 5 minutes
    const std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
    const std::chrono::minutes duration = std::chrono::duration_cast<std::chrono::minutes>(currentTime - m_startTime);
    if (duration.count() > 5) {
        if (updateType == EthUpdateType::ETH_UPDATE_NORMAL) {
            Log_Error(m_paraRef.log) << "ethernet update timeout!";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(ArtifactType::Ethnet, FuncStartUpdatingRes::Result::Failed));
        }
        else {
            Log_Error(m_paraRef.log) << "ethernet revert timeout!";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(ArtifactType::Ethnet, FuncCancelAsRevertRes::Result::Failed));
        }
        return;
    }

    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const EthFWResultReadRes* const ethFwResultReadRes = dynamic_cast<EthFWResultReadRes*>(&msg);
    if (nullptr != ethFwResultReadRes) {
        Log_Debug(m_paraRef.log) << "getCode: " << static_cast<UInt32>(ethFwResultReadRes->getCode());
        Log_Debug(m_paraRef.log) << "getProgress: " << static_cast<UInt32>(ethFwResultReadRes->getProgress());
        m_updateCode.store(ethFwResultReadRes->getCode());
        m_progress.store(ethFwResultReadRes->getProgress());

        if (updateType == EthUpdateType::ETH_UPDATE_NORMAL) {
            if (m_updateCode.load() == EthFWResultReadRes::UpdateCode::COMPLETE_WAIT_FOR_REBOOT) {
                Log_Info(m_paraRef.log) << "Update Success";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(ArtifactType::Ethnet, FuncStartUpdatingRes::Result::Success));
            }
            else if (m_updateCode.load() == EthFWResultReadRes::UpdateCode::IN_PROGRESS) {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWResultReadReq>());
            }
            else {
                Log_Error(m_paraRef.log) << "Update Failed";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(ArtifactType::Ethnet, FuncStartUpdatingRes::Result::Failed));
            }
        }
        else if (updateType == EthUpdateType::ETH_UPDATE_REVERT) {
            if (m_updateCode.load() == EthFWResultReadRes::UpdateCode::COMPLETE_WAIT_FOR_REBOOT) {
                Log_Info(m_paraRef.log) << "Revert Success";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(ArtifactType::Ethnet, FuncCancelAsRevertRes::Result::Success));
            }
            else if (m_updateCode.load() == EthFWResultReadRes::UpdateCode::IN_PROGRESS) {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                getEvent().sendEvent(msg.getSeqId(), EventId::EventEsmRequester, std::make_unique<EthFWResultReadReq>());
            }
            else {
                Log_Error(m_paraRef.log) << "Revert Failed";
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(ArtifactType::Ethnet, FuncCancelAsRevertRes::Result::Failed));
            }
        }
        else {
            Log_Error(m_paraRef.log) << "Unkow update type!";
        }
    }
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
