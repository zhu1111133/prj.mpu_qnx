#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <variant>
#include <vector>

#define private public
#include "stub/McuCanFlash.hpp"
#include "stub/ipcf_hal_errno.h"
#undef private

#include "otaclient_cmdline.hpp"
#include "gtest/gtest.h"

extern int32_t g_ipcf_stub_getchan_ret;
extern int32_t g_ipcf_stub_init_ret;
extern int32_t g_ipcf_stub_config_ret;
extern int32_t g_ipcf_stub_recv_ret;
extern bool    g_ipcf_stub_send_success;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class McuCanFlashTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        stubResetSecurebootResult();
        g_ipcf_stub_getchan_ret = 0;
        g_ipcf_stub_init_ret = 0;
        g_ipcf_stub_config_ret = 0;
        g_ipcf_stub_recv_ret = -IPCF_HAL_E_TIMEOUT;
        g_ipcf_stub_send_success = true;

        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
        flash = std::make_unique<McuCanFlash>(*paraRef, event);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
    std::unique_ptr<McuCanFlash> flash;
};

// ---------------------------------------------------------------------------
// ConvertToCustomerError
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ConvertToCustomerError_Ok)
{
    auto result = flash->ConvertToCustomerError(ErrorCode::Ok);
    EXPECT_EQ(result, static_cast<uint8_t>((uint16_t(ErrorCode::Ok) % 1000) + 0x81));
    EXPECT_EQ(result, 0x81);
}

TEST_F(McuCanFlashTest, ConvertToCustomerError_InsufficientMemory)
{
    auto result = flash->ConvertToCustomerError(ErrorCode::InsufficientMemory);
    EXPECT_EQ(result, static_cast<uint8_t>((1 % 1000) + 0x81));
    EXPECT_EQ(result, 0x82);
}

TEST_F(McuCanFlashTest, ConvertToCustomerError_NotImplement)
{
    auto result = flash->ConvertToCustomerError(ErrorCode::NotImplement);
    EXPECT_EQ(result, static_cast<uint8_t>((1000 % 1000) + 0x81));
    EXPECT_EQ(result, 0x81);
}

TEST_F(McuCanFlashTest, ConvertToCustomerError_ActivationFailed)
{
    auto result = flash->ConvertToCustomerError(ErrorCode::ActivationFailed);
    EXPECT_EQ(result, static_cast<uint8_t>((2000 % 1000) + 0x81));
    EXPECT_EQ(result, 0x81);
}

// ---------------------------------------------------------------------------
// State machine: initial state
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, InitialState_IsKStateInit)
{
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateInit);
}

// ---------------------------------------------------------------------------
// processService34
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService34_SetsStateToReqTransferFile)
{
    Service34_req req{};
    req.sid = 0x34;
    req.FileSize = 1024;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->processService34();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqTrasferFile);
    EXPECT_EQ(flash->Ser34_request_size, 1024u);
    EXPECT_EQ(flash->Total_Size_recived, 0u);
}

TEST_F(McuCanFlashTest, ProcessService34_SecurebootEnabled_SetsStateToReqTransferFile)
{
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    Service34_req req{};
    req.sid = 0x34;
    req.FileSize = 2048;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->processService34();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqTrasferFile);
    EXPECT_EQ(flash->Ser34_request_size, 2048u);
}

TEST_F(McuCanFlashTest, ProcessService34_SecurebootParseFail_SetsStateToReqTransferFile)
{
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    Service34_req req{};
    req.sid = 0x34;
    req.FileSize = 4096;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->processService34();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqTrasferFile);
    EXPECT_EQ(flash->Ser34_request_size, 4096u);
}

// ---------------------------------------------------------------------------
// processService36 — state machine transitions
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService36_CorrectSequenceFromReqTransfer)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 10000;
    flash->Total_Size_recived = 0;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memset(req.data, 0xAA, 10);
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 12;

    flash->processService36();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);
}

