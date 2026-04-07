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

#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagProviderTest : public ::testing::Test {
protected:
    void SetUp() override {
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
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

TEST_F(DiagProviderTest, DiagVersionInstallation_ReturnsFuture) {
    Vector<UInt8> payload{};
    auto f = m_provider->diagVersionInstallation(payload);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagSecuritySignatureVerify_ReturnsFuture) {
    Vector<UInt8> payload{};
    auto f = m_provider->diagSecuritySignatureVerify(payload);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagSecurityVerify_ReturnsFuture) {
    auto f = m_provider->diagSecurityVerify();
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagInstallProgressObtaining_ReturnsFuture) {
    auto f = m_provider->diagInstallationProgressandResultObtaining();
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagProviderTest, DiagGetActiveBootChainReq_ReturnsFuture) {
    auto f = m_provider->diagGetActiveBootChainReq();
    EXPECT_NO_THROW(f.get());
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

TEST_F(DiagProviderTest, DiagSecuritySignatureVerifyRes_Success) {
    Promise<RID_DD02_SecuritySignatureVerifyStartAck> p;
    auto f = p.get_future();
    m_provider->safeMapEmplace(51, std::move(p));

    DiagVerifyRes msg;
    msg.seqId_ = 51;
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
    msg.seqId_ = 52;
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
