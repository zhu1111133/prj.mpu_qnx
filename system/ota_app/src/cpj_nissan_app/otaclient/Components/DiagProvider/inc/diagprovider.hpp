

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

/// @file         src/app/otaclient/Components/DiagProvider/diagprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGPROVIDER_HPP
#define DIAGPROVIDER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "diagdownloadrequester.hpp"
#include "diagdownloaddid.hpp"
#include "diagdownloadrid.hpp"
#include "udsmessage.hpp"
#include "ridmessage.hpp"
#include "didmessage.hpp"
#include "message.hpp"
#include "message_diag.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagDownloadRequester;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

// 10 * 1024 * 1024 KB / 64 KB = 10240, 10240 / 255 = 642
constexpr UInt8 UDS_36CMD_INIT_SEQUENCE_ID = 1;
constexpr UInt8 UDS_36CMD_MAX_SEQUENCE_ID = 0xFF;
constexpr UInt16 UDS_36CMD_MAX_RESET_COUNTERS = 642;
constexpr UInt8 UDS_36CMD_MAX_RETRY_COUNTERS = 2;  // 2 reties + first 1 send/receive, total 3 times

class DiagProvider : public EventService, public std::enable_shared_from_this<DiagProvider>
{
public:
    using Ptr = std::shared_ptr<DiagProvider>;

    using DoPromiseType = Variant<
        Promise<DID_F0F2_InstallProgressObtainingReadAck>,
        Promise<RID_FF01_ProgramDepedenceCheckStartAck>,
        Promise<RID_DD02_SecuritySignatureVerifyStartAck>,
        Promise<SecurityVerifyStartAck>,
        Promise<RID_DD03_VersionInstallationStartAck>,
        Promise<DiagGetActiveBootChainOutput>,
        Promise<RID_C000_StartAck>,
        Promise<RID_C001_StartAck>,
        Promise<RID_C002_StartAck>,
        Promise<RID_02A0_FotaStatus_StartAck>,
        Promise<RID_02A2_SwitchAbBank_StartAck>,
        Promise<RID_FF06_SelfCheck_StartAck>,
        Promise<RID_02A4_StartAck>,
        Promise<DID_F0A0_FotaStatusReadAck>,
        Promise<void>>;  /// using ara::core::Variant

    /// Explicit parameterized constructor
    explicit DiagProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    DiagProvider(const DiagProvider&) = delete;
    /// Move Semantics
    DiagProvider(DiagProvider&& that) noexcept = delete;
    /// Copy Semantics
    DiagProvider& operator=(const DiagProvider& that) = delete;
    /// Move Semantics
    DiagProvider& operator=(DiagProvider&&) = delete;

    void start() override;
    void syncFromNissanState();
    void stop() override;
    /// Virtual destructor
    ~DiagProvider() override = default;

    void startServer();

    UDS_34_RequestingtoDownloadAck handlerDiagRequestingtoDownload(const Vector<UInt8>& payload);
    UDS_38_RequestingtoTransferFileAck handlerDiagRequestingtoTransferFile(const Vector<UInt8>& payload);
    UDS_36_TransmittingDataAck handlerDiagTransmittingData(const Vector<UInt8>& payload);
    UDS_37_RequestingtoExitDownloadingModeAck handlerDiagRequestingtoExitDownloadingMode(UInt64 size) const;
    Future<RID_FF01_ProgramDepedenceCheckStartAck> diagProgramDepedenceCheck(const Vector<UInt8>& payload);
    Future<RID_DD03_VersionInstallationStartAck> diagVersionInstallation(const Vector<UInt8>& payload);
    Future<RID_DD03_VersionInstallationStartAck> STMdiagVersionInstallation(const Vector<UInt8> &payload);
    Future<RID_DD02_SecuritySignatureVerifyStartAck> diagSecuritySignatureVerify(const Vector<UInt8>& payload);
    Future<DID_F0F2_InstallProgressObtainingReadAck> diagInstallationProgressandResultObtaining();
    Future<DID_F0A0_FotaStatusReadAck> diagF0A0Read();
    Future<DID_F0A1_ResumeFlagAndAddressReadAck> diagF0A1Read();

    void diagVersionInstallationRes(const Message& msg);
    void STMdiagVersionInstallationRes(const Message &msg);
    void diagSecuritySignatureVerifyRes(Message& msg);

    void resetTransferDataCounter();
    void diagInstallationProgressandResultObtainingInd(Message& msg);
    void diagFOTAStatusChangeCallback(Message& msg);
    void diagkNissanGetStateCallback(Message& msg);
    Future<DiagGetActiveBootChainOutput> diagGetActiveBootChainReq();
    void diagGetActiveBootChainRes(Message& msg);

    void diagFF01ProgramDependenceCheckRes(Message& msg);
    void kDiagVehicleStatusCheckCallback(Message& msg);
    void diagFOTAStatusVehicleConditionCheckRes(Message& msg);
    enum class GetVehicleStatusSrcReqType : UInt8 {RID_FF01, FOTA_STATUS_CHANGE};
    std::map<SeqId, GetVehicleStatusSrcReqType> seqidToGetVehicleStatusSrcReqMap{};

    Future<RID_C000_StartAck> diag_RID_C000_Start(const Vector<UInt8>& payload);
    void diag_RID_C000_Res(const Message& msg);

    Future<RID_C001_StartAck> diag_RID_C001_Start(const Vector<UInt8>& payload);
    void diag_RID_C001_Res(const Message& msg);

    Future<RID_C002_StartAck> diag_RID_C002_Start(const Vector<UInt8>& payload);
    void diag_RID_C002_Res(const Message& msg);