TEST_F(McuCanFlashTest, ProcessService36_CorrectSequenceFromTransferData)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->Ser34_request_size = 10000;
    flash->Total_Size_recived = 100;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 2;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 10;

    flash->processService36();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);
}

TEST_F(McuCanFlashTest, ProcessService36_LengthTooShortAndExceedsRequestSize)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 4;
    flash->Total_Size_recived = 5;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 2;

    flash->processService36();

    EXPECT_EQ(flash->m_Service36_res.nrc,
              uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
}

TEST_F(McuCanFlashTest, ProcessService36_WrongSequenceReturnsError)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqExitDownload;
    flash->Ser34_request_size = 10000;
    flash->Total_Size_recived = 0;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 10;

    flash->processService36();

    EXPECT_EQ(flash->m_Service36_res.nrc,
              uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError));
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateInit);
}

// ---------------------------------------------------------------------------
// processService37 — state machine transitions
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService37_CorrectSequenceAndLength)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->Ser34_request_size = 100;
    flash->Total_Size_recived = 100;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 1;

    flash->processService37();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(McuCanFlashTest, ProcessService37_WrongLengthReturnsError)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->Ser34_request_size = 200;
    flash->Total_Size_recived = 100;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 5;

    flash->processService37();

    EXPECT_EQ(flash->m_Service37_res.nrc,
              uint8_t(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
}

TEST_F(McuCanFlashTest, ProcessService37_WrongSequenceReturnsError)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateInit;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 1;

    flash->processService37();

    EXPECT_EQ(flash->m_Service37_res.nrc,
              uint8_t(ara::diag::DiagUdsNrcErrc::kRequestSequenceError));
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateInit);
}

// ---------------------------------------------------------------------------
// McuDecodeUDSMsg — dispatch
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuDecodeUDSMsg_Dispatches34)
{
    Service34_req req{};
    req.sid = 0x34;
    req.FileSize = 512;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->McuDecodeUDSMsg();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqTrasferFile);
}

TEST_F(McuCanFlashTest, McuDecodeUDSMsg_Dispatches37)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->Ser34_request_size = 10;
    flash->Total_Size_recived = 10;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 1;

    flash->McuDecodeUDSMsg();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(McuCanFlashTest, McuDecodeUDSMsg_DefaultSidSendsDefaultResponse)
{
    flash->McuUDSpayload[0] = 0xFF;
    flash->IPCRecivedDataLength = 1;

    EXPECT_NO_THROW(flash->McuDecodeUDSMsg());
}

// ---------------------------------------------------------------------------
// McuProcessRID
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuProcessRID_Dd03SendsUpgradeStart)
{
    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xdd03;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->McuProcessRID();

    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::Ok);
}

TEST_F(McuCanFlashTest, McuProcessRID_Dd03SecurebootDisabledParseFailed)
{
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xdd03;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->McuProcessRID();

    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::Ok);
}

