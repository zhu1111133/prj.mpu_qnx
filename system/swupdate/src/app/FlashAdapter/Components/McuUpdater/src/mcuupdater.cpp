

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

/// @file         src/app/FlashAdapter/Components/McuUpdater/mcuupdater.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "mcuupdater.hpp"
#include <sstream>

#include "DoIPClient.h"
#include "doipmessagedefine.hpp"
#include "event.hpp"
#include "eventservice.hpp"
#include "mcuupdaterequest.hpp"
#include "message_fun.hpp"
#include "messageid.hpp"
#include "typesdefine.hpp"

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

McuUpdater::McuUpdater(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "McuUpdater")
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create McuUpdater";
    registerEventCallback(
        MsgId::kFuncStartUpdating,
        std::bind(&McuUpdater::fmProcessSwPackage, this, std::placeholders::_1));
    registerEventCallback(
        MsgId::kFuncStartActivating,
        std::bind(&McuUpdater::fmStartActivating, this, std::placeholders::_1));
    registerEventCallback(
        MsgId::kFuncCancelAsRevert,
        std::bind(&McuUpdater::fmStartReverting, this, std::placeholders::_1));
}

void McuUpdater::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}

void McuUpdater::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

void McuUpdater::getCurrentDate(UInt8& year, UInt8& month, UInt8& day) const
{
    time_t now = time(nullptr);
    tm* tm_t = localtime(&now);
    std::stringstream ss;
    ss << tm_t->tm_year + 1900 << "-" << tm_t->tm_mon + 1 << "-" << tm_t->tm_mday
       << "_" << tm_t->tm_hour << ":" << tm_t->tm_min << ":" << tm_t->tm_sec;
    Log_Info(m_paraRef.log) << "upgrade current time: " << ss.str();

    if (tm_t->tm_year + 1900 > 2000) {
        year = static_cast<UInt8>((tm_t->tm_year + 1900) - 2000); /*PRQA S 3135 ++*/
    }
    else {
        year = 0;
    }
    month = static_cast<UInt8>(tm_t->tm_mon + 1); /*PRQA S 3135 ++*/
    day = static_cast<UInt8>(tm_t->tm_mday);      /*PRQA S 3135 ++*/
}