    Future<RID_02A4_StartAck> diag_RID_02A4_Start(const Vector<UInt8>& payload);
    void diag_RID_02A4_Res(const Message& msg);

    Future<RID_02A0_FotaStatus_StartAck> diagRid02A0FotaStatusStart(const Vector<UInt8>& payload);
    void diagRid02A0FotaStatus02Res(const Message& msg);
    void diagRid02A0FotaStatusCancelRes(const Message& msg);

    Future<RID_02A2_SwitchAbBank_StartAck> diagRid02A2SwitchAbBankStart(const Vector<UInt8>& payload);
    void diagRid02A2SwitchAbBankRes(Message& msg);
    void diagNissanSwitchRequestCallback(Message& msg);
    void diagNsmChangeToCopyingCallback(Message& msg);
    void diagNsmInstallationCompleteCallback(Message& msg);

    Future<RID_FF06_SelfCheck_StartAck> diagRidFF06SelfCheckStart(const Vector<UInt8>& payload);
    void diagRidFF06SelfCheckRes(const Message& msg);
    void kNissanDiagReprogrammingCallback(Message& msg);

    UInt8 getInstallProgress() const;
    // Cached last-Start results (synchronised with RequestResults)
    RID_C000_StartAck::IndicatesType              getRidC000LastResult()    const { return m_rid_C000_LastResult; }
    RID_C001_StartAck::IndicatesType              getRidC001LastResult()    const { return m_rid_C001_LastResult; }
    RID_C002_StartAck::IndicatesType              getRidC002LastResult()    const { return m_rid_C002_LastResult; }
    RID_02A0_FotaStatus_StartAck::IndicatesType   getRid02A0LastIndicates() const { return m_rid_02A0_LastIndicates; }
    RID_02A0_FotaStatus_StartAck::FotaStatusType  getRid02A0LastStatus()    const { return m_rid_02A0_LastStatus; }
    RID_02A2_SwitchAbBank_StartAck::IndicatesType  getRid02A2LastIndicates() const { return m_rid_02A2_LastIndicates; }
    RID_02A2_SwitchAbBank_StartAck::BankNumberType getRid02A2LastBank()      const { return m_rid_02A2_LastBank; }

    void kDiagUpgradeStartCallback(const Message& msg);
    enum class SrcReqType : UInt8 {RID_DD03, RID_C001, RID_02A0_02, RID_02A0_CANCEL, RID_02A4};
    std::map<SeqId, SrcReqType> seqidToSrcReqMap{};

    void setDiagSession(UInt8 input);
    void setPersistentFotaStatus(DiagFOTAStatus::DiagFOTAStatusDef status);
    DiagFOTAStatus::DiagFOTAStatusDef getPersistentFotaStatus();
    Future<SecurityVerifyStartAck> diagSecurityVerify();
    void diagSecurityVerifyRes(Message& msg);

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    UInt8 getExpectedTransferDataSeq() const;
    void incExpectedTransferDataSeq();
    UInt8 getTransferDataRetryCounter() const;
    void resetTransferDataRetryCounter();
    void incTransferDataRetryCounter();
    UInt16 getTransferDataTotalResetCounter() const;
    void incTransferDataTotalResetCounter();
    Bool judgeDiagTransmittingDataSequence(UInt8 seq);
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);
    Bool safeMapMove(SeqId fromSeqId, SeqId toSeqId);

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DiagDownloadRequester::Ptr m_diagDownloadRequest;
    UInt8 m_expectedTransferDataSeq;
    UInt16 m_transferDataTotalResetCounter;
    UInt8 m_transferDataRetryCounter;
    Vector<DiagDownloadRid::Ptr> m_diagDownloadRidVector{};
    Vector<DiagDownloadDid::Ptr> m_diagDownloadDidVector{};

    DiagGetResultInd::DiagGetResultDef m_installStatus{DiagGetResultInd::DiagGetResultDef::kInstalling};
    UInt8 m_installProgress{0};
    // Cached last-Start results (synchronised with RequestResults)
    RID_C000_StartAck::IndicatesType              m_rid_C000_LastResult{RID_C000_StartAck::IndicatesType::Failure};
    RID_C001_StartAck::IndicatesType              m_rid_C001_LastResult{RID_C001_StartAck::IndicatesType::Failure};
    RID_C002_StartAck::IndicatesType              m_rid_C002_LastResult{RID_C002_StartAck::IndicatesType::Failure};
    RID_02A0_FotaStatus_StartAck::IndicatesType   m_rid_02A0_LastIndicates{RID_02A0_FotaStatus_StartAck::IndicatesType::Failure};
    RID_02A0_FotaStatus_StartAck::FotaStatusType  m_rid_02A0_LastStatus{RID_02A0_FotaStatus_StartAck::FotaStatusType::Idle};
    RID_02A2_SwitchAbBank_StartAck::IndicatesType  m_rid_02A2_LastIndicates{RID_02A2_SwitchAbBank_StartAck::IndicatesType::Failure};
    RID_02A2_SwitchAbBank_StartAck::BankNumberType m_rid_02A2_LastBank{RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankA};

    DiagFOTAStatus::DiagFOTAStatusDef m_DiagProviderFOTAStatus{DiagFOTAStatus::DiagFOTAStatusDef::kIdle};
    UInt8 m_DiagSession = 0x01;
    Bool m_forceIdleByRid02A4{false};
    UInt8 m_pendingSwitchBankValue{0};
    bool m_nsmTransitionApproved{false};
    enum class TransferRequest : UInt8 {kUnknown = 0U, kService34, kService38};
    TransferRequest m_TransferRequest{TransferRequest::kService38};

private:
    std::shared_ptr<DiagHandlerBase> m_diagHandler{nullptr};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGPROVIDER_HPP