TEST_F(McuCanFlashTest, McuProcessRID_Dd03SecurebootEnabledVerifySuccess)
{
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xdd03;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    std::thread ridThread([this] {
        flash->McuProcessRID();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    {
        std::lock_guard<std::mutex> lock(flash->secRequesterMutex);
        flash->secResult = 0;
        flash->secRequesterResponseReceived = true;
    }
    flash->secRequesterConditionVariable.notify_all();

    ridThread.join();

    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::Ok);
}

TEST_F(McuCanFlashTest, McuProcessRID_Dd03SecurebootEnabledVerifyFailed)
{
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xdd03;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    std::thread ridThread([this] {
        flash->McuProcessRID();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    {
        std::lock_guard<std::mutex> lock(flash->secRequesterMutex);
        flash->secResult = 1;
        flash->secRequesterResponseReceived = true;
    }
    flash->secRequesterConditionVariable.notify_all();

    ridThread.join();

    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::SecuritySignatureValueError);
    EXPECT_EQ(flash->m_installStatus, McuDiagGetResultDef::SignatureFail);
}

TEST_F(McuCanFlashTest, McuProcessRID_OtherRidSendsDefaultResponse)
{
    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xFF01;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    EXPECT_NO_THROW(flash->McuProcessRID());
}

// ---------------------------------------------------------------------------
// McuProcessDID
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuProcessDID_OtherDidSendsDefaultResponse)
{
    Service22_req req{};
    req.sid = 0x22;
    req.did = 0x1234;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    EXPECT_NO_THROW(flash->McuProcessDID());
}

TEST_F(McuCanFlashTest, McuProcessDID_F0f2WithNoError)
{
    flash->m_errorIntsallation = ErrorCode::Ok;
    flash->m_installProgress = 50;
    flash->m_installStatus = McuDiagGetResultDef::kInstalling;

    Service22_req req{};
    req.sid = 0x22;
    req.did = 0xf0f2;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->McuProcessDID();

    EXPECT_EQ(flash->m_Service22_res.progress, 50);
    EXPECT_EQ(flash->m_Service22_res.status, uint8_t(McuDiagGetResultDef::kInstalling));
}

TEST_F(McuCanFlashTest, McuProcessDID_F0f2WithError)
{
    flash->m_errorIntsallation = ErrorCode::IncorrectBlock;
    flash->m_installProgress = 30;
    flash->m_installStatus = McuDiagGetResultDef::kOtherFailures;

    Service22_req req{};
    req.sid = 0x22;
    req.did = 0xf0f2;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    flash->McuProcessDID();

    EXPECT_EQ(flash->m_Service22_res.progress,
              flash->ConvertToCustomerError(ErrorCode::IncorrectBlock));
    EXPECT_EQ(flash->m_Service22_res.status, uint8_t(McuDiagGetResultDef::kOtherFailures));
}

// ---------------------------------------------------------------------------
// McudiagRequestingtoDownloadRes
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagRequestingtoDownloadRes_NoError)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->m_Service34_res.nrc = 0;

    DiagRequestDownloadRes res;
    res.setIsError(false);
    res.setErrCode(ErrorCode::Ok);

    flash->McudiagRequestingtoDownloadRes(res);

    EXPECT_EQ(flash->m_Service34_res.nrc, 0);
}

TEST_F(McuCanFlashTest, McudiagRequestingtoDownloadRes_WithError)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;

    DiagRequestDownloadRes res;
    res.setIsError(true);
    res.setErrCode(ErrorCode::InsufficientMemory);

    flash->McudiagRequestingtoDownloadRes(res);

    EXPECT_EQ(flash->m_Service34_res.nrc,
              flash->ConvertToCustomerError(ErrorCode::InsufficientMemory));
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateInit);
}

// ---------------------------------------------------------------------------
// McudiagTransmittingDataRes
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagTransmittingDataRes_NoError)
{
    DiagTransferDataRes res(5);
    res.setIsError(false);
    res.setErrCode(ErrorCode::Ok);

    flash->McudiagTransmittingDataRes(res);

    EXPECT_EQ(flash->m_Service36_res.blockSize, 5);
}

TEST_F(McuCanFlashTest, McudiagTransmittingDataRes_WithError)
{
    DiagTransferDataRes res(3);
    res.setIsError(true);
    res.setErrCode(ErrorCode::IncorrectBlock);

    flash->McudiagTransmittingDataRes(res);

    EXPECT_EQ(flash->m_Service36_res.blockSize, 3);
    EXPECT_EQ(flash->m_Service36_res.nrc,
              flash->ConvertToCustomerError(ErrorCode::IncorrectBlock));
}

// ---------------------------------------------------------------------------
// McudiagRequestingtoExitDownloadingModeRes
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagRequestingtoExitDownloadingModeRes_NoError)
{
    flash->m_Service37_res.nrc = 0;

    DiagTransferExitRes res;
    res.setIsError(false);

    flash->McudiagRequestingtoExitDownloadingModeRes(res);

    EXPECT_EQ(flash->m_Service37_res.nrc, 0);
}

