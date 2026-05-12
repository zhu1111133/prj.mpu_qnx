#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagresumehandler.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "otaclient_cmdline.hpp"
#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagResumeHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        stubResetSecurebootResult();
        ara::core::stubResetFutureTimeoutCount();
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_handler = std::make_shared<DiagResumeHandler>(*m_paraRef, m_provider);
    }
    void TearDown() override {
        ara::core::stubResetFutureTimeoutCount();
        m_provider->getEvent().clearSentEvents();
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    DiagResumeHandler::Ptr m_handler;
};

// ── Constructor ──

TEST_F(DiagResumeHandlerTest, ConstructorCreatesValidHandler) {
    EXPECT_NE(m_handler, nullptr);
}

// ── transferFile ──

TEST_F(DiagResumeHandlerTest, TransferFile_ReturnsValidFuture) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/resume_test.bin";
    req.filePath.assign(path.begin(), path.end());
    req.fileSize = 1024;
    req.dataForamt = 0;
    auto f = m_handler->transferFile(req);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferFile_TimeoutReturnsGeneralProgrammingFailure) {
    ara::core::stubSetFutureTimeoutCount(1U);

    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/resume_test.bin";
    req.filePath.assign(path.begin(), path.end());
    req.fileSize = 1024;
    req.dataForamt = 0;

    const auto ack = m_handler->transferFile(req).get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

TEST_F(DiagResumeHandlerTest, TransferFile_SetsStateToReqTransferFile) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/resume_state.bin";
    req.filePath.assign(path.begin(), path.end());
    m_handler->transferFile(req);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

// ── transferReq ──

TEST_F(DiagResumeHandlerTest, TransferReq_SecureBootMode0_ReturnsValidFuture) {
    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferReq_WhenSecurebootDisabledParseSuccess_ReturnsValidFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::Success);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferReq_WhenSecurebootDisabledParseOpenFailed_ReturnsValidFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferReq_WhenSecurebootEnabled_ReturnsValidFuture) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferReq_SetsStateToReqTransferFile) {
    UDS_34_RequestingtoDownload req;
    m_handler->transferReq(req);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

TEST_F(DiagResumeHandlerTest, TransferReq_TimeoutReturnsGeneralProgrammingFailure) {
    ara::core::stubSetFutureTimeoutCount(1U);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;

    const auto ack = m_handler->transferReq(req).get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

// ── transferData ──

TEST_F(DiagResumeHandlerTest, TransferData_ShortPayload_ReturnsValidFuture) {
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferData_ShortPayloadAtCorrectState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferData_ShortPayloadAtWrongState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferData_TimeoutReturnsGeneralProgrammingFailure) {
    ara::core::stubSetFutureTimeoutCount(1U);

    UDS_36_TransmittingData data;
    data.blockSequenceCounter = 1;
    data.payload.resize(SID_36_MINIUM_DATA_LENGTH_DOWNLOAD);
    data.data = {0x11u, 0x22u};
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;

    const auto ack = m_handler->transferData(data).get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

// ── transferExit ──

TEST_F(DiagResumeHandlerTest, TransferExit_CorrectStateZeroSize) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagResumeHandlerTest, TransferExit_TransferDataStateZeroSize) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagResumeHandlerTest, TransferExit_WrongState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferExit_NonZeroSizeCorrectState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    auto f = m_handler->transferExit(100);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagResumeHandlerTest, TransferExit_TimeoutReturnsGeneralProgrammingFailure) {
    ara::core::stubSetFutureTimeoutCount(1U);

    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    const auto ack = m_handler->transferExit(0).get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

// ── diagRequestingtoFileResumeRes ──

TEST_F(DiagResumeHandlerTest, DiagRequestingtoFileResumeRes_Success) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(42, std::move(p));

    DiagRequestFileResumeRes res;
    res.seqId_ = 42;
    res.error_ = false;
    res.msgId_ = swupdate::com::MsgId::kDiagRequestFileResume;
    m_handler->diagRequestingtoFileResumeRes(res);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoFileResumeRes_Error) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(43, std::move(p));

    DiagRequestFileResumeRes res;
    res.seqId_ = 43;
    res.error_ = true;
    m_handler->diagRequestingtoFileResumeRes(res);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoFileResumeRes_ErrorInsufficientSpace_MapsUploadDownloadNotAccepted) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(50, std::move(p));

    DiagRequestFileResumeRes res;
    res.seqId_ = 50;
    res.error_ = true;
    res.setErrCode(swupdate::com::ErrorCode::InsufficientSpace);
    m_handler->diagRequestingtoFileResumeRes(res);

    const auto ack = f.get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kUploadDownloadNotAccepted);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoFileResumeRes_WrongMsgId) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(44, std::move(p));

    DiagRequestFileResumeRes res;
    res.seqId_ = 44;
    res.error_ = false;
    res.msgId_ = swupdate::com::MsgId::kDiagRequestDownload;
    m_handler->diagRequestingtoFileResumeRes(res);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoFileResumeRes_UnknownSeq_LeavesPendingPromise) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(51, std::move(p));

    DiagRequestFileResumeRes res;
    res.seqId_ = 52;
    res.error_ = false;
    res.msgId_ = swupdate::com::MsgId::kDiagRequestFileResume;
    m_handler->diagRequestingtoFileResumeRes(res);

    EXPECT_EQ(m_handler->m_promiseMap.count(51), 1u);
}

