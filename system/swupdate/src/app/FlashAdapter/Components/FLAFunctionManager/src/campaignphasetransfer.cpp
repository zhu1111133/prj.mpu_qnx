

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphasetransfer.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasetransfer.hpp"
#include "message_ucm.hpp"
#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseTransfer::CampaignPhaseTransfer(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kTransfer, event)
    , m_pkgMgr{pkgMgr}
    , m_expectedBlockCounter{ota_const::INIT_BLOCK_COUNTER}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseTransfer";
}

PhaseId CampaignPhaseTransfer::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseTransfer::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseTransfer::changeSts(const CampaignPhaseTransfer::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseTransfer::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseTransfer::ucmTransferStart(const Message& msg)
{
    STUB;
    std::ignore = msg;

    // prepare dir
    if (!m_pkgMgr->prepareDir()) {
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kIdle), swupdate::com::UpgradeResultType::kTransferFailed, swupdate::com::ErrorCode::CreateFolderFailed);
        return changeSts(StsId::kIdle);
    }

    constexpr StsId stsId{StsId::kTransfer};
    const String otaPackagePath = m_pkgMgr->getNormalApp3File();

    bool result = false;
    m_stream.open(otaPackagePath.c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
    if (m_stream.is_open()) {
        result = true;
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferStartRes>(result));
    if (result) {
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kIdle), swupdate::com::UpgradeResultType::kTransferring, swupdate::com::ErrorCode::Ok);
    }
    else {
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kExtracting), swupdate::com::UpgradeResultType::kTransferFailed, swupdate::com::ErrorCode::FilePathInvalid);
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseTransfer::ucmTransferData(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmTransferDataReq* const flaUcmTransferDataReq = dynamic_cast<UcmTransferDataReq*>(&msg);
    if (nullptr == flaUcmTransferDataReq) {
        Log_Error(m_paraRef.log) << "flaUcmTransferDataReq is null";
        return changeSts(StsId::kIdle);
    }

    StsId stsId{StsId::kTransfer};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};

    auto& vec = flaUcmTransferDataReq->getData();
    const UInt64 blockCounter = flaUcmTransferDataReq->getBlockCounter();
    // check the block counter
    const BlockCounterCheckedResult counterResult = judgeBlockCounter(blockCounter);
    if (counterResult == BlockCounterCheckedResult::kExpected) {
        incExpectedBlockCounter();
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        std::ignore = m_stream.write(reinterpret_cast<const char*>(vec.data()), static_cast<std::streamsize>(vec.size()));
        if (!m_stream.good()) {
            Log_Error(m_paraRef.log) << "ucmTransferData stream not good";
            resCode = swupdate::com::ErrorCode::TransferFailed;
            stsId = StsId::kCancelling;
        }
    }
    else if (counterResult == BlockCounterCheckedResult::kDuplicated) {
        // it is OK to receive duplicate blockCounter, just skip the data.
        Log_Info(m_paraRef.log) << "duplicated blockCounter " << blockCounter;
    }
    else {
        Log_Error(m_paraRef.log) << "block counter error " << blockCounter;
        resCode = swupdate::com::ErrorCode::TransferFailed;
        stsId = StsId::kCancelling;
    }

    if (stsId == StsId::kCancelling) {
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed,
                                                                                                  static_cast<UInt8>(swupdate::com::InstallPercent::kIdle),
                                                                                                  "stream write failed",
                                                                                                  resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
    }

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<UcmTransferDataRes> resMsg = std::make_unique<UcmTransferDataRes>(stsId == StsId::kTransfer);
    resMsg->setErrCode(resCode);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(resMsg));

    return changeSts(stsId);
}

PhaseId CampaignPhaseTransfer::ucmTransferExit(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmTransferExitReq* const flaUcmTransferExitReq = dynamic_cast<UcmTransferExitReq*>(&msg);
    if (nullptr == flaUcmTransferExitReq) {
        Log_Error(m_paraRef.log) << "flaUcmTransferExitReq is null";
        return changeSts(m_stsId);
    }

    m_stream.close();

    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferExitRes>());

    //notifyProgress(10u, swupdate::com::UpgradeResultType::kTransferSucceed);
    constexpr StsId stsId{StsId::kUpdating};  // next step is updating
    return changeSts(stsId);
}

void CampaignPhaseTransfer::incExpectedBlockCounter()
{
    m_expectedBlockCounter++;
}

CampaignPhaseTransfer::BlockCounterCheckedResult CampaignPhaseTransfer::judgeBlockCounter(UInt64 blockCounter) const
{
    if (blockCounter == m_expectedBlockCounter) {
        return BlockCounterCheckedResult::kExpected;
    }
    else {
        const UInt64 lastBlockCounter = m_expectedBlockCounter - 1;
        if (blockCounter == lastBlockCounter) {
            return BlockCounterCheckedResult::kDuplicated;
        }
    }
    return BlockCounterCheckedResult::kNotContinuous;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
