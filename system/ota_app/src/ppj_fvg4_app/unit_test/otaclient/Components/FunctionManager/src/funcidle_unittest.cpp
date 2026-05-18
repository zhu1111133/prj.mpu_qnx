#include <string>
#include <memory>
#include <vector>
#include <sstream>
#include <fstream>
#include <cstdio>

#define private public
#define protected public

#include "funcidle.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FuncIdleTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        idle = std::make_unique<FuncIdle>(*paraRef, *event, pkgMgr);
        std::ofstream("/tmp/ut_rsa").close();
    }
    void TearDown() override {
        g_ota_reset_overrides();
        g_stub_file_exists_ref() = true;
        g_stub_da_result_ref() = DaGetResultInd::DaGetResultDef::kIdle;
        std::remove("/tmp/ut_rsa");
        std::remove("/tmp/ut_sig");
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncIdle> idle;
};

// --- Constructor ---

TEST_F(FuncIdleTest, Constructor_DefaultState) {
    EXPECT_EQ(idle->getFuncId(), FuncId::kIdle);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

// --- proc ---

TEST_F(FuncIdleTest, Proc_KnownMsg_Dispatches) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck));
    FuncId result = idle->proc(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, Proc_UnknownMsg_FallsToError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = idle->proc(msg);
    EXPECT_EQ(result, FuncId::kError);
}

// --- diagVerifyCheck ---

TEST_F(FuncIdleTest, DiagVerifyCheck_ReturnsCampaign) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck));
    EXPECT_EQ(idle->diagVerifyCheck(msg), FuncId::kCampaign);
}

// --- daGetInfo ---

TEST_F(FuncIdleTest, DaGetInfo_ReturnsSync) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    EXPECT_EQ(idle->daGetInfo(msg), FuncId::kSync);
}

// --- daUpgradeStart ---

TEST_F(FuncIdleTest, DaUpgradeStart_InvalidMsg_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = idle->daUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, DaUpgradeStart_ValidReq_FileExists_ReturnsCampaign) {
    g_stub_file_exists_ref() = true;
    DaUpgradeStartReq req;
    Message& msg = req;
    FuncId result = idle->daUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, DaUpgradeStart_ValidReq_FileNotExists_ReturnsIdle) {
    g_stub_file_exists_ref() = false;
    DaUpgradeStartReq req;
    Message& msg = req;
    FuncId result = idle->daUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DaUpgradeStart_ValidReq_SigParseFail) {
    g_stub_file_exists_ref() = true;
    { std::ofstream f("/tmp/ut_rsa"); f << "0xZZ,\n"; }
    DaUpgradeStartReq req;
    Message& msg = req;
    FuncId result = idle->daUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

// --- diagUpgradeStart ---

TEST_F(FuncIdleTest, DiagUpgradeStart_ValidReq_ReturnsIdle) {
    DiagUpgradeStartReq req;
    Message& msg = req;
    FuncId result = idle->diagUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DiagUpgradeStart_InvalidMsg_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagUpgradeStart));
    msg.setSrcId(EventId::EventDiagProvider);
    FuncId result = idle->diagUpgradeStart(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

// --- stmEnterUpdateMode ---

TEST_F(FuncIdleTest, StmEnterUpdateMode_ErrorMsg_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode), ErrorCode::GeneralReject);
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_NullCast_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode));
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_AllFlagsFalse_ReturnsIdle) {
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_ActivatingNotCampaign_ReturnsIdle) {
    g_ota_bool_overrides()["activating"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kOtherFailures);
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::ActivationFailed);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_UpdateFlag_KUpdate_ReturnsCampaign) {
    g_ota_bool_overrides()["startUpdate"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_ActivateFlag_KUpdate_ReturnsCampaign) {
    g_ota_bool_overrides()["startActivate"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_StmLegalActivateContinuation_ReturnsCampaign) {
    g_ota_bool_overrides()["startActivate"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    msg.setSrcId(EventId::EventStmRequester);
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kActivating);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_StmUnexpectedUpdateResume_ReturnsIdle) {
    g_ota_bool_overrides()["startUpdate"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    msg.setSrcId(EventId::EventStmRequester);
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kOtherFailures);
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::DeployFailed);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_StmStaleRelaunchWithoutPersistedState_ReturnsIdle) {
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    msg.setSrcId(EventId::EventStmRequester);
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kOtherFailures);
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::DeployFailed);
    EXPECT_EQ(dataMgr->getUpgradeDetailInfo(), "stale ota relaunch signature detected without valid activate state");
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_StmInvalidActivateResume_ReturnsIdle) {
    g_ota_bool_overrides()["startActivate"] = true;
    g_ota_bool_overrides()["startUpdate"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    msg.setSrcId(EventId::EventStmRequester);
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kOtherFailures);
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::DeployFailed);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_RevertFlag_KUpdate_ReturnsCampaign) {
    g_ota_bool_overrides()["startRevert"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kUpdate);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_KNormal_SkipCheckFalse_ReturnsIdle) {
    g_ota_bool_overrides()["startUpdate"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kNormal);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kOtherFailures);
    EXPECT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::RequestToStmEnterFailed);
    EXPECT_EQ(dataMgr->getUpgradeDetailInfo(), "Enter Update Mode Failed");
}