// ── diagRequestingtoDownloadRes ──

TEST_F(DiagResumeHandlerTest, DiagRequestingtoDownloadRes_Success) {
    Promise<UDS_34_RequestingtoDownloadAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(45, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 45;
    msg.error_ = false;
    m_handler->diagRequestingtoDownloadRes(msg);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoDownloadRes_ErrorWrongMessageType_MapsIncorrectMessageLengthOrInvalidFormat) {
    Promise<UDS_34_RequestingtoDownloadAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(53, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 53;
    msg.error_ = true;
    msg.setErrCode(swupdate::com::ErrorCode::WrongMessageType);
    m_handler->diagRequestingtoDownloadRes(msg);

    const auto ack = f.get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoDownloadRes_UnknownSeq_LeavesPendingPromise) {
    Promise<UDS_34_RequestingtoDownloadAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(54, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 55;
    msg.error_ = false;
    m_handler->diagRequestingtoDownloadRes(msg);

    EXPECT_EQ(m_handler->m_promiseMap.count(54), 1u);
}

// ── diagTransmittingDataRes ──

TEST_F(DiagResumeHandlerTest, DiagTransmittingDataRes_Success) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(46, std::move(p));

    DiagTransferDataRes res;
    res.seqId_ = 46;
    res.error_ = false;
    m_handler->diagTransmittingDataRes(res);
}

TEST_F(DiagResumeHandlerTest, DiagTransmittingDataRes_Error) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(47, std::move(p));

    DiagTransferDataRes res;
    res.seqId_ = 47;
    res.error_ = true;
    m_handler->diagTransmittingDataRes(res);
}

TEST_F(DiagResumeHandlerTest, DiagTransmittingDataRes_ErrorCreateFolderFailed_MapsGeneralProgrammingFailure) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(56, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 56;
    msg.error_ = true;
    msg.setErrCode(swupdate::com::ErrorCode::CreateFolderFailed);
    m_handler->diagTransmittingDataRes(msg);

    const auto ack = f.get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
}

TEST_F(DiagResumeHandlerTest, DiagTransmittingDataRes_DynamicCastFail) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(48, std::move(p));

    swupdate::com::Message baseMsg;
    baseMsg.seqId_ = 48;
    baseMsg.error_ = false;
    m_handler->diagTransmittingDataRes(baseMsg);
}

TEST_F(DiagResumeHandlerTest, DiagTransmittingDataRes_UnknownSeq_LeavesPendingPromise) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(57, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 58;
    msg.error_ = false;
    m_handler->diagTransmittingDataRes(msg);

    EXPECT_EQ(m_handler->m_promiseMap.count(57), 1u);
}

// ── diagRequestingtoExitDownloadingModeRes ──

TEST_F(DiagResumeHandlerTest, DiagRequestingtoExitDownloadingModeRes_Success) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(49, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 49;
    msg.error_ = false;
    m_handler->diagRequestingtoExitDownloadingModeRes(msg);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoExitDownloadingModeRes_ErrorDefault_MapsGeneralReject) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(59, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 59;
    msg.error_ = true;
    m_handler->diagRequestingtoExitDownloadingModeRes(msg);

    const auto ack = f.get();
    ara::diag::DiagUdsNrcErrc nrc{};
    EXPECT_TRUE(ack.hasError());
    EXPECT_TRUE(ack.getUdsNrcError(nrc));
    EXPECT_EQ(nrc, ara::diag::DiagUdsNrcErrc::kGeneralReject);
}

TEST_F(DiagResumeHandlerTest, DiagRequestingtoExitDownloadingModeRes_UnknownSeq_LeavesPendingPromise) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(60, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 61;
    msg.error_ = false;
    m_handler->diagRequestingtoExitDownloadingModeRes(msg);

    EXPECT_EQ(m_handler->m_promiseMap.count(60), 1u);
}
