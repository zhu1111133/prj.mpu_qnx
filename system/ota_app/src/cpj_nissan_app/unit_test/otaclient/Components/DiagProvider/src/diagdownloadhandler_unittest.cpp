#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagdownloadhandler.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "otaclient_cmdline.hpp"
#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDownloadHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        stubResetSecurebootResult();
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_handler = std::make_shared<DiagDownloadHandler>(*m_paraRef, m_provider);
    }
    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    DiagDownloadHandler::Ptr m_handler;
};

// ── Constructor ──

TEST_F(DiagDownloadHandlerTest, Constructor_CreatesValidHandler) {
    ASSERT_NE(m_handler, nullptr);
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

// ── transferFile ──

TEST_F(DiagDownloadHandlerTest, TransferFile_SendsEventCorrectly) {
    UDS_38_RequestingtoTransferFile req;
    const std::string path = "/tmp/test_download.bin";
    req.filePath.assign(path.begin(), path.end());
    req.fileSize = 1024;
    req.workmode = static_cast<UInt16>(WorkMode::AddFile);
    req.dataForamt = 0;
    auto f = m_handler->transferFile(req);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

// ── transferReq ──

TEST_F(DiagDownloadHandlerTest, TransferReq_DefaultSecureBootMode_NonSecurePath) {
    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

TEST_F(DiagDownloadHandlerTest, TransferReq_WhenSecurebootDisabledParseSuccess_ReturnsValidFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::Success);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

TEST_F(DiagDownloadHandlerTest, TransferReq_WhenSecurebootDisabled_ReturnsValidFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

TEST_F(DiagDownloadHandlerTest, TransferReq_WhenSecurebootEnabled_ReturnsValidFuture) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    UDS_34_RequestingtoDownload req;
    req.fileSize = 2048;
    auto f = m_handler->transferReq(req);

    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqTrasferFile);
}

// ── transferData ──

TEST_F(DiagDownloadHandlerTest, TransferData_ShortPayload_Error) {
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadHandlerTest, TransferData_CorrectState_ReqTransferFile) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadHandlerTest, TransferData_CorrectState_TransferDataState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadHandlerTest, TransferData_WrongState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
    UDS_36_TransmittingData data;
    auto f = m_handler->transferData(data);
    EXPECT_NO_THROW(f.get());
}

// ── transferExit ──

TEST_F(DiagDownloadHandlerTest, TransferExit_CorrectState_ZeroSize) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagDownloadHandlerTest, TransferExit_TransferDataState_ZeroSize) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
    EXPECT_EQ(m_handler->m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagDownloadHandlerTest, TransferExit_WrongState) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
    auto f = m_handler->transferExit(0);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadHandlerTest, TransferExit_CorrectState_NonZeroSize) {
    m_handler->m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    auto f = m_handler->transferExit(42);
    EXPECT_NO_THROW(f.get());
}

// ── diagRequestingtoDownloadRes ──

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoDownloadRes_Success) {
    Promise<UDS_34_RequestingtoDownloadAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(100, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 100;
    msg.error_ = false;
    m_handler->diagRequestingtoDownloadRes(msg);
}

// ── diagRequestingtoTransferFileRes ──

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoTransferFileRes_Success) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(101, std::move(p));

    DiagRequestFileRes res;
    res.seqId_ = 101;
    res.error_ = false;
    res.msgId_ = swupdate::com::MsgId::kDiagRequestFile;
    m_handler->diagRequestingtoTransferFileRes(res);
}

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoTransferFileRes_ErrorMessage) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(102, std::move(p));

    DiagRequestFileRes res;
    res.seqId_ = 102;
    res.error_ = true;
    m_handler->diagRequestingtoTransferFileRes(res);
}

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoTransferFileRes_WrongMsgId) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(103, std::move(p));

    DiagRequestFileRes res;
    res.seqId_ = 103;
    res.error_ = false;
    res.msgId_ = swupdate::com::MsgId::kDiagTransferData;
    m_handler->diagRequestingtoTransferFileRes(res);
}

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoTransferFileRes_BaseMessageType) {
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(104, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 104;
    msg.error_ = false;
    msg.msgId_ = swupdate::com::MsgId::kDiagRequestFile;
    m_handler->diagRequestingtoTransferFileRes(msg);
}

// ── diagTransmittingDataRes ──

TEST_F(DiagDownloadHandlerTest, DiagTransmittingDataRes_Success) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(105, std::move(p));

    DiagTransferDataRes res;
    res.seqId_ = 105;
    res.error_ = false;
    m_handler->diagTransmittingDataRes(res);
}

TEST_F(DiagDownloadHandlerTest, DiagTransmittingDataRes_ErrorMessage) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(106, std::move(p));

    DiagTransferDataRes res;
    res.seqId_ = 106;
    res.error_ = true;
    m_handler->diagTransmittingDataRes(res);
}

TEST_F(DiagDownloadHandlerTest, DiagTransmittingDataRes_DynamicCastFail) {
    Promise<UDS_36_TransmittingDataAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(107, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 107;
    msg.error_ = false;
    m_handler->diagTransmittingDataRes(msg);
}

// ── diagRequestingtoExitDownloadingModeRes ──

TEST_F(DiagDownloadHandlerTest, DiagRequestingtoExitDownloadingModeRes_Success) {
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    auto f = p.get_future();
    m_handler->safeMapEmplace(108, std::move(p));

    swupdate::com::Message msg;
    msg.seqId_ = 108;
    msg.error_ = false;
    m_handler->diagRequestingtoExitDownloadingModeRes(msg);
}
