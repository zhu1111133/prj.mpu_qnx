#include <algorithm>
#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagprovider.hpp"
#undef protected
#undef private

#include "otaclient_cmdline.hpp"

#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagProviderTest : public ::testing::Test {
protected:
    void SetUp() override {
        stubResetSecurebootResult();
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
    }

    void TearDown() override {
        OtaPersistence::resetOverrides();
        ara::core::stubResetFutureTimeoutCount();
        m_provider->getEvent().clearSentEvents();
        m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
};

// ── Constructor ──

TEST_F(DiagProviderTest, Constructor_CreatesValidProvider) {
    ASSERT_NE(m_provider, nullptr);
}

TEST_F(DiagProviderTest, Constructor_InitialSequenceId) {
    EXPECT_EQ(m_provider->m_expectedTransferDataSeq, UDS_36CMD_INIT_SEQUENCE_ID);
}

TEST_F(DiagProviderTest, Constructor_InitialRetryCounter) {
    EXPECT_EQ(m_provider->m_transferDataRetryCounter, 0u);
}

TEST_F(DiagProviderTest, Constructor_InitialTotalResetCounter) {
    EXPECT_EQ(m_provider->m_transferDataTotalResetCounter, 0u);
}

TEST_F(DiagProviderTest, Constructor_DiagHandlerIsNull) {
    EXPECT_EQ(m_provider->m_diagHandler, nullptr);
}

// ── start / stop ──

TEST_F(DiagProviderTest, Start_CompletesWithoutError) {
    EXPECT_NO_THROW(m_provider->start());
}

TEST_F(DiagProviderTest, Stop_CompletesWithoutError) {
    EXPECT_NO_THROW(m_provider->stop());
}

TEST_F(DiagProviderTest, StartThenStop_CompletesWithoutError) {
    m_provider->start();
    EXPECT_NO_THROW(m_provider->stop());
}

// ── startServer ──

TEST_F(DiagProviderTest, StartServer_CreatesRequester) {
    m_provider->startServer();
    EXPECT_NE(m_provider->m_diagDownloadRequest, nullptr);
}

TEST_F(DiagProviderTest, StartServer_PopulatesDidVector) {
    m_provider->startServer();
    EXPECT_FALSE(m_provider->m_diagDownloadDidVector.empty());
}

TEST_F(DiagProviderTest, StartServer_PopulatesRidVector) {
    m_provider->startServer();
    EXPECT_FALSE(m_provider->m_diagDownloadRidVector.empty());
}

// ── Counter accessors ──

TEST_F(DiagProviderTest, ResetTransferDataCounter_ResetsAllValues) {
    m_provider->m_expectedTransferDataSeq = 100;
    m_provider->m_transferDataTotalResetCounter = 50;
    m_provider->m_transferDataRetryCounter = 2;

    m_provider->resetTransferDataCounter();

    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), UDS_36CMD_INIT_SEQUENCE_ID);
    EXPECT_EQ(m_provider->getTransferDataTotalResetCounter(), 0u);
    EXPECT_EQ(m_provider->getTransferDataRetryCounter(), 0u);
}

TEST_F(DiagProviderTest, GetExpectedTransferDataSeq_ReturnsInitialValue) {
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), UDS_36CMD_INIT_SEQUENCE_ID);
}

TEST_F(DiagProviderTest, IncExpectedTransferDataSeq_Increments) {
    m_provider->incExpectedTransferDataSeq();
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), UDS_36CMD_INIT_SEQUENCE_ID + 1);
}

TEST_F(DiagProviderTest, IncExpectedTransferDataSeq_WrapsAtMax) {
    m_provider->m_expectedTransferDataSeq = UDS_36CMD_MAX_SEQUENCE_ID;
    m_provider->incExpectedTransferDataSeq();
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), 0u);
}

TEST_F(DiagProviderTest, IncExpectedTransferDataSeq_JustBeforeMax) {
    m_provider->m_expectedTransferDataSeq = UDS_36CMD_MAX_SEQUENCE_ID - 1;
    m_provider->incExpectedTransferDataSeq();
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), UDS_36CMD_MAX_SEQUENCE_ID);
}

TEST_F(DiagProviderTest, GetTransferDataRetryCounter_InitiallyZero) {
    EXPECT_EQ(m_provider->getTransferDataRetryCounter(), 0u);
}

