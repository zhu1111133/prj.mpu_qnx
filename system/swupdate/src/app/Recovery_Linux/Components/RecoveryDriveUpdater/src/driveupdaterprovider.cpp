/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryDriveUpdater/src/driveupdaterprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#include <fstream>
#include "driveupdaterprovider.hpp"
#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "commonconst.hpp"
#include "fileUtility.hpp"
#include "message_ucm.hpp"

#include "recoverypath.hpp"
#include "jsonHelper.hpp"

#include "unused.h"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

DriveUpdaterProvider::DriveUpdaterProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "DuProvider")
    , m_paraRef{paraRef}
    , m_driveUpdate{paraRef}
    , m_endPercent{false}
{
    Log_Debug(m_paraRef.log) << "create DriveUpdaterProvider";
    registerEventCallback(MsgId::kFuncStartUpdating, std::bind(&DriveUpdaterProvider::fmProcessSwPackage, this, std::placeholders::_1));
}

void DriveUpdaterProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}

void DriveUpdaterProvider::stop()
{
    stopUpgradeThread();
    EventService::stop();
    m_endPercent = true;
    Log_Debug(m_paraRef.log) << "stop";
}

void DriveUpdaterProvider::stopUpgradeThread()
{
    if (m_upgrading.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_upgrading";
        m_upgrading.join();
        Log_Info(m_paraRef.log) << "stop m_upgrading done";
    }
}

void DriveUpdaterProvider::fmProcessSwPackage(Message& msg)
{
    const FuncStartUpdatingReq* const rmsg = dynamic_cast<FuncStartUpdatingReq*>(&msg);

    if (rmsg) {
        ArtifactType artifactType = rmsg->getArtifact().artifactType;
        String zipPath = rmsg->getParaZipPath();  // use the m_paraZipPath to pass soc zip path
        // loop to notify install progress every 10 seconds
        m_endPercent = false;
        Thread([&]() {
            bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("DUProcess");
            UInt8 lastPercent = 0;
            UInt8 currentPercent = 0;
            while (!m_endPercent) {
                currentPercent = static_cast<UInt8>(m_driveUpdate.getProgress());
                if (currentPercent != lastPercent) {
                    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, currentPercent);
                    notifyProgress();
                    lastPercent = currentPercent;
                }
                if (currentPercent >= 100) break;
                std::this_thread::sleep_for(std::chrono::seconds(10));
            }
        }).detach();
        stopUpgradeThread();
        auto seqId = rmsg->getSeqId();
        m_upgrading = std::thread([this, artifactType, zipPath, seqId]() {
            Bool ret = true;
            swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
            bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("deploy");
            ret = m_driveUpdate.deploy(zipPath);
            if (ret) {
                Log_Info(m_paraRef.log) << "deploy succeed";
                ret = m_driveUpdate.setNextBootChain("A");
                if (ret) {
                    Log_Info(m_paraRef.log) << "set next boot chain succeed";
                }
                else {
                    Log_Error(m_paraRef.log) << "set next boot chain failed";
                    resCode = swupdate::com::ErrorCode::SetNextBootChainFailed;
                }
            }
            else {
                Log_Error(m_paraRef.log) << "deploy failed";
                resCode = swupdate::com::ErrorCode::DeployFailed;
            }
            std::unique_ptr<FuncStartUpdatingRes> resMsg = std::make_unique<FuncStartUpdatingRes>(seqId, artifactType, ret);
            resMsg->setErrCode(resCode);
            m_event.sendEvent(EventId::EventFunctionManager, std::move(resMsg));
            m_endPercent = true;
        });
    }
    else {
        Log_Error(m_paraRef.log) << "FuncStartUpdatingReq is null";
    }
}

void DriveUpdaterProvider::notifyProgress()
{
    UInt8 progress = m_paraRef.dataMgr->getProgress();
    swupdate::com::UpgradeResultType result = m_paraRef.dataMgr->getUpgradeResult();
    swupdate::com::ErrorCode errorCode = m_paraRef.dataMgr->getErrorCode();
    Log_Trace(m_paraRef.log) << "progress:" << static_cast<UInt32>(progress) << " result:" << static_cast<UInt32>(result) << " code: " << static_cast<UInt32>(errorCode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventUcmProvider, std::make_unique<UcmUpgradeResultNotify>(result, errorCode, progress));
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
