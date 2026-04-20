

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

/// @file         src/app/Ucm/Components/FunctionManager/campaignphasebase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"
#include <filesystem>

// PRQA S 2442, 3803, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 3803 # Return value will be used in following code, no need to check in current function;
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

/* PRQA S 4283 EOF #RB_DEVIATION_PJ-W3_qacpp_4283 */
CampaignPhaseBase::CampaignPhaseBase(const ComponentParameterRef& paraRef, PhaseId phaseId, Event& event, PkgMgr::Ptr& pkgMgr)
    : m_paraRef{paraRef}
    , m_event{event}
    , m_pkgMgr{pkgMgr}
    , m_phaseId{phaseId}
{
    m_lastUcmState = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kIdle);
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::Error(const Message& msg) const
{
    const auto msgType = msg.getMsgType();
    const auto seqId = msg.getSeqId();
    const auto srcId = msg.getSrcId();
    const auto msgId = msg.getMsgId();

    std::ostringstream out;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ostringstream default constructor fully initializes internal state per C++ standard. */
    out << "(src:";
    out << srcId;
    out << ", type:";
    out << msgType;
    out << ", msgid:";
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ostringstream default constructor fully initializes internal state per C++ standard. */
    out << msgId;
    out << ", seqId:" << static_cast<std::uint16_t>(seqId) << ")";

    Log_Warn(m_paraRef.log) << out.str();

    if (msgType == MsgType::kPrcReq) {
        m_event.sendEvent(seqId,
                          srcId,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId),
                                                    ErrorCode::OperationNotPermitted));
    }
    return PhaseId::kError;
}
PhaseId CampaignPhaseBase::getPhaseId() const
{
    return m_phaseId;
}

void CampaignPhaseBase::notifyProgress() const
{
    UInt8 progress = m_paraRef.dataMgr->getProgress();
    swupdate::com::UpgradeResultType result = m_paraRef.dataMgr->getUpgradeResult();
    swupdate::com::ErrorCode errorCode = m_paraRef.dataMgr->getErrorCode();
    Log_Trace(m_paraRef.log) << "progress:" << static_cast<UInt32>(progress) << " result:" << static_cast<UInt32>(result) << " code: " << static_cast<UInt32>(errorCode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventUcmProvider, std::make_unique<UcmUpgradeResultNotify>(result, errorCode, progress));
}

Bool CampaignPhaseBase::getSocArtifact(Artifact& artifact) const
{
    Bool hasSoc = m_pkgMgr->getArtifact(ArtifactType::kMasterSoc, artifact);
    if (!hasSoc) {
        hasSoc = m_pkgMgr->getArtifact(ArtifactType::kSlaveSoc, artifact);
    }
    return hasSoc;
}

Bool CampaignPhaseBase::getParameterArtifact(Artifact& artifact) const
{
    Bool hasParameter = m_pkgMgr->getArtifact(ArtifactType::kMasterSocParameter, artifact);
    if (!hasParameter) {
        hasParameter = m_pkgMgr->getArtifact(ArtifactType::kSlaveSocParameter, artifact);
    }
    return hasParameter;
}

Bool CampaignPhaseBase::areAllEcusProcessFinish() const
{
    for (const auto& it : m_processEcus) {
        if (!(it.second.processResult == ProcessResult::kSucceed || it.second.processResult == ProcessResult::kFailed)) {
            return false;
        }
    }
    return true;
}

void CampaignPhaseBase::logEcusProcess() const
{
    for (const auto& it : m_processEcus) {
        Log_Info(m_paraRef.log) << "artifact: " << it.first << ", status: " << it.second.processResult << ", error code: " << it.second.resCode;
    }
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool CampaignPhaseBase::hasEcuProcessError(swupdate::com::ErrorCode& errorCode) const
{
    for (const auto& it : m_processEcus) {
        if (it.second.processResult == ProcessResult::kFailed) {
            // return the first error code for failed case
            errorCode = it.second.resCode;
            return true;
        }
    }
    return false;
}

Bool CampaignPhaseBase::cleanDir() const
{
    // clean work dir
    Log_Info(m_paraRef.log) << "cleaning work dir...";
    std::error_code ec;

    String ucmDir = ota_paths::UCM_DIR;
    if (swupdate::utl::dirExists(ucmDir)) {
        Log_Info(m_paraRef.log) << "remove [" << ucmDir << "] start";
        //deleteAllFiles() cannot remove non-empty directory, use std::filesystem::remove_all() instead
        std::filesystem::remove_all(ucmDir.c_str(), ec);
        // coco begin validated: unit test can not simulate error in filesystem.
        if (ec) {
            Log_Error(m_paraRef.log) << "failed to remove dir: " << ucmDir << ", ec=" << ec.message();
        }
        // coco end
        Log_Info(m_paraRef.log) << "remove [" << ucmDir << "] done";
    }

    // clean ota horizon dir
    String socDir = ota_paths::UCM_SOC_UNZIP_DIR;
    if (swupdate::utl::dirExists(socDir)) {
        Log_Info(m_paraRef.log) << "remove [" << socDir << "] start";
        swupdate::utl::deleteAllFiles(socDir);
        Log_Info(m_paraRef.log) << "remove [" << socDir << "] done";
    }

    return true;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