TEST_F(DiagProviderTest, IncTransferDataRetryCounter_Increments) {
    m_provider->incTransferDataRetryCounter();
    EXPECT_EQ(m_provider->getTransferDataRetryCounter(), 1u);
}

TEST_F(DiagProviderTest, ResetTransferDataRetryCounter_ResetsToZero) {
    m_provider->incTransferDataRetryCounter();
    m_provider->resetTransferDataRetryCounter();
    EXPECT_EQ(m_provider->getTransferDataRetryCounter(), 0u);
}

TEST_F(DiagProviderTest, GetTransferDataTotalResetCounter_InitiallyZero) {
    EXPECT_EQ(m_provider->getTransferDataTotalResetCounter(), 0u);
}

TEST_F(DiagProviderTest, IncTransferDataTotalResetCounter_Increments) {
    m_provider->incTransferDataTotalResetCounter();
    EXPECT_EQ(m_provider->getTransferDataTotalResetCounter(), 1u);
}

// ── judgeDiagTransmittingDataSequence ──

TEST_F(DiagProviderTest, JudgeSequence_CorrectSequence_ReturnsTrue) {
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(UDS_36CMD_INIT_SEQUENCE_ID));
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), UDS_36CMD_INIT_SEQUENCE_ID + 1);
}

TEST_F(DiagProviderTest, JudgeSequence_SequentialSuccess) {
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(1));
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(2));
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(3));
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), 4u);
}

TEST_F(DiagProviderTest, JudgeSequence_WrongSequence_ReturnsFalse) {
    EXPECT_FALSE(m_provider->judgeDiagTransmittingDataSequence(5));
}

TEST_F(DiagProviderTest, JudgeSequence_TotalResetOverflow_ReturnsFalse) {
    m_provider->m_transferDataTotalResetCounter = UDS_36CMD_MAX_RESET_COUNTERS + 1;
    EXPECT_FALSE(m_provider->judgeDiagTransmittingDataSequence(1));
}

TEST_F(DiagProviderTest, JudgeSequence_MaxSeqIncrementsTotalReset) {
    m_provider->m_expectedTransferDataSeq = UDS_36CMD_MAX_SEQUENCE_ID;
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(UDS_36CMD_MAX_SEQUENCE_ID));
    EXPECT_EQ(m_provider->getTransferDataTotalResetCounter(), 1u);
    EXPECT_EQ(m_provider->getExpectedTransferDataSeq(), 0u);
}

TEST_F(DiagProviderTest, JudgeSequence_CorrectSequenceResetsRetryCounter) {
    m_provider->m_transferDataRetryCounter = 1;
    EXPECT_TRUE(m_provider->judgeDiagTransmittingDataSequence(UDS_36CMD_INIT_SEQUENCE_ID));
    EXPECT_EQ(m_provider->getTransferDataRetryCounter(), 0u);
}

// ── handlerDiagRequestingtoDownload ──

TEST_F(DiagProviderTest, HandlerDownload_ValidPayload_CreatesHandler) {
    Vector<UInt8> payload{};
    auto ack = m_provider->handlerDiagRequestingtoDownload(payload);
    EXPECT_NE(m_provider->m_diagHandler, nullptr);
}

TEST_F(DiagProviderTest, HandlerDownload_ReturnsNoErrorAck) {
    Vector<UInt8> payload{};
    auto ack = m_provider->handlerDiagRequestingtoDownload(payload);
    EXPECT_FALSE(ack.hasError());
}

// ── handlerDiagRequestingtoTransferFile ──

TEST_F(DiagProviderTest, HandlerTransferFile_DefaultWorkmode_ReturnsError) {
    Vector<UInt8> payload{};
    auto ack = m_provider->handlerDiagRequestingtoTransferFile(payload);
    EXPECT_TRUE(ack.hasError());
}

// ── handlerDiagTransmittingData ──

TEST_F(DiagProviderTest, HandlerTransmittingData_WithHandler_Succeeds) {
    m_provider->handlerDiagRequestingtoDownload({});
    ASSERT_NE(m_provider->m_diagHandler, nullptr);
    m_provider->m_expectedTransferDataSeq = 0;

    Vector<UInt8> payload{};
    EXPECT_NO_THROW(m_provider->handlerDiagTransmittingData(payload));
}

TEST_F(DiagProviderTest, HandlerTransmittingData_SequenceMismatch_ReturnsError) {
    m_provider->m_expectedTransferDataSeq = 5;
    Vector<UInt8> payload{};
    auto ack = m_provider->handlerDiagTransmittingData(payload);
    EXPECT_TRUE(ack.hasError());
}

