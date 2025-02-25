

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

/// @file         src/app/ParameterManager/Components/ParamFunctionManager/campaignphaseintegritycheck.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseintegritycheck.hpp"
#include "message_fun.hpp"
#include "message_security.hpp"
#include "paramersistence.hpp"
#include "fileUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
CampaignPhaseIntegrityCheck::CampaignPhaseIntegrityCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kIntegrityCheck, event)
    , m_pkgMgr{pkgMgr}
{
}
PhaseId CampaignPhaseIntegrityCheck::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseIntegrityCheck::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseIntegrityCheck::changeSts(const CampaignPhaseIntegrityCheck::StsId stsId)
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

PhaseId CampaignPhaseIntegrityCheck::integrityCheck(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kInstallParameterCheck};

    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterInstallPkgCheckInd>());
    return changeSts(stsId);
}

PhaseId CampaignPhaseIntegrityCheck::installParameterCheck(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kInstallParameterCheck};

    if (swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_MANIFEST)) {
        if (m_pkgMgr->parseManifest(param_paths::PARAM_INSTALL_PKG_MANIFEST, Param_Manifest_Config::INSTALL_PARAM_MANIFEST)) {
            m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecHashValueGetReq>(param_paths::PARAM_INSTALL_PKG_FILE));
        }
        else {
            Log_Info(m_paraRef.log) << param_paths::PARAM_INSTALL_PKG_MANIFEST << " prase failed !!!" << stsId;
            m_install_parameter_flag = false;
            stsId = StsId::kBackupParameterCheck;
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterBackupPkgCheckInd>());
        }
    }
    else {
        Log_Warn(m_paraRef.log) << param_paths::PARAM_INSTALL_PKG_FILE << " or " << param_paths::PARAM_INSTALL_PKG_MANIFEST << " not exist!!" << stsId;
        m_install_parameter_flag = false;
        // start check the backup parameter
        stsId = StsId::kBackupParameterCheck;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterBackupPkgCheckInd>());
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseIntegrityCheck::backUpParameterCheck(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kBackupParameterCheck};

    if (swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_FILE) && swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_MANIFEST)) {
        if (m_pkgMgr->parseManifest(param_paths::PARAM_BACKUP_PKG_MANIFEST, Param_Manifest_Config::BACKUP_PARAM_MANIFEST)) {
            m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecHashValueGetReq>(param_paths::PARAM_BACKUP_PKG_FILE));
        }
        else {
            Log_Info(m_paraRef.log) << param_paths::PARAM_BACKUP_PKG_MANIFEST << " prase failed !!!" << stsId;
            m_backup_parameter_flag = false;
            stsId = StsId::kRecoveryPkg;
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRecoveryPkgInd>());
        }
    }
    else {
        Log_Warn(m_paraRef.log) << param_paths::PARAM_BACKUP_PKG_FILE << " or " << param_paths::PARAM_BACKUP_PKG_MANIFEST << " not exist!!" << stsId;
        m_backup_parameter_flag = false;
        stsId = StsId::kRecoveryPkg;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRecoveryPkgInd>());
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseIntegrityCheck::installParameterHashRes(Message& msg)
{
    StsId stsId{StsId::kBackupParameterCheck};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecHashValueGetRes* const rmsg = dynamic_cast<SecHashValueGetRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not HashValueGetRes message";
        return getPhaseId();
    }

    String zip_hash = rmsg->getHash();
    String manifest_hash = m_pkgMgr->readPkgHash(param_paths::PARAM_INSTALL_PKG_MANIFEST);

    if (zip_hash == manifest_hash) {
        m_install_parameter_flag = true;
    }
    else {
        Log_Warn(m_paraRef.log) << "Hash value not same: zip=" << zip_hash << " manifest=" << manifest_hash;
        m_install_parameter_flag = false;
    }

    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterBackupPkgCheckInd>());
    return changeSts(stsId);
}

PhaseId CampaignPhaseIntegrityCheck::backUpParameterHashRes(Message& msg)
{
    StsId stsId{StsId::kRecoveryPkg};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecHashValueGetRes* const rmsg = dynamic_cast<SecHashValueGetRes*>(&msg);

    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not HashValueGetRes message";
        return getPhaseId();
    }

    String zip_hash = rmsg->getHash();
    String manifest_hash = m_pkgMgr->readPkgHash(param_paths::PARAM_BACKUP_PKG_MANIFEST);

    if (zip_hash == manifest_hash) {
        m_backup_parameter_flag = true;
    }
    else {
        Log_Warn(m_paraRef.log) << "Hash value not same: zip=" << zip_hash << " manifest=" << manifest_hash;
        m_backup_parameter_flag = false;
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRecoveryPkgInd>());
    return changeSts(stsId);
}

PhaseId CampaignPhaseIntegrityCheck::recoveryPkg(const Message& msg)
{
    StsId stsId{StsId::kDone};
    if (m_install_parameter_flag && m_backup_parameter_flag) {
        stsId = StsId::kDone;
        Log_Info(m_paraRef.log) << "no need to do recovery action!!";
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterDecompress>(param_paths::PARAM_INSTALL_PKG_FILE, true));
    }
    else if (m_install_parameter_flag && !m_backup_parameter_flag) {
        if (!swupdate::utl::dirExists(param_paths::PARAM_BACKUP_DIR)) {
            std::ignore = swupdate::utl::createPath(param_paths::PARAM_BACKUP_DIR.c_str());
        }
        swupdate::utl::copyFile(param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str(), param_paths::PARAM_BACKUP_PKG_MANIFEST.c_str());
        swupdate::utl::copyFile(param_paths::PARAM_INSTALL_PKG_FILE.c_str(), param_paths::PARAM_BACKUP_PKG_FILE.c_str());

        if ((!swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_FILE)) || (!swupdate::utl::fileExists(param_paths::PARAM_BACKUP_PKG_MANIFEST))) {
            stsId = StsId::kFailed;
            Log_Error(m_paraRef.log) << "Recovery Backup file Failed ";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false));
        }
        else {
            Log_Info(m_paraRef.log) << "Recovery Backup file Success ";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterDecompress>(param_paths::PARAM_INSTALL_PKG_FILE, true));
        }
    }
    else if (!m_install_parameter_flag && m_backup_parameter_flag) {
        if (!swupdate::utl::dirExists(param_paths::PARAM_INSTALL_PKG_DIR)) {
            std::ignore = swupdate::utl::createPath(param_paths::PARAM_INSTALL_PKG_DIR.c_str());
        }
        stsId = StsId::kDone;
        swupdate::utl::copyFile(param_paths::PARAM_BACKUP_PKG_MANIFEST.c_str(), param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str());
        swupdate::utl::copyFile(param_paths::PARAM_BACKUP_PKG_FILE.c_str(), param_paths::PARAM_INSTALL_PKG_FILE.c_str());

        if ((!swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_FILE)) || (!swupdate::utl::fileExists(param_paths::PARAM_INSTALL_PKG_MANIFEST))) {
            stsId = StsId::kFailed;
            Log_Error(m_paraRef.log) << "Recovery install file Failed ";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false));
        }
        else {
            Log_Info(m_paraRef.log) << "Recovery install file Success ";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterDecompress>(param_paths::PARAM_INSTALL_PKG_FILE, true));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "backup file and install file both error";
        stsId = StsId::kFailed;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false));
    }
    return changeSts(stsId);
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