TEST_F(McuCanFlashTest, McudiagRequestingtoExitDownloadingModeRes_WithError)
{
    DiagTransferExitRes res;
    res.setIsError(true);
    res.setErrCode(ErrorCode::IncorrectSize);

    flash->McudiagRequestingtoExitDownloadingModeRes(res);

    EXPECT_EQ(flash->m_Service37_res.nrc,
              flash->ConvertToCustomerError(ErrorCode::IncorrectSize));
}

// ---------------------------------------------------------------------------
// McuResponseRID
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuResponseRID_SendsStmEnterUpdateMode)
{
    Message msg;

    EXPECT_NO_THROW(flash->McuResponseRID(msg));
}

// ---------------------------------------------------------------------------
// McuResponseDID
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuResponseDID_ValidMsg)
{
    DiagGetResultInd ind;
    ind.setInstallProgress(75);
    ind.setInstallStatus(uint8_t(McuDiagGetResultDef::kInstallSucceed));
    ind.setIsError(false);

    flash->McuResponseDID(ind);

    EXPECT_EQ(flash->m_installProgress, 75);
    EXPECT_EQ(flash->m_installStatus, McuDiagGetResultDef(ind.installStatus()));
}

TEST_F(McuCanFlashTest, McuResponseDID_ValidMsgWithError)
{
    DiagGetResultInd ind;
    ind.setInstallProgress(30);
    ind.setInstallStatus(uint8_t(McuDiagGetResultDef::kInstallFailed));
    ind.setIsError(true);
    ind.setErrCode(ErrorCode::DeployFailed);

    flash->McuResponseDID(ind);

    EXPECT_EQ(flash->m_installProgress, 30);
    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::DeployFailed);
}

TEST_F(McuCanFlashTest, McuResponseDID_InvalidMsgType)
{
    Message plainMsg;

    EXPECT_NO_THROW(flash->McuResponseDID(plainMsg));
}

// ---------------------------------------------------------------------------
// initialize_ipc
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, InitializeIpc_AllSuccess)
{
    g_ipcf_stub_getchan_ret = 0;
    g_ipcf_stub_init_ret = 0;
    g_ipcf_stub_config_ret = 0;

    Bool result = flash->initialize_ipc();

    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// ipc_Mcu_response
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, IpcMcuResponse_SendSuccess)
{
    g_ipcf_stub_send_success = true;
    uint8_t buf[4] = {0x01, 0x02, 0x03, 0x04};

    Int32 ret = flash->ipc_Mcu_response(buf, sizeof(buf));

    EXPECT_GE(ret, 0);
}

TEST_F(McuCanFlashTest, IpcMcuResponse_SendSuccessReturnsNonNegative)
{
    g_ipcf_stub_send_success = true;
    uint8_t buf[4] = {0x01, 0x02, 0x03, 0x04};

    Int32 ret = flash->ipc_Mcu_response(buf, sizeof(buf));

    EXPECT_GE(ret, 0);
}

// ---------------------------------------------------------------------------
// ipc_request_response
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, IpcRequestResponse_Timeout)
{
    g_ipcf_stub_recv_ret = -IPCF_HAL_E_TIMEOUT;

    Int32 ret = flash->ipc_request_response(flash->McuUDSpayload);

    EXPECT_EQ(ret, -IPCF_HAL_E_TIMEOUT);
}

TEST_F(McuCanFlashTest, IpcRequestResponse_DataReceived)
{
    g_ipcf_stub_recv_ret = 10;

    Int32 ret = flash->ipc_request_response(flash->McuUDSpayload);

    EXPECT_EQ(ret, 10);
}

TEST_F(McuCanFlashTest, IpcRequestResponse_Error)
{
    g_ipcf_stub_recv_ret = -1;

    Int32 ret = flash->ipc_request_response(flash->McuUDSpayload);

    EXPECT_EQ(ret, -1);
}

// ---------------------------------------------------------------------------
// stopQueryThread — no active thread
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, StopQueryThread_NoActiveThread)
{
    EXPECT_NO_THROW(flash->stopQueryThread());
}

// ---------------------------------------------------------------------------
// cleanup_ipc
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, CleanupIpc_DoesNotThrow)
{
    EXPECT_NO_THROW(flash->cleanup_ipc());
}