TEST_F(DiagProviderTest, HandlerTransmittingData_WithoutHandler_SequenceMatch_ReturnsError) {
    m_provider->m_expectedTransferDataSeq = 0;
    Vector<UInt8> payload{};
    auto ack = m_provider->handlerDiagTransmittingData(payload);
    EXPECT_TRUE(ack.hasError());
}

// ── handlerDiagRequestingtoExitDownloadingMode ──

TEST_F(DiagProviderTest, HandlerExitDownload_WithHandler) {
    m_provider->handlerDiagRequestingtoDownload({});
    ASSERT_NE(m_provider->m_diagHandler, nullptr);
    auto ack = m_provider->handlerDiagRequestingtoExitDownloadingMode(0);
    EXPECT_FALSE(ack.hasError());
}

TEST_F(DiagProviderTest, HandlerExitDownload_WithoutHandler_ReturnsError) {
    auto ack = m_provider->handlerDiagRequestingtoExitDownloadingMode(0);
    EXPECT_TRUE(ack.hasError());
}

// ── Diag request functions ──

TEST_F(DiagProviderTest, DiagProgramDepedenceCheck_ReturnsFuture) {
    Vector<UInt8> payload{};
    auto f = m_provider->diagProgramDepedenceCheck(payload);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagProgramDepedenceCheck_TimeoutReturnsVehicleStatusFailAck) {
    ara::core::stubSetFutureTimeoutCount(1U);

    Vector<UInt8> payload{};
    auto f = m_provider->diagProgramDepedenceCheck(payload);
    const auto ack = f.get();

    EXPECT_EQ(ack.getIndicates(),
              static_cast<UInt8>(RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::VehicleStatusFail));
    EXPECT_TRUE(m_provider->m_promiseMap.empty());
}

TEST_F(DiagProviderTest, DiagVersionInstallation_ReturnsFuture) {
    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagVersionInstallation_WhenSecurebootDisabledParseSuccess_ReturnsFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::Success);

    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagVersionInstallation_WhenSecurebootDisabledParseOpenFailed_ReturnsFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagVersionInstallation_WhenSecurebootEnabled_ReturnsFuture) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagVersionInstallation_TimeoutReturnsFailureAck) {
    ara::core::stubSetFutureTimeoutCount(1U);

    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);
    const auto ack = f.get();

    EXPECT_EQ(ack.getIndicates(),
              static_cast<UInt8>(RID_DD03_VersionInstallationStartAck::IndicatesType::Failure));
    EXPECT_TRUE(m_provider->m_promiseMap.empty());
}

TEST_F(DiagProviderTest, DiagSecuritySignatureVerify_ReturnsFuture) {
    Vector<UInt8> payload{};
    auto f = m_provider->diagSecuritySignatureVerify(payload);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagSecuritySignatureVerify_TimeoutReturnsOemSignatureFailsAck) {
    ara::core::stubSetFutureTimeoutCount(1U);

    Vector<UInt8> payload{};
    auto f = m_provider->diagSecuritySignatureVerify(payload);
    const auto ack = f.get();

    EXPECT_EQ(ack.getIndicates(),
              static_cast<UInt8>(RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::OEMSignatureFails));
    EXPECT_TRUE(m_provider->m_promiseMap.empty());
}

TEST_F(DiagProviderTest, DiagSecurityVerify_ReturnsFuture) {
    auto f = m_provider->diagSecurityVerify();
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagSecurityVerify_TimeoutReturnsSignatureVerifyFailAck) {
    ara::core::stubSetFutureTimeoutCount(1U);

    auto f = m_provider->diagSecurityVerify();
    const auto ack = f.get();

    EXPECT_EQ(ack.getIndicates(),
              static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::SignatureVerifyResult_FAIL));
    EXPECT_TRUE(m_provider->m_promiseMap.empty());
}

TEST_F(DiagProviderTest, DiagInstallProgressObtaining_ReturnsFuture) {
    auto f = m_provider->diagInstallationProgressandResultObtaining();
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagGetActiveBootChainReq_ReturnsFuture) {
    auto f = m_provider->diagGetActiveBootChainReq();
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagGetActiveBootChainReq_TimeoutReturnsDefaultOutput) {
    ara::core::stubSetFutureTimeoutCount(1U);

    auto f = m_provider->diagGetActiveBootChainReq();
    const auto out = f.get();

    EXPECT_TRUE(out.bootchain.empty());
    EXPECT_TRUE(m_provider->m_promiseMap.empty());
}

