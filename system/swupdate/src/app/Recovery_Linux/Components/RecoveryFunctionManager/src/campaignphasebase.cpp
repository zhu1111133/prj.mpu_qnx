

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasebase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"

#include "typeconvert.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

CampaignPhaseBase::CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event)
    : m_paraRef{paraRef}
    , m_phaseId{phaseId}
    , m_event{event}
{
}
PhaseId CampaignPhaseBase::Error(Message& msg) const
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
Event& CampaignPhaseBase::getEvent() const
{
    return m_event;
}

void CampaignPhaseBase::notifyProgress()
{
    Log_Trace(m_paraRef.log) << "notifyProgress";

    WebGetResultInd::WebGetResultDef webResult = upgradeResultType2WebResult(m_paraRef.dataMgr->getUpgradeResult());
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getErrorCode();
    UInt32 progress = m_paraRef.dataMgr->getProgress();

    getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventWebProvider, std::make_unique<WebGetResultInd>(webResult, detailInfo, errorCode, progress));
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
