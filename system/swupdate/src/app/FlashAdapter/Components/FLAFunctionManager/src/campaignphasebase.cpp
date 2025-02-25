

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphasebase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"
#include "fileUtility.hpp"
#include "ucmpath.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

CampaignPhaseBase::CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event)
    : m_paraRef{paraRef}
    , m_event{event}
    , m_phaseId{phaseId}
{
}

PhaseId CampaignPhaseBase::Error(const Message& msg) const
{
    const auto msgType = msg.getMsgType();
    const auto seqId = msg.getSeqId();
    const auto srcId = msg.getSrcId();
    const auto msgId = msg.getMsgId();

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

void CampaignPhaseBase::notifyProgress(UInt8 progress, swupdate::com::UpgradeResultType result, swupdate::com::ErrorCode errorCode) const
{
    Log_Trace(m_paraRef.log) << "progress:" << static_cast<UInt32>(progress) << " result:" << static_cast<UInt32>(result) << " error code:" << static_cast<UInt32>(errorCode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventUcmProvider, std::make_unique<UcmUpgradeResultNotify>(result, errorCode, progress));
}

Bool CampaignPhaseBase::cleanDir() const
{
    // clean work dir
    Log_Info(m_paraRef.log) << "cleaning work dir...";

    String ucmDir = ota_paths::FLA_DIR;

    if (swupdate::utl::dirExists(ucmDir)) {
        Log_Info(m_paraRef.log) << "remove [" << ucmDir << "] start";
        swupdate::utl::deleteAllFiles(ucmDir);
        Log_Info(m_paraRef.log) << "remove [" << ucmDir << "] done";
    }
    return true;
}

void CampaignPhaseBase::logVectorMapFiles(const Vector<Map<String, String>>& packages, const String& tag) const
{
    for (const auto& mapIt : packages) {
        for (const auto& it : mapIt) {
            Log_Debug(m_paraRef.log) << tag << " file: " << it.first << " " << it.second;
        }
    }
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