// ── Res callbacks ──

TEST_F(DiagProviderTest, DiagGetVehicleStatusRes_Success) {
    Promise<RID_FF01_ProgramDepedenceCheckStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(42, std::move(p));

    DiagGetVehicleStatusRes msg;
    msg.seqId_ = 42;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagGetVehicleStatusRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(42), 0u);
}

TEST_F(DiagProviderTest, DiagGetVehicleStatusRes_ErrorMessage) {
    swupdate::com::Message msg;
    msg.seqId_ = 43;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagGetVehicleStatusRes(msg));
}

TEST_F(DiagProviderTest, DiagGetVehicleStatusRes_DynamicCastFail) {
    swupdate::com::Message msg;
    msg.seqId_ = 44;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagGetVehicleStatusRes(msg));
}

TEST_F(DiagProviderTest, DiagVersionInstallationRes_Success) {
    Promise<RID_DD03_VersionInstallationStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(50, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 50;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagVersionInstallationRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(50), 0u);
    EXPECT_EQ(m_provider->m_installStatus, DiagGetResultInd::DiagGetResultDef::kInstalling);
}

TEST_F(DiagProviderTest, DiagVersionInstallationRes_UnknownSeq_DropsResponse) {
    Promise<RID_DD03_VersionInstallationStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(60, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 61;
    msg.error_ = false;

    EXPECT_NO_THROW(m_provider->diagVersionInstallationRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(60), 1u);
    EXPECT_TRUE(m_provider->getEvent().sentEvents.empty());
}

TEST_F(DiagProviderTest, DiagSecuritySignatureVerifyRes_Success) {
    Promise<RID_DD02_SecuritySignatureVerifyStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(51, std::move(p));

    DiagVerifyRes msg;
    msg.msgId_ = swupdate::com::MsgId::kDiagVerifyCheck;
    msg.setSeqId(51);
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagSecuritySignatureVerifyRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(51), 0u);
}

TEST_F(DiagProviderTest, DiagSecuritySignatureVerifyRes_ErrorMessage) {
    swupdate::com::Message msg;
    msg.seqId_ = 55;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagSecuritySignatureVerifyRes(msg));
}

TEST_F(DiagProviderTest, DiagSecurityVerifyRes_Success) {
    Promise<SecurityVerifyStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(52, std::move(p));

    DiagSecurityVerifyRes msg;
    msg.msgId_ = swupdate::com::MsgId::kDiagSecurityVerify;
    msg.setSeqId(52);
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagSecurityVerifyRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(52), 0u);
}

TEST_F(DiagProviderTest, DiagSecurityVerifyRes_ErrorMessage) {
    swupdate::com::Message msg;
    msg.seqId_ = 56;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagSecurityVerifyRes(msg));
}

TEST_F(DiagProviderTest, DiagGetActiveBootChainRes_Success) {
    Promise<DiagGetActiveBootChainOutput> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(53, std::move(p));

    DiagGetActiveBootChainRes msg;
    msg.seqId_ = 53;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagGetActiveBootChainRes(msg));
    EXPECT_EQ(m_provider->m_promiseMap.count(53), 0u);
}

TEST_F(DiagProviderTest, DiagGetActiveBootChainRes_ErrorMessage) {
    Promise<DiagGetActiveBootChainOutput> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(57, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 57;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagGetActiveBootChainRes(msg));
}

TEST_F(DiagProviderTest, DiagInstallProgressInd_Success) {
    DiagGetResultInd msg;
    msg.seqId_ = 60;
    msg.error_ = false;
    m_provider->diagInstallationProgressandResultObtainingInd(msg);
    EXPECT_EQ(m_provider->m_installProgress, 0u);
    EXPECT_EQ(m_provider->m_installStatus, DiagGetResultInd::DiagGetResultDef::kInstalling);
}

TEST_F(DiagProviderTest, DiagInstallProgressInd_ErrorMessage) {
    swupdate::com::Message msg;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagInstallationProgressandResultObtainingInd(msg));
}

TEST_F(DiagProviderTest, DiagInstallProgressInd_DynamicCastFail) {
    swupdate::com::Message msg;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagInstallationProgressandResultObtainingInd(msg));
}