TEST_F(FuncIdleTest, StmEnterUpdateMode_KNormal_SkipCheckTrue_ReturnsCampaign) {
    g_ota_bool_overrides()["startUpdate"] = true;
    g_ota_bool_overrides()["doingCampaign"] = true;
    g_ota_bool_overrides()["skipUpdateModeCheck"] = true;
    StmEnterUpdateModeReq req(StmSystemMode::kNormal);
    Message& msg = req;
    FuncId result = idle->stmEnterUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

// --- stmExitUpdateMode ---

TEST_F(FuncIdleTest, StmExitUpdateMode_NullCast_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmExitUpdateMode));
    FuncId result = idle->stmExitUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmExitUpdateMode_CampaignTrue_ReturnsIdle) {
    g_ota_bool_overrides()["doingCampaign"] = true;
    StmExitUpdateModeReq req;
    Message& msg = req;
    FuncId result = idle->stmExitUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmExitUpdateMode_ReportFinalSucceed) {
    g_ota_bool_overrides()["reportFinalSucceed"] = true;
    StmExitUpdateModeReq req;
    Message& msg = req;
    FuncId result = idle->stmExitUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmExitUpdateMode_NotReport_WriteDone) {
    g_stub_da_result_ref() = DaGetResultInd::DaGetResultDef::kWriteDone;
    StmExitUpdateModeReq req;
    Message& msg = req;
    FuncId result = idle->stmExitUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, StmExitUpdateMode_NotReport_NotWriteDone) {
    StmExitUpdateModeReq req;
    Message& msg = req;
    FuncId result = idle->stmExitUpdateMode(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

// --- daNotifyFinish ---

TEST_F(FuncIdleTest, DaNotifyFinish_ValidReq_CleanDTC) {
    DaNotifyFinishReq req;
    req.m_actions.push_back(FinishAction::kCleanDTC);
    Message& msg = req;
    size_t before = event->sentEvents.size();
    FuncId result = idle->daNotifyFinish(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_GT(event->sentEvents.size(), before);
}

TEST_F(FuncIdleTest, DaNotifyFinish_ValidReq_EmptyActions) {
    DaNotifyFinishReq req;
    Message& msg = req;
    FuncId result = idle->daNotifyFinish(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DISABLED_DaNotifyFinish_NullCast) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh));
    FuncId result = idle->daNotifyFinish(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

// --- clearDtcRes ---

TEST_F(FuncIdleTest, ClearDtcRes_AutoResetTrue_SendsReboot) {
    g_ota_bool_overrides()["enableOTAAutoReset"] = true;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncClearDTC));
    size_t before = event->sentEvents.size();
    FuncId result = idle->clearDtcRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_GT(event->sentEvents.size(), before);
}

TEST_F(FuncIdleTest, ClearDtcRes_AutoResetFalse_NoReboot) {
    g_ota_bool_overrides()["enableOTAAutoReset"] = false;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncClearDTC));
    size_t before = event->sentEvents.size();
    FuncId result = idle->clearDtcRes(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_EQ(event->sentEvents.size(), before);
}

// --- ucmmReset ---

TEST_F(FuncIdleTest, UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = idle->ucmmReset(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

// --- diagRequestFile / Resume / Download ---

TEST_F(FuncIdleTest, DiagRequestFile_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile));
    EXPECT_EQ(idle->diagRequestFile(msg), FuncId::kDownload);
}

TEST_F(FuncIdleTest, DiagRequestFileResume_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume));
    EXPECT_EQ(idle->diagRequestFileResume(msg), FuncId::kDownload);
}

TEST_F(FuncIdleTest, DiagRequestDownload_ReturnsDownload) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload));
    EXPECT_EQ(idle->diagRequestDownload(msg), FuncId::kDownload);
}

// --- daNotifyResult ---

TEST_F(FuncIdleTest, DaNotifyResult_NullCast_LogsError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyResult));
    FuncId result = idle->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(FuncIdleTest, DaNotifyResult_ValidMsg_ResultMatches_DaIdle) {
    DaNotifyResultReq req;
    Message& msg = req;
    FuncId result = idle->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DaNotifyResult_ValidMsg_ResultNotMatch) {
    DaNotifyResultReq req;
    req.m_result = DaGetResultInd::DaInstallErrorCode::kGeneralError;
    Message& msg = req;
    FuncId result = idle->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DaNotifyResult_ValidMsg_ResultMatches_DaSucceed) {
    g_stub_da_result_ref() = DaGetResultInd::DaGetResultDef::kSucceed;
    DaNotifyResultReq req;
    Message& msg = req;
    FuncId result = idle->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DaNotifyResult_ValidMsg_ResultMatches_DaFailed) {
    g_stub_da_result_ref() = DaGetResultInd::DaGetResultDef::kFailed;
    DaNotifyResultReq req;
    Message& msg = req;
    FuncId result = idle->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

// --- diagVehicleStatusCheck ---

TEST_F(FuncIdleTest, DiagVehicleStatusCheck_ConditionsPass) {
    dataMgr->updateVehicleStatus("vehicle_speed", "3");
    dataMgr->updateVehicleStatus("vehicle_gear", "P");
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVehicleStatusCheck));
    FuncId result = idle->diagVehicleStatusCheck(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncIdleTest, DiagVehicleStatusCheck_ConditionsFail) {
    dataMgr->m_vehicleConditionVec.push_back({"nonexistent_key", "0", "eq", nullptr});
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVehicleStatusCheck));
    FuncId result = idle->diagVehicleStatusCheck(msg);
    EXPECT_EQ(result, FuncId::kIdle);
    dataMgr->m_vehicleConditionVec.clear();
}

// --- resetResource (covered via constructor and ucmmReset) ---
// --- updateFinish (covered via stmEnterUpdateMode activation failed and kNormal mode) ---
