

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

/// @file         src/app/ParameterManager/Components/ParamFunctionManager/campaignphaseinstall.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseinstall.hpp"
#include "fileUtility.hpp"
#include "eventinfo.hpp"
#include "message_fun.hpp"
#include "message_security.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
CampaignPhaseInstall::CampaignPhaseInstall(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kInstallPkg, event)
    , m_pkgMgr{pkgMgr}
{
}
PhaseId CampaignPhaseInstall::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseInstall::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseInstall::changeSts(const CampaignPhaseInstall::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    if (m_stsId != stsId) {
        Log_Trace(m_paraRef.log) << "changeSts : " << m_stsId << "=>" << stsId;
        m_stsId = stsId;
        if (m_phaseIdMap.count(stsId) != 0) {
            phaseid = m_phaseIdMap[stsId];
        }
        else {
            phaseid = getPhaseId();
        }
    }
    return phaseid;
}

PhaseId CampaignPhaseInstall::installPreCheck(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kIdle};
    // check the hash code
    if (swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_MANIFEST)) {
        stsId = StsId::kInstallPreCheck;
        m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecHashValueGetReq>(param_paths::PARAM_INSTALL_PKG_FILE));
    }
    else {
        // install failed
        stsId = StsId::kFailed;
        Log_Error(m_paraRef.log) << "Install file not exist " << param_paths::PARAM_INSTALL_PKG_FILE << " / " << param_paths::PARAM_INSTALL_PKG_MANIFEST;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, false));
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseInstall::installParameterHashRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecHashValueGetRes* const rmsg = dynamic_cast<SecHashValueGetRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not HashValueGetRes message";
        return getPhaseId();
    }

    String zip_hash = rmsg->getHash();
    String manifest_hash = m_pkgMgr->readPkgHash(param_paths::PARAM_INSTALL_PKG_MANIFEST);

    if (zip_hash != manifest_hash) {
        Log_Warn(m_paraRef.log) << "Hash value not same: zip=" << zip_hash << " manifest=" << manifest_hash;
        stsId = StsId::kFailed;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, false));
    }
    else {
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterDecompress>(param_paths::PARAM_INSTALL_PKG_MANIFEST, false));
    }

    return changeSts(stsId);
}
PhaseId CampaignPhaseInstall::backupPkg(const Message& msg) const
{
    STUB;

    if (swupdate::utl::dirExists(param_paths::PARAM_BACKUP_DIR)) {
        swupdate::utl::deleteAllFiles(param_paths::PARAM_BACKUP_DIR);
    }

    std::ignore = swupdate::utl::createPath(param_paths::PARAM_BACKUP_DIR.c_str());

    if (swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_MANIFEST)) {
        swupdate::utl::copyFile(param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str(), param_paths::PARAM_BACKUP_PKG_MANIFEST.c_str());
        swupdate::utl::copyFile(param_paths::PARAM_INSTALL_PKG_FILE.c_str(), param_paths::PARAM_BACKUP_PKG_FILE.c_str());

        if (swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_MANIFEST)) {
            // ToDo : check the hash, maybe not necessary
            Log_Info(m_paraRef.log) << "Backup to " << param_paths::PARAM_BACKUP_PKG_FILE.c_str() << " Success";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterFinishRes>(msg.getSeqId(), true));
            return PhaseId::kIdle;
        }
    }
    Log_Error(m_paraRef.log) << "Backup to " << param_paths::PARAM_BACKUP_PKG_FILE.c_str() << " Failed";
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterFinishRes>(msg.getSeqId(), false));

    return PhaseId::kIdle;
}

PhaseId CampaignPhaseInstall::revertPkg(const Message& msg) const
{
    STUB;

    if (swupdate::utl::dirExists(param_paths::PARAM_INSTALL_PKG_DIR)) {
        swupdate::utl::deleteAllFiles(param_paths::PARAM_INSTALL_PKG_DIR);
    }

    std::ignore = swupdate::utl::createPath(param_paths::PARAM_INSTALL_PKG_DIR.c_str());

    if (swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_MANIFEST)) {
        swupdate::utl::copyFile(param_paths::PARAM_BACKUP_PKG_MANIFEST.c_str(), param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str());
        swupdate::utl::copyFile(param_paths::PARAM_BACKUP_PKG_FILE.c_str(), param_paths::PARAM_INSTALL_PKG_FILE.c_str());

        if (swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_MANIFEST)) {
            Log_Info(m_paraRef.log) << "Revert the " << param_paths::PARAM_INSTALL_PKG_FILE.c_str() << " Success";
            // ToDo: check the hash, maybe not necessary
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRollbackRes>(msg.getSeqId(), true));
            return PhaseId::kIdle;
        }
    }
    Log_Error(m_paraRef.log) << "Revert the " << param_paths::PARAM_INSTALL_PKG_FILE.c_str() << " Failed";
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRollbackRes>(msg.getSeqId(), false));
    return PhaseId::kIdle;
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