TEST_F(DiagProviderTest, DiagPartitionSwitch_ReturnsPendingWhenAlreadyInProgress) {
    m_provider->m_partitionSwitchStatus = DiagProvider::PartitionSwitchStatus::InProgress;
    Vector<UInt8> payload{};
    auto future = m_provider->diagPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());
    EXPECT_TRUE(m_provider->getEvent().sentEvents.empty());
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::InProgress);
}

TEST_F(DiagProviderTest, DiagPartitionSwitch_SendsBootChainEventOnSuccess) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    Vector<UInt8> payload{};
    auto& event = m_provider->getEvent();
    event.clearSentEvents();
    auto future = m_provider->diagPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());

    const bool hasBootChainEvent = std::any_of(
        event.sentEvents.begin(),
        event.sentEvents.end(),
        [](const swupdate::com::Event::SentEvent& recorded) {
            return recorded.eventId == swupdate::com::EventId::EventBootChainProvider;
        });
    EXPECT_TRUE(hasBootChainEvent);
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::InProgress);
}

TEST_F(DiagProviderTest, DiagPartitionSwitch_CatchesSendExceptionSetsFailure) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    auto& event = m_provider->getEvent();
    event.setThrowOnNextSend(true);
    Vector<UInt8> payload{};
    auto future = m_provider->diagPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Failure);
}

TEST_F(DiagProviderTest, DiagPartitionSwitch_CatchesUnknownExceptionSetsFailure) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    auto& event = m_provider->getEvent();
    event.setThrowUnknownOnNextSend(true);
    Vector<UInt8> payload{};
    auto future = m_provider->diagPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Failure);
}

TEST_F(DiagProviderTest, GetPartitionSwitchResultAck_SuccessMapsToCompleted) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Success);
    const auto ack = m_provider->getPartitionSwitchResultAck();
    EXPECT_EQ(
        ack.getIndicates(),
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed));
}

TEST_F(DiagProviderTest, GetPartitionSwitchResultAck_FailureMapsToFailed) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Failure);
    const auto ack = m_provider->getPartitionSwitchResultAck();
    EXPECT_EQ(
        ack.getIndicates(),
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Failed));
}

TEST_F(DiagProviderTest, GetPartitionSwitchResultAck_InProgressMapsToInProgress) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::InProgress);
    const auto ack = m_provider->getPartitionSwitchResultAck();
    EXPECT_EQ(
        ack.getIndicates(),
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::InProgress));
}

TEST_F(DiagProviderTest, GetPartitionSwitchResultAck_IdleDefaultsToCompleted) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    const auto ack = m_provider->getPartitionSwitchResultAck();
    EXPECT_EQ(
        ack.getIndicates(),
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed));
}

TEST_F(DiagProviderTest, DiagBlockPartitionSwitch_FlagAlreadySet) {
    OtaPersistence::setBlockPartitionSwitchFlag(m_paraRef->persistence, true);
    Vector<UInt8> payload{};
    auto future = m_provider->diagBlockPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());
    EXPECT_TRUE(OtaPersistence::getBlockPartitionSwitchFlag(m_paraRef->persistence, false));
}

TEST_F(DiagProviderTest, DiagBlockPartitionSwitch_SetsFlagWhenNotSet) {
    OtaPersistence::resetOverrides();
    Vector<UInt8> payload{};
    auto future = m_provider->diagBlockPartitionSwitch(payload);
    EXPECT_NO_THROW(future.get());
    EXPECT_TRUE(OtaPersistence::getBlockPartitionSwitchFlag(m_paraRef->persistence, false));
}

TEST_F(DiagProviderTest, DiagChangeBootChainRes_UpdatesStatusOnSuccess) {
    Promise<RID_DD04_PartitionSwitchStartAck> promise;
    auto future = promise.get_future();
    DiagProvider::DoPromiseType variant{std::move(promise)};
    const swupdate::com::SeqId seqId = 101u;
    m_provider->safeMapEmplace(seqId, std::move(variant));

    DiagChangeBootChainRes msg(true);
    msg.seqId_ = seqId;
    msg.error_ = false;

    EXPECT_NO_THROW(m_provider->diagChangeBootChainRes(msg));
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Success);
    EXPECT_FALSE(m_provider->safeMapContains(seqId));
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagProviderTest, DiagChangeBootChainRes_SetsFailureOnNegativeResult) {
    Promise<RID_DD04_PartitionSwitchStartAck> promise;
    auto future = promise.get_future();
    DiagProvider::DoPromiseType variant{std::move(promise)};
    const swupdate::com::SeqId seqId = 102u;
    m_provider->safeMapEmplace(seqId, std::move(variant));

    DiagChangeBootChainRes msg(false);
    msg.seqId_ = seqId;
    msg.error_ = false;

    EXPECT_NO_THROW(m_provider->diagChangeBootChainRes(msg));
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Failure);
    EXPECT_FALSE(m_provider->safeMapContains(seqId));
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagProviderTest, DiagChangeBootChainRes_NoPendingPromiseHandledGracefully) {
    DiagChangeBootChainRes msg(true);
    msg.seqId_ = 999u;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagChangeBootChainRes(msg));
}