// ---------------------------------------------------------------------------
// Full sequence: service 34 -> 36 -> 37
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, FullDownloadSequence)
{
    Service34_req req34{};
    req34.sid = 0x34;
    req34.FileSize = 20;
    std::memcpy(flash->McuUDSpayload, &req34, sizeof(req34));
    flash->IPCRecivedDataLength = sizeof(req34);
    flash->processService34();
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqTrasferFile);

    Service36_req req36{};
    req36.sid = 0x36;
    req36.blockSize = 1;
    std::memset(req36.data, 0xBB, 20);
    std::memcpy(flash->McuUDSpayload, &req36, sizeof(req36));
    flash->IPCRecivedDataLength = 22;
    flash->processService36();
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 1;
    flash->processService37();
    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqExitDownload);
}

// ---------------------------------------------------------------------------
// McudiagRequestingtoDownloadRes — null cast
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagRequestingtoDownloadRes_NullCast)
{
    Message plainMsg;
    flash->McudiagRequestingtoDownloadRes(plainMsg);
    EXPECT_EQ(flash->m_Service34_res.nrc,
              static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures));
}

// ---------------------------------------------------------------------------
// McudiagTransmittingDataRes — null cast
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagTransmittingDataRes_NullCast)
{
    Message plainMsg;
    flash->McudiagTransmittingDataRes(plainMsg);
    EXPECT_EQ(flash->m_Service36_res.nrc,
              static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures));
}

// ---------------------------------------------------------------------------
// McudiagRequestingtoExitDownloadingModeRes — null cast
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McudiagRequestingtoExitDownloadingModeRes_NullCast)
{
    Message plainMsg;
    flash->McudiagRequestingtoExitDownloadingModeRes(plainMsg);
    EXPECT_EQ(flash->m_Service37_res.nrc,
              static_cast<uint8_t>(McuDiagGetResultDef::kOtherFailures));
}

// ---------------------------------------------------------------------------
// initialize_ipc — failure paths
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, InitializeIpc_RxGetChanFails)
{
    g_ipcf_stub_getchan_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized);
}

TEST_F(McuCanFlashTest, InitializeIpc_RxInitFails)
{
    g_ipcf_stub_getchan_ret = 0;
    g_ipcf_stub_init_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized);
}

TEST_F(McuCanFlashTest, InitializeIpc_RxConfigFails)
{
    g_ipcf_stub_getchan_ret = 0;
    g_ipcf_stub_init_ret = 0;
    g_ipcf_stub_config_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized);
}

TEST_F(McuCanFlashTest, InitializeIpc_TxGetChanFails)
{
    flash->flag_initialized = true;
    g_ipcf_stub_getchan_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized_tx);
}

TEST_F(McuCanFlashTest, InitializeIpc_TxInitFails)
{
    flash->flag_initialized = true;
    g_ipcf_stub_getchan_ret = 0;
    g_ipcf_stub_init_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized_tx);
}

TEST_F(McuCanFlashTest, InitializeIpc_TxConfigFails)
{
    flash->flag_initialized = true;
    g_ipcf_stub_getchan_ret = 0;
    g_ipcf_stub_init_ret = 0;
    g_ipcf_stub_config_ret = -1;
    Bool result = flash->initialize_ipc();
    EXPECT_FALSE(result);
    EXPECT_FALSE(flash->flag_initialized_tx);
}

TEST_F(McuCanFlashTest, InitializeIpc_AlreadyFullyInitialized)
{
    flash->flag_initialized = true;
    flash->flag_initialized_tx = true;
    Bool result = flash->initialize_ipc();
    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// cleanup_ipc — with initialized flags
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, CleanupIpc_WithBothInitialized)
{
    flash->flag_initialized = true;
    flash->flag_initialized_tx = true;
    EXPECT_NO_THROW(flash->cleanup_ipc());
}

