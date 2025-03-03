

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

/// @file         src/app/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseactivating.hpp"
#include "message_fun.hpp"
#include "paramersistence.hpp"
#include "parampath.hpp"
#include "fileUtility.hpp"
#include "message_stm.hpp"
#include "message_security.hpp"
#include <fstream>

namespace bosch
{
namespace bsw
{
namespace param
{
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseActivating::CampaignPhaseActivating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kActivating, event)
    , m_pkgMgr{pkgMgr}
{
}
PhaseId CampaignPhaseActivating::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseActivating::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseActivating::changeSts(const CampaignPhaseActivating::StsId stsId)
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

PhaseId CampaignPhaseActivating::startDecompress(Message& msg)
{
    StsId stsId{StsId::kIdle};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncParameterDecompress* const rmsg = dynamic_cast<FuncParameterDecompress*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncParameterDecompress message";
        return getPhaseId();
    }

    // delete the old parameter before decompress , due to the path is not in the ram, we change the path to emmc.
    std::ignore = m_pkgMgr->deleteParamPackage();
    //
    m_notifySTM = rmsg->isNotifySTM();

    if (m_pkgMgr->extractInstallParamPackage()) {
        stsId = StsId::kVerify;
        // json file exist check and validate check
        if (m_pkgMgr->checkListFileJson(param_paths::PARAM_ASW_LIST_FILES)) {
            if (m_pkgMgr->readFilesHashFromList(param_paths::PARAM_ASW_LIST_FILES, m_list_files)) {
                Log_Info(m_paraRef.log) << "Start Check all the file hash, list size =" << m_list_files.size();
                m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckParameterListFiles>());
            }
            else {
                stsId = StsId::kFailed;
                m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, m_notifySTM));
            }
        }
        else {
            stsId = StsId::kFailed;
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, m_notifySTM));
        }
    }
    else {
        stsId = StsId::kFailed;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, m_notifySTM));
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseActivating::verifyFileList(Message& msg)
{
    std::ignore = msg;

    StsId stsId{StsId::kVerify};

    if (!m_list_files.empty()) {
        auto it = m_list_files.begin();
        String filePath = it->first;
        m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecHashValueGetReq>(filePath));
    }
    else {
        Log_Info(m_paraRef.log) << "All the file in the list already check hash finish..";
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(true, m_notifySTM));

        stsId = StsId::kDone;
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseActivating::compareHash(Message& msg)
{
    StsId stsId{StsId::kVerify};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const SecHashValueGetRes* const rmsg = dynamic_cast<SecHashValueGetRes*>(&msg);

    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not HashValueGetRes message";
        return getPhaseId();
    }
    if (m_list_files.find(rmsg->getcheckFilePath()) != m_list_files.end()) {
        String hash = m_list_files[rmsg->getcheckFilePath()];

        if (hash != rmsg->getHash()) {
            stsId = StsId::kFailed;
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, m_notifySTM));
        }
        else {
            std::ignore = m_list_files.erase(rmsg->getcheckFilePath());
            Log_Debug(m_paraRef.log) << "remove item from checklist" << rmsg->getcheckFilePath() << " size=" << m_list_files.size();
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckParameterListFiles>());
        }
    }
    else {
        stsId = StsId::kFailed;
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, m_notifySTM));
    }

    return changeSts(stsId);
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