TEST_F(DiagProviderTest, DiagChangeBootChainRes_ErrorMessageSetsFailure) {
    swupdate::com::Message msg;
    msg.seqId_ = 77u;
    msg.error_ = true;
    EXPECT_NO_THROW(m_provider->diagChangeBootChainRes(msg));
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Failure);
}

TEST_F(DiagProviderTest, DiagChangeBootChainRes_DynamicCastFailureSetsFailure) {
    swupdate::com::Message msg;
    msg.seqId_ = 310u;
    msg.error_ = false;
    EXPECT_NO_THROW(m_provider->diagChangeBootChainRes(msg));
    EXPECT_EQ(m_provider->m_partitionSwitchStatus, DiagProvider::PartitionSwitchStatus::Failure);
}

TEST_F(DiagProviderTest, GetPartitionSwitchResultAck_AllStatusesCovered) {
    using ResultAck = RID_DD04_PartitionSwitchResultAck;
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Success);
    EXPECT_EQ(ResultAck::IndicatesType::Completed,
              static_cast<ResultAck::IndicatesType>(m_provider->getPartitionSwitchResultAck().getIndicates()));

    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Failure);
    EXPECT_EQ(ResultAck::IndicatesType::Failed,
              static_cast<ResultAck::IndicatesType>(m_provider->getPartitionSwitchResultAck().getIndicates()));

    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::InProgress);
    EXPECT_EQ(ResultAck::IndicatesType::InProgress,
              static_cast<ResultAck::IndicatesType>(m_provider->getPartitionSwitchResultAck().getIndicates()));

    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Idle);
    EXPECT_EQ(ResultAck::IndicatesType::Completed,
              static_cast<ResultAck::IndicatesType>(m_provider->getPartitionSwitchResultAck().getIndicates()));
}

// ── safeMap operations ──

TEST_F(DiagProviderTest, SafeMapEmplace_InsertsEntry) {
    Promise<void> p;
    m_provider->safeMapEmplace(100, std::move(p));
    EXPECT_EQ(m_provider->m_promiseMap.count(100), 1u);
}

TEST_F(DiagProviderTest, SafeMapAt_ReturnsEntry) {
    Promise<void> p;
    m_provider->safeMapEmplace(101, std::move(p));
    EXPECT_NO_THROW({
        auto&& result = m_provider->safeMapAt(101);
        (void)result;
    });
}

TEST_F(DiagProviderTest, SafeMapErase_RemovesEntry) {
    Promise<void> p;
    m_provider->safeMapEmplace(102, std::move(p));
    m_provider->safeMapErase(102);
    EXPECT_EQ(m_provider->m_promiseMap.count(102), 0u);
}

TEST_F(DiagProviderTest, SafeMapEmplace_MultipleEntries) {
    Promise<void> p1;
    Promise<void> p2;
    m_provider->safeMapEmplace(200, std::move(p1));
    m_provider->safeMapEmplace(201, std::move(p2));
    EXPECT_EQ(m_provider->m_promiseMap.count(200), 1u);
    EXPECT_EQ(m_provider->m_promiseMap.count(201), 1u);
}

TEST_F(DiagProviderTest, SafeMapErase_OnlyRemovesSpecifiedEntry) {
    Promise<void> p1;
    Promise<void> p2;
    m_provider->safeMapEmplace(300, std::move(p1));
    m_provider->safeMapEmplace(301, std::move(p2));
    m_provider->safeMapErase(300);
    EXPECT_EQ(m_provider->m_promiseMap.count(300), 0u);
    EXPECT_EQ(m_provider->m_promiseMap.count(301), 1u);
}