// ---------------------------------------------------------------------------
// reset — direct test
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, Reset_ClearsAllState)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->m_installStatus = McuDiagGetResultDef::kInstallFailed;
    flash->m_errorIntsallation = ErrorCode::DeployFailed;
    flash->m_installProgress = 80;
    flash->Ser34_request_size = 1000;
    flash->Total_Size_recived = 500;
    flash->IPCRecivedDataLength = 42;
    flash->data.push_back(0xAA);
    flash->secRequesterResponseReceived = true;
    flash->secResult = 1;

    flash->reset();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateInit);
    EXPECT_EQ(flash->m_installStatus, McuDiagGetResultDef::kInstalling);
    EXPECT_EQ(flash->m_errorIntsallation, ErrorCode::Ok);
    EXPECT_EQ(flash->m_installProgress, 0);
    EXPECT_EQ(flash->Ser34_request_size, 0u);
    EXPECT_EQ(flash->Total_Size_recived, 0u);
    EXPECT_EQ(flash->IPCRecivedDataLength, 0u);
    EXPECT_TRUE(flash->data.empty());
    EXPECT_FALSE(flash->secRequesterResponseReceived);
    EXPECT_EQ(flash->secResult, 0);
}

// ---------------------------------------------------------------------------
// McuDecodeUDSMsg — remaining dispatch paths
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, McuDecodeUDSMsg_Dispatches36)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 10000;
    flash->Total_Size_recived = 0;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 10;

    flash->McuDecodeUDSMsg();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);
}

TEST_F(McuCanFlashTest, McuDecodeUDSMsg_Dispatches31)
{
    Service31_req req{};
    req.sid = 0x31;
    req.SubID = 0x01;
    req.RID = 0xFF01;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    EXPECT_NO_THROW(flash->McuDecodeUDSMsg());
}

TEST_F(McuCanFlashTest, McuDecodeUDSMsg_Dispatches22)
{
    Service22_req req{};
    req.sid = 0x22;
    req.did = 0x1234;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = sizeof(req);

    EXPECT_NO_THROW(flash->McuDecodeUDSMsg());
}

// ---------------------------------------------------------------------------
// stopQueryThread — with joinable thread
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, StopQueryThread_WithActiveThread)
{
    flash->m_queryThread = std::thread([]{ });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    flash->stopQueryThread();
    EXPECT_FALSE(flash->m_queryThread.joinable());
}

// ---------------------------------------------------------------------------
// processService37 — correct sequence from kStateReqTrasferFile
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService37_CorrectSequenceFromReqTransfer)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 50;
    flash->Total_Size_recived = 50;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 1;

    flash->processService37();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqExitDownload);
}

// ---------------------------------------------------------------------------
// processService37 — MCDC: length != 1 but sizes match (TF)
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService37_ExtraLengthButSizesMatch)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateTransferData;
    flash->Ser34_request_size = 100;
    flash->Total_Size_recived = 100;

    flash->McuUDSpayload[0] = 0x37;
    flash->IPCRecivedDataLength = 5;

    flash->processService37();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateReqExitDownload);
}

// ---------------------------------------------------------------------------
// processService36 — MCDC: length < min but total <= request (TF)
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService36_ShortLengthButTotalNotExceeded)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 10000;
    flash->Total_Size_recived = 0;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 2;

    flash->processService36();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);
}

// ---------------------------------------------------------------------------
// processService36 — MCDC: length >= min but total > request (FT)
// ---------------------------------------------------------------------------
TEST_F(McuCanFlashTest, ProcessService36_NormalLengthButTotalExceeded)
{
    flash->m_diagRequestSeq = McuDiagHanderRequestSequence::kStateReqTrasferFile;
    flash->Ser34_request_size = 4;
    flash->Total_Size_recived = 5;

    Service36_req req{};
    req.sid = 0x36;
    req.blockSize = 1;
    std::memcpy(flash->McuUDSpayload, &req, sizeof(req));
    flash->IPCRecivedDataLength = 10;

    flash->processService36();

    EXPECT_EQ(flash->m_diagRequestSeq, McuDiagHanderRequestSequence::kStateTransferData);
}

}  // namespace