McuUpdateResult McuUpdater::doMcusUpdate(ArtifactType artifactType, Vector<String> vPkgPath) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
{
    McuUpdateResult result{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    UInt16 srcLogicalAddress{SOC_DOIP_LOGICAL_ADDRESS};
    UInt16 dstLogicalAddress{MASTER_MCU_DOIP_LOGICAL_ADDRESS};
    String dstIpAddress{MASTER_MCU_IP_ADDRESS}; /*PRQA S 3840 EOF*/
    String printTag{"MasterMcu "};

    if (artifactType == ArtifactType::MasterMcu) {
        Log_Info(m_paraRef.log) << "Master McuUpdater: do master mcu update";
        if (vPkgPath.empty()) {
            Log_Error(m_paraRef.log) << "Master McuUpdater: update pkg is empty!";
            return result;
        }
    }
    else if (artifactType == ArtifactType::SlaveMcu) {
        Log_Info(m_paraRef.log) << "Slave McuUpdater: do slave mcu update";
        if (!vPkgPath.empty()) {
            srcLogicalAddress = SOC_DOIP_LOGICAL_ADDRESS;
            dstLogicalAddress = SLAVE_MCU_DOIP_LOGICAL_ADDRESS;
            dstIpAddress = SLAVE_MCU_IP_ADDRESS;
            printTag = "SlaveMcu  ";
        }
        else {
            Log_Error(m_paraRef.log) << "Slave McuUpdater: update pkg is empty!";
            return result;
        }
    }
    else {
    }

    McuUpdateRequest mcuUpdateRequest(m_paraRef, srcLogicalAddress, dstLogicalAddress, dstIpAddress, printTag);
    if (mcuUpdateRequest.initialize() == 0) {
        Log_Info(m_paraRef.log) << "doMcusUpdate: McuUpdateRequest.initialize() successfully!";
        Vector<UInt8> secKey{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x00};
        UInt8 programingYear = 23;
        UInt8 programingMonth = 5;
        UInt8 programingDay = 15;
        String fingerPrint{"OTA001"};
        getCurrentDate(programingYear, programingMonth, programingDay);
        McuUpdateParameters mcuUpdateParas(std::move(secKey), std::move(programingYear), std::move(programingMonth), std::move(programingDay), std::move(fingerPrint), std::move(vPkgPath));
        result = mcuUpdateRequest.doMcuUpgrade(std::move(mcuUpdateParas));
    }
    else {
        Log_Error(m_paraRef.log)
            << "doMcusUpdate: McuUpdateRequest.initialize() failed!";
        result = McuUpdateResult::MCU_UPDATE_RESULT_FAILED;
    }
    return result;
}

void McuUpdater::doAllMcusUpdate(Message& msg, McuUpdateType mcuUpdateType)
{
    Log_Debug(m_paraRef.log) << "McuUpdater::doAllMcusUpdate";
    McuUpdateResult result{McuUpdateResult::MCU_UPDATE_RESULT_UNKOWN};
    Vector<Map<String, String>> vMapPkgPath{};
    ArtifactType artifactType{ArtifactType::MasterMcu};

    if (mcuUpdateType == McuUpdateType::MCU_UPDATE_NORMAL) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncStartUpdatingReq* const funcStartUpdatingReq = dynamic_cast<FuncStartUpdatingReq*>(&msg);
        if (funcStartUpdatingReq == nullptr) {
            Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq: FuncStartUpdatingReq is null";
            return;
        }
        if (!funcStartUpdatingReq->getPkgPath(vMapPkgPath)) {
            Log_Error(m_paraRef.log) << "can't get update pkg";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(funcStartUpdatingReq->getType(), FuncStartUpdatingRes::Result::Failed));
            return;
        }

        Vector<String> vPkgPath{};
        for (auto& item : vMapPkgPath) {
            for (auto& it : item) {
                vPkgPath.emplace_back(it.second);
            }
        }
        artifactType = funcStartUpdatingReq->getType();
        result = doMcusUpdate(artifactType, vPkgPath);
        if (result == McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
            if (artifactType == ArtifactType::MasterMcu) {
                Log_Info(m_paraRef.log)
                    << "Master McuUpdater: all firmwares update successed";
            }
            else if (artifactType == ArtifactType::SlaveMcu) {
                Log_Info(m_paraRef.log)
                    << "Slave McuUpdater: all firmwares update successed";
            }
            else {
            }
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(funcStartUpdatingReq->getType(), FuncStartUpdatingRes::Result::Success));
        }
        else {
            if (artifactType == ArtifactType::MasterMcu) {
                Log_Info(m_paraRef.log)
                    << "Master McuUpdater: some firmwares update failed";
            }
            else if (artifactType == ArtifactType::SlaveMcu) {
                Log_Info(m_paraRef.log)
                    << "Slave McuUpdater: some firmwares update failed";
            }
            else {
            }
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingRes>(funcStartUpdatingReq->getType(), FuncStartUpdatingRes::Result::Failed));
        }
    }
    else if (mcuUpdateType == McuUpdateType::MCU_UPDATE_REVERT) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncCancelAsRevertReq* const funcRevertReq = dynamic_cast<FuncCancelAsRevertReq*>(&msg);
        if (funcRevertReq == nullptr) {
            Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq: FuncCancelAsRevertReq is null";
            return;
        }

        if (!funcRevertReq->getPkgPath(vMapPkgPath)) {
            Log_Error(m_paraRef.log) << "can't get update pkg";
            getEvent().sendEvent(
                msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(funcRevertReq->getType(), FuncCancelAsRevertRes::Result::Failed));
            return;
        }
        Vector<String> vPkgPath{};
        for (auto& item : vMapPkgPath) {
            for (auto& it : item) {
                vPkgPath.emplace_back(it.second);
            }
        }

        artifactType = funcRevertReq->getType();
        result = doMcusUpdate(artifactType, vPkgPath);
        if (result == McuUpdateResult::MCU_UPDATE_RESULT_SUCCESSED) {
            if (artifactType == ArtifactType::MasterMcu) {
                Log_Info(m_paraRef.log)
                    << "Master McuUpdater: all firmwares reverted successed";
            }
            else if (artifactType == ArtifactType::SlaveMcu) {
                Log_Info(m_paraRef.log)
                    << "Slave McuUpdater: all firmwares reverted successed";
            }
            else {
            }
            getEvent().sendEvent(
                msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(funcRevertReq->getType(), FuncCancelAsRevertRes::Result::Success));
        }
        else {
            if (artifactType == ArtifactType::MasterMcu) {
                Log_Info(m_paraRef.log)
                    << "Master McuUpdater: some firmwares reverted failed";
            }
            else if (artifactType == ArtifactType::SlaveMcu) {
                Log_Info(m_paraRef.log)
                    << "Slave McuUpdater: some firmwares reverted failed";
            }
            else {
            }
            getEvent().sendEvent(
                msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(funcRevertReq->getType(), FuncCancelAsRevertRes::Result::Failed));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq: unkow update type!";
    }
}

void McuUpdater::fmProcessSwPackage(Message& msg)
{
    Log_Debug(m_paraRef.log) << "McuUpdater::fmProcessSwPackage";
    doAllMcusUpdate(msg, McuUpdateType::MCU_UPDATE_NORMAL);
}

void McuUpdater::fmStartReverting(Message& msg)
{
    Log_Debug(m_paraRef.log) << "McuUpdater::fmStartReverting";
    doAllMcusUpdate(msg, McuUpdateType::MCU_UPDATE_REVERT);
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
void McuUpdater::fmStartActivating(const Message& msg)
{
    std::ignore = msg;
    // for mcu this function is not necessary
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
