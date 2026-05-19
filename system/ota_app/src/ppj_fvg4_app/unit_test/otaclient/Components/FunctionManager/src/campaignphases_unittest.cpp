#include <string>
#include <memory>
#include <vector>
#include <sstream>
#include <fstream>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>

#define private public
#define protected public

#include "campaignphasecheck.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaseupdating.hpp"
#include "campaignphaseactivate.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaserevert.hpp"
#include "campaignphasefinish.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

namespace {
int g_sync_system_ret = 0;
}

extern "C" int system(const char* cmd)
{
    if (cmd != nullptr && std::strcmp(cmd, "sync") == 0) {
        return g_sync_system_ret;
    }
    return 0;
}

class CampaignPhasesTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
    }
    void TearDown() override {
        g_sync_system_ret = 0;
        g_ota_reset_overrides();
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
};

// =============================================================================
// CampaignPhaseUpdating tests (campaignphaseupdating.cpp, 131 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Updating_Constructor) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseUpdating::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kUpdating);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Updating_Proc_KnownMsg) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    FuncStartUpdatingInd startMsg;
    Message& msg = startMsg;
    msg.setSrcId(EventId::EventFunctionManager);
    PhaseId result = phase.proc(msg);
    EXPECT_NE(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Updating_Proc_UnknownMsg) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Updating_ChangeSts_Mapped) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseUpdating::StsId::kCancelling);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Updating_ChangeSts_Unmapped) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseUpdating::StsId::kUpdating);
    EXPECT_EQ(result, PhaseId::kUpdating);
}

TEST_F(CampaignPhasesTest, Updating_StartUpdating_DoingCampaignFalse) {
    g_ota_bool_overrides()["doingCampaign"] = false;
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncStartUpdatingInd startMsg;
    Message& msg = startMsg;
    PhaseId result = phase.startUpdating(msg);
    EXPECT_NE(result, PhaseId::kIdle);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Updating_StartUpdating_DoingCampaignTrue) {
    g_ota_bool_overrides()["doingCampaign"] = true;
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncStartUpdatingInd startMsg;
    Message& msg = startMsg;
    PhaseId result = phase.startUpdating(msg);
    EXPECT_NE(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Updating_UpdateFailed) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmCancellingUpdateInd cancelMsg;
    Message& msg = cancelMsg;
    PhaseId result = phase.updateFailed(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Updating_UpdateFinish_ValidCast_ResultTrue) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    UcmmUpdateFinishReq finishMsg(true, false);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Updating_UpdateFinish_ResultFalse_NeedGetErrorCode) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmUpdateFinishReq finishMsg(false, true);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kUpdating);
}

TEST_F(CampaignPhasesTest, Updating_UpdateFinish_NullCast) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Updating_CancelAsRevert) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmCancelAsRevertInd revertMsg;
    Message& msg = revertMsg;
    PhaseId result = phase.cancelAsRevert(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

// =============================================================================
// CampaignPhaseVp tests
// =============================================================================

TEST_F(CampaignPhasesTest, Vp_UpdateFinish_ValidCast_CancelsWithTransferFailed) {
    CampaignPhaseVp phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmUpdateFinishReq finishMsg(true, false);
    finishMsg.setSeqId(77);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseVp::StsId::kCancelling);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, EventId::EventFunctionManager);
    const auto* const ind = dynamic_cast<const FuncUpdateResultInd*>(event->lastMsg.get());
    ASSERT_NE(ind, nullptr);
    EXPECT_EQ(ind->getResult(), UpgradeResultType::kTransferFailed);
    EXPECT_EQ(ind->getCode(), ErrorCode::TransferFailed);
    EXPECT_EQ(ind->getInfo(), "unexpected update finish during vehicle package transfer");
}

TEST_F(CampaignPhasesTest, Vp_UpdateFinish_NullCast) {
    CampaignPhaseVp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

// =============================================================================
// CampaignPhaseSwp tests (campaignphaseswp.cpp, 179 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Swp_Constructor_AndDestructor) {
    {
        CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
        EXPECT_EQ(phase.m_stsId, CampaignPhaseSwp::StsId::kIdle);
        EXPECT_EQ(phase.getPhaseId(), PhaseId::kSwp);
    }
}

TEST_F(CampaignPhasesTest, Swp_Proc_KnownMsg) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    UcmmSoftwarePackageTransferReq reqMsg("test_sw");
    Message& msg = reqMsg;
    PhaseId result = phase.proc(msg);
    EXPECT_NE(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Swp_Proc_UnknownMsg) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Swp_ChangeSts_Mapped) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseSwp::StsId::kDone);
    EXPECT_EQ(result, PhaseId::kUpdating);
}

TEST_F(CampaignPhasesTest, Swp_ChangeSts_Unmapped) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseSwp::StsId::kChecking);
    EXPECT_EQ(result, PhaseId::kSwp);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataReq_ValidCast_PkgExists) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    PkgInfoTar* raw = new PkgInfoTar(*paraRef, "/tmp/test_sw_pkg");
    pkgMgr->m_pkgInfoMap["test_sw"] = PkgInfo::Ptr(raw);
    event->sentEvents.clear();
    UcmmSoftwarePackageTransferReq reqMsg("test_sw");
    Message& msg = reqMsg;
    PhaseId result = phase.transferSoftwarePackageDataReq(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataReq_NullCast) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmSoftwarePackageTransfer));
    PhaseId result = phase.transferSoftwarePackageDataReq(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataReq_PkgNull) {
    swupdate::com::g_stub_file_exists_ref() = false;
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    UcmmSoftwarePackageTransferReq reqMsg("nonexistent_sw");
    Message& msg = reqMsg;
    PhaseId result = phase.transferSoftwarePackageDataReq(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
    swupdate::com::g_stub_file_exists_ref() = true;
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataRes_Success_ValidCast_PkgValid) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    PkgInfoTar* raw = new PkgInfoTar(*paraRef, "/tmp/test_sw_pkg");
    auto pkgPtr = std::shared_ptr<PkgInfo>(raw);
    pkgMgr->m_pkgInfoMap["test_sw_pkg"] = pkgPtr;
    FuncTransferSoftwarePackageDataRes resMsg(pkgPtr);
    Message& msg = resMsg;
    PhaseId result = phase.transferSoftwarePackageDataRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataRes_Success_NullCast) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferSoftwarePackageData));
    PhaseId result = phase.transferSoftwarePackageDataRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataRes_Success_PkgNull) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    FuncTransferSoftwarePackageDataRes resMsg(nullptr);
    Message& msg = resMsg;
    PhaseId result = phase.transferSoftwarePackageDataRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_TransferSoftwarePackageDataRes_Error) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    FuncTransferSoftwarePackageDataRes resMsg;
    resMsg.setErrCode(ErrorCode::TransferFailed);
    Message& msg = resMsg;
    PhaseId result = phase.transferSoftwarePackageDataRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Swp_StartUpdating) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmStartUpdating));
    PhaseId result = phase.startUpdating(msg);
    EXPECT_EQ(result, PhaseId::kUpdating);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Swp_UpdateFinish_ValidCast_CancelsWithTransferFailed) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmUpdateFinishReq finishMsg(true, false);
    finishMsg.setSeqId(78);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseSwp::StsId::kCancelling);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, EventId::EventFunctionManager);
    const auto* const ind = dynamic_cast<const FuncUpdateResultInd*>(event->lastMsg.get());
    ASSERT_NE(ind, nullptr);
    EXPECT_EQ(ind->getResult(), UpgradeResultType::kTransferFailed);
    EXPECT_EQ(ind->getCode(), ErrorCode::TransferFailed);
    EXPECT_EQ(ind->getInfo(), "unexpected update finish during software package transfer");
}

TEST_F(CampaignPhasesTest, Swp_UpdateFinish_NullCast) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

// =============================================================================
// CampaignPhaseCancel tests (campaignphasecancel.cpp, 123 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Cancel_Constructor) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kCancelling);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseCancel::StsId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_Proc_KnownMsg) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    UcmmUpdateFinishReq finishMsg(true, false);
    Message& msg = finishMsg;
    PhaseId result = phase.proc(msg);
    EXPECT_NE(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Cancel_Proc_UnknownMsg) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Cancel_ChangeSts_Mapped) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseCancel::StsId::kDone);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_ChangeSts_Unmapped) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(static_cast<CampaignPhaseCancel::StsId>(99));
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Cancel_UpdateFinish_ValidCast) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    UcmmUpdateFinishReq finishMsg(false, false);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_UpdateFinish_NullCast) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_UpdateResult_ValidCast) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    FuncUpdateResultInd resultMsg(UpgradeResultType::kActivateFailed, "fail info", ErrorCode::ActivationFailed);
    Message& msg = resultMsg;
    PhaseId result = phase.updateResult(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_UpdateResult_NullCast) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult));
    PhaseId result = phase.updateResult(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Cancel_Cleanup) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    EXPECT_NO_THROW(phase.cleanup());
}

// =============================================================================
// CampaignPhaseCheck tests (campaignphasecheck.cpp, 490 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Check_Constructor) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseCheck::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_Proc_KnownMsg_Idle) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Check_Proc_KnownMsg_Checking) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Check_Proc_UnknownMsg) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Check_ChangeSts_Mapped) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseCheck::StsId::kCancelling);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_ChangeSts_Unmapped) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseCheck::StsId::kChecking);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_DaUpgradeStart_VersionCheckTrue) {
    g_ota_bool_overrides()["versionCheckSwitch"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    DaUpgradeStartReq startMsg;
    Message& msg = startMsg;
    PhaseId result = phase.daUpgradeStart(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Check_DaUpgradeStart_VersionCheckFalse) {
    g_ota_bool_overrides()["versionCheckSwitch"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    DaUpgradeStartReq startMsg;
    Message& msg = startMsg;
    PhaseId result = phase.daUpgradeStart(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_DiagUpgradeStart) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    DiagUpgradeStartReq diagMsg;
    Message& msg = diagMsg;
    PhaseId result = phase.diagUpgradeStart(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckReq) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart));
    PhaseId result = phase.vehicleStatusCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Check_GetVariantInfoRes_Success_ValidCast_VersionPass) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    pkgMgr->m_config.ecuSoftwareVer = "1.0.0";
    FuncGetVariantInfoRes resMsg;
    Message& msg = resMsg;
    PhaseId result = phase.getVariantInfoRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_GetVariantInfoRes_Success_ValidCast_VersionFail) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    // ecuSoftwareVer must be LOWER than boardSoftwareVer ("1.0.0") to trigger failure
    pkgMgr->m_config.ecuSoftwareVer = "00.00.01";
    FuncGetVariantInfoRes resMsg;
    Message& msg = resMsg;
    PhaseId result = phase.getVariantInfoRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_GetVariantInfoRes_Success_NullCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo));
    PhaseId result = phase.getVariantInfoRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_GetVariantInfoRes_Error) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    FuncGetVariantInfoRes resMsg;
    resMsg.setErrCode(ErrorCode::VersionCheckFailed);
    Message& msg = resMsg;
    PhaseId result = phase.getVariantInfoRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Success_ConditionMet_VerifySignFalse) {
    g_ota_bool_overrides()["checkVehicleConditionIndependently"] = false;
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    g_ota_bool_overrides()["skipCheckVehicleCondition"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "3");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    VectorVehicleData vd = {{ota_const::VEHICLE_SPEED, "3"}, {ota_const::VEHICLE_GEAR, "P"}};
    FuncGetVehicleStatusRes resMsg(vd);
    Message& msg = resMsg;
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Success_VerifySignTrue) {
    g_ota_bool_overrides()["checkVehicleConditionIndependently"] = true;
    g_ota_bool_overrides()["verifySignIndependently"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    FuncGetVehicleStatusRes resMsg;
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Success_ConditionFails) {
    g_ota_bool_overrides()["checkVehicleConditionIndependently"] = false;
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    g_ota_bool_overrides()["skipCheckVehicleCondition"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "100");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "D");
    FuncGetVehicleStatusRes resMsg({{ota_const::VEHICLE_SPEED, "100"}, {ota_const::VEHICLE_GEAR, "D"}});
    Message& msg = resMsg;
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Success_NullCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVehicleStatus));
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Error) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    FuncGetVehicleStatusRes resMsg;
    resMsg.setErrCode(ErrorCode::OperationNotPermitted);
    Message& msg = resMsg;
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_Rescue) {
    g_ota_bool_overrides()["checkVehicleConditionIndependently"] = false;
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    g_ota_bool_overrides()["skipCheckVehicleCondition"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    dataMgr->setRescue(true);
    FuncGetVehicleStatusRes resMsg;
    Message& msg = resMsg;
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_VehicleStatusCheckRes_SkipCheckVehicleCondition) {
    g_ota_bool_overrides()["checkVehicleConditionIndependently"] = false;
    g_ota_bool_overrides()["skipCheckVehicleCondition"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    event->sentEvents.clear();
    FuncGetVehicleStatusRes resMsg;
    Message& msg = resMsg;
    PhaseId result = phase.vehicleStatusCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Success_IsSeries_ConditionsPass) {
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "3");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "P");
    SecurityLifeCycleRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Success_IsSeries_ConditionsFail) {
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_SPEED, "100");
    dataMgr->updateVehicleStatus(ota_const::VEHICLE_GEAR, "D");
    SecurityLifeCycleRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Success_NotSeries) {
    g_ota_bool_overrides()["verifySignIndependently"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityLifeCycleRes resMsg(false);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Success_NullCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kSecurityLifeCycle));
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Error) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityLifeCycleRes resMsg(false);
    resMsg.setErrCode(ErrorCode::AuthenticationFailed);
    Message& msg = resMsg;
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_SecurityLifeCycleRes_Success_VerifySignTrue) {
    g_ota_bool_overrides()["verifySignIndependently"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityLifeCycleRes resMsg(false);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.securityLifeCycleRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_SystemModeChangeRes_Success) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kModeChange;
    event->sentEvents.clear();
    FuncSystemModeChangeRes resMsg;
    Message& msg = resMsg;
    PhaseId result = phase.systemModeChangeRes(msg);
    EXPECT_EQ(result, PhaseId::kVp);
}

TEST_F(CampaignPhasesTest, Check_SystemModeChangeRes_Error) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kModeChange;
    FuncSystemModeChangeRes resMsg;
    resMsg.setErrCode(ErrorCode::OperationNotPermitted);
    Message& msg = resMsg;
    PhaseId result = phase.systemModeChangeRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_PostStatusCheckReq_UpdateFlagTrue) {
    g_ota_bool_overrides()["startUpdate"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode));
    PhaseId result = phase.postStatusCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kVp);
}

TEST_F(CampaignPhasesTest, Check_PostStatusCheckReq_RevertFlagTrue) {
    g_ota_bool_overrides()["startUpdate"] = false;
    g_ota_bool_overrides()["startRevert"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode));
    PhaseId result = phase.postStatusCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
}

TEST_F(CampaignPhasesTest, Check_PostStatusCheckReq_ActivateFlagTrue) {
    g_ota_bool_overrides()["startUpdate"] = false;
    g_ota_bool_overrides()["startRevert"] = false;
    g_ota_bool_overrides()["startActivate"] = true;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode));
    PhaseId result = phase.postStatusCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Check_PostStatusCheckReq_AllFalse) {
    g_ota_bool_overrides()["startUpdate"] = false;
    g_ota_bool_overrides()["startRevert"] = false;
    g_ota_bool_overrides()["startActivate"] = false;
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmEnterUpdateMode));
    PhaseId result = phase.postStatusCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_RestoreUpdateCampaign) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kStmExitUpdateMode));
    PhaseId result = phase.restoreUpdateCampaign(msg);
    EXPECT_EQ(result, PhaseId::kVp);
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckReq_ValidCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kIdle;
    std::remove(ota_paths::SIGNATURE_PATH.c_str());
    Vector<UInt8> sigData = {0x01, 0x02, 0x03};
    DiagVerifyReq reqMsg(sigData);
    Message& msg = reqMsg;
    event->sentEvents.clear();
    PhaseId result = phase.verifyCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
    EXPECT_FALSE(event->sentEvents.empty());
    std::remove(ota_paths::SIGNATURE_PATH.c_str());
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckReq_NullCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck));
    msg.setSrcId(EventId::EventDiagProvider);
    PhaseId result = phase.verifyCheckReq(msg);
    EXPECT_NE(result, PhaseId::kCheck);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckReq_FstreamNotOpen) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kIdle;
    ::mkdir(ota_paths::SIGNATURE_PATH.c_str(), 0755);
    Vector<UInt8> sigData = {0x01, 0x02};
    DiagVerifyReq reqMsg(sigData);
    Message& msg = reqMsg;
    PhaseId result = phase.verifyCheckReq(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    ::rmdir(ota_paths::SIGNATURE_PATH.c_str());
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckRes_Success_kDOIP) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityCheckRes resMsg(true, SecurityUpdateType::kDOIP, "hash123");
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.verifyCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckRes_Success_kOTA_ResultTrue) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityCheckRes resMsg(true, SecurityUpdateType::kOTA, "hash456");
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.verifyCheckRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckRes_Success_kOTA_ResultFalse) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityCheckRes resMsg(false, SecurityUpdateType::kOTA, "");
    Message& msg = resMsg;
    PhaseId result = phase.verifyCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckRes_Success_NullCast) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kSecurityCheck));
    PhaseId result = phase.verifyCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_VerifyCheckRes_Error) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseCheck::StsId::kChecking;
    SecurityCheckRes resMsg(false, SecurityUpdateType::kOTA, "");
    resMsg.setErrCode(ErrorCode::AuthenticationFailed);
    Message& msg = resMsg;
    PhaseId result = phase.verifyCheckRes(msg);
    EXPECT_EQ(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Check_SetFingerInfo) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    EXPECT_NO_THROW(phase.setFingerInfo());
}

// =============================================================================
// CampaignPhaseActivate tests (campaignphaseactivate.cpp, 186 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Activate_Constructor) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kActivating);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Activate_Proc_KnownMsg) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Activate_Proc_UnknownMsg_Working) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseActivate::StsId::kWorking;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Activate_ChangeSts_Mapped) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseActivate::StsId::kDone);
    EXPECT_EQ(result, PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Activate_ChangeSts_Unmapped) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseActivate::StsId::kWorking);
    EXPECT_EQ(result, PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Activate_UpdateFinish_ValidCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    UcmmUpdateFinishReq finishMsg(true, false);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_NE(result, PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Activate_UpdateFinish_NullCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Activate_FinishResult_ResultTrue) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    auto stsId = phase.finishResult(true, false, 0);
    EXPECT_EQ(stsId, CampaignPhaseActivate::StsId::kDone);
}

TEST_F(CampaignPhasesTest, Activate_FinishResult_ResultFalse_NeedGetErrorCode) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    auto stsId = phase.finishResult(false, true, 0);
    EXPECT_EQ(stsId, CampaignPhaseActivate::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Activate_StartActivating_DoingCampaignTrue) {
    g_ota_bool_overrides()["doingCampaign"] = true;
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating));
    PhaseId result = phase.startActivating(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Activate_StartActivating_DoingCampaignFalse) {
    g_ota_bool_overrides()["doingCampaign"] = false;
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating));
    PhaseId result = phase.startActivating(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Activate_ActivateRes_Succeed_ChainA) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "A";
    FuncActivateRes resMsg(FuncActivateRes::ActivateResult::kSucceed);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.activateRes(msg);
    EXPECT_EQ(result, PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Activate_ActivateRes_Succeed_ChainB) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "B";
    FuncActivateRes resMsg(FuncActivateRes::ActivateResult::kSucceed);
    Message& msg = resMsg;
    PhaseId result = phase.activateRes(msg);
    EXPECT_EQ(result, PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Activate_ActivateRes_Failed_EnableRollback) {
    g_ota_bool_overrides()["enableRollback"] = true;
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    FuncActivateRes resMsg(FuncActivateRes::ActivateResult::kFailed);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.activateRes(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    bool sentRestoreBootChain = false;
    for (const auto& sent : event->sentEvents) {
        if (sent.eventId == EventId::EventBootChainProvider) {
            sentRestoreBootChain = true;
            break;
        }
    }
    EXPECT_TRUE(sentRestoreBootChain);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Activate_ActivateRes_Failed_NoRollback) {
    g_ota_bool_overrides()["enableRollback"] = false;
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    FuncActivateRes resMsg(FuncActivateRes::ActivateResult::kFailed);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.activateRes(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    bool sentRestoreBootChain = false;
    for (const auto& sent : event->sentEvents) {
        if (sent.eventId == EventId::EventBootChainProvider) {
            sentRestoreBootChain = true;
            break;
        }
    }
    EXPECT_TRUE(sentRestoreBootChain);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Activate_ActivateRes_NullCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncActivate));
    PhaseId result = phase.activateRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Activate_GetActiveBootChainRes_ValidCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncGetActiveBootChainRes resMsg("A");
    Message& msg = resMsg;
    PhaseId result = phase.getActiveBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    EXPECT_EQ(phase.m_activeBootChain, "A");
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Activate_GetActiveBootChainRes_NullCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetActiveBootChain));
    PhaseId result = phase.getActiveBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Activate_RestoreBootChainRes_Success) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    FuncRestoreBootChainRes resMsg(true);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.restoreBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kActivateFailed);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->sentEvents.back().eventId, EventId::EventUcmmRequester);
    EXPECT_EQ(event->lastMsg->getMsgId(), MsgId::kFuncGetCampaignHistory);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Activate_RestoreBootChainRes_Failed) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    FuncRestoreBootChainRes resMsg(false);
    Message& msg = resMsg;
    event->sentEvents.clear();
    PhaseId result = phase.restoreBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kActivating);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kActivateFailed);
    ASSERT_NE(event->lastMsg, nullptr);
    EXPECT_EQ(event->sentEvents.back().eventId, EventId::EventUcmmRequester);
    EXPECT_EQ(event->lastMsg->getMsgId(), MsgId::kFuncGetCampaignHistory);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Activate_RestoreBootChainRes_NullCast) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncRestoreBootChain));
    PhaseId result = phase.restoreBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

// =============================================================================
// CampaignPhaseRevert tests (campaignphaserevert.cpp, 231 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Revert_Constructor) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseRevert::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kReverting);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Revert_Proc_KnownMsg) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Revert_Proc_UnknownMsg_Working) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseRevert::StsId::kWorking;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Revert_ChangeSts_Mapped) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseRevert::StsId::kDone);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_ChangeSts_Unmapped) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseRevert::StsId::kWorking);
    EXPECT_EQ(result, PhaseId::kReverting);
}

TEST_F(CampaignPhasesTest, Revert_UpdateFinish_ValidCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    UcmmUpdateFinishReq finishMsg(true, false);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_UpdateFinish_NullCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
}

TEST_F(CampaignPhasesTest, Revert_FinishResult_ResultTrue) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    auto stsId = phase.finishResult(true, false, 0);
    EXPECT_EQ(stsId, CampaignPhaseRevert::StsId::kDone);
}

TEST_F(CampaignPhasesTest, Revert_FinishResult_ResultFalse_NeedGetErrorCode) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    auto stsId = phase.finishResult(false, true, 0);
    EXPECT_EQ(stsId, CampaignPhaseRevert::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Revert_StartRollbacking) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartRollbacking));
    PhaseId result = phase.startRollbacking(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Revert_StartReverting) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartReverting));
    PhaseId result = phase.startReverting(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRollbackRes_ValidCast_ResultTrue) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncCancelAsRollbackRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRollbackRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRollbackRes_ValidCast_ResultFalse) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    FuncCancelAsRollbackRes resMsg(false);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRollbackRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRollbackRes_NullCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback));
    PhaseId result = phase.cancelAsRollbackRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_ValidCast_ResultTrue_ChainA) {
    g_ota_bool_overrides()["rebootIndependentlyAfterUpdate"] = false;
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "A";
    event->sentEvents.clear();
    FuncCancelAsRevertRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_ValidCast_ResultTrue_ChainB) {
    g_ota_bool_overrides()["rebootIndependentlyAfterUpdate"] = false;
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "B";
    FuncCancelAsRevertRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_ValidCast_ResultTrue_ShouldRebootTrue) {
    g_ota_bool_overrides()["rebootIndependentlyAfterUpdate"] = false;
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "A";
    event->sentEvents.clear();
    FuncCancelAsRevertRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    bool hasRebootEvent = false;
    for (auto& e : event->sentEvents) {
        if (e.eventId == EventId::EventStmRequester) {
            hasRebootEvent = true;
        }
    }
    EXPECT_TRUE(hasRebootEvent);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_ValidCast_ResultTrue_ShouldRebootFalse) {
    g_ota_bool_overrides()["rebootIndependentlyAfterUpdate"] = true;
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    phase.m_activeBootChain = "A";
    event->sentEvents.clear();
    FuncCancelAsRevertRes resMsg(true);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_ValidCast_ResultFalse) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncCancelAsRevertRes resMsg(false);
    Message& msg = resMsg;
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_NE(result, PhaseId::kCancelling);
}

TEST_F(CampaignPhasesTest, Revert_CancelAsRevertRes_NullCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert));
    PhaseId result = phase.cancelAsRevertRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Revert_GetActiveBootChainRes_ValidCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncGetActiveBootChainRes resMsg("B");
    Message& msg = resMsg;
    PhaseId result = phase.getActiveBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
    EXPECT_EQ(phase.m_activeBootChain, "B");
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Revert_GetActiveBootChainRes_NullCast) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetActiveBootChain));
    PhaseId result = phase.getActiveBootChainRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

// =============================================================================
// CampaignPhaseFinish tests (campaignphasefinish.cpp, 197 lines)
// =============================================================================

TEST_F(CampaignPhasesTest, Finish_Constructor) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseFinish::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kFinishing);
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhasesTest, Finish_Proc_KnownMsg) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Finish_Proc_UnknownMsg_Working) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    phase.m_stsId = CampaignPhaseFinish::StsId::kWorking;
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

TEST_F(CampaignPhasesTest, Finish_ChangeSts_Mapped) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseFinish::StsId::kDone);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Finish_ChangeSts_Unmapped) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    PhaseId result = phase.changeSts(CampaignPhaseFinish::StsId::kWorking);
    EXPECT_EQ(result, PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Finish_UpdateFinish_ValidCast) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    UcmmUpdateFinishReq finishMsg(true, false);
    Message& msg = finishMsg;
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Finish_UpdateFinish_NullCast) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish));
    PhaseId result = phase.updateFinish(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Finish_FinishResult_ResultTrue) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    auto stsId = phase.finishResult(true, false, 0);
    EXPECT_EQ(stsId, CampaignPhaseFinish::StsId::kDone);
}

TEST_F(CampaignPhasesTest, Finish_FinishResult_ResultFalse_NeedGetErrorCode) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    auto stsId = phase.finishResult(false, true, 0);
    EXPECT_EQ(stsId, CampaignPhaseFinish::StsId::kWorking);
}

TEST_F(CampaignPhasesTest, Finish_StartFinishing_AutoFinishTrue) {
    g_ota_bool_overrides()["autoFinish"] = true;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing));
    PhaseId result = phase.startFinishing(msg);
    EXPECT_EQ(result, PhaseId::kFinishing);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Finish_StartFinishing_AutoFinishFalse) {
    g_ota_bool_overrides()["autoFinish"] = false;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing));
    PhaseId result = phase.startFinishing(msg);
    EXPECT_EQ(result, PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Finish_FinishAndReboot) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaFinishAndReboot));
    PhaseId result = phase.finishAndReboot(msg);
    EXPECT_EQ(result, PhaseId::kFinishing);
    EXPECT_TRUE(phase.m_rebootByDa);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Finish_ChangeBootChainAndRollback) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaChangeBootChain));
    PhaseId result = phase.changeBootChainAndRollback(msg);
    EXPECT_EQ(result, PhaseId::kReverting);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_NullCast) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncFinish));
    PhaseId result = phase.finishRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_Succeed_ShouldReboot) {
    g_sync_system_ret = 0;
    g_ota_bool_overrides()["rebootAfterActivate"] = true;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    phase.m_rebootByDa = false;
    event->sentEvents.clear();
    FuncFinishRes resMsg(FuncFinishRes::FinishResult::kSucceed);
    Message& msg = resMsg;
    PhaseId result = phase.finishRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kCloneSucceed);
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_Succeed_RebootByDa) {
    g_sync_system_ret = 0;
    g_ota_bool_overrides()["rebootAfterActivate"] = false;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    phase.m_rebootByDa = true;
    event->sentEvents.clear();
    FuncFinishRes resMsg(FuncFinishRes::FinishResult::kSucceed);
    Message& msg = resMsg;
    PhaseId result = phase.finishRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kCloneSucceed);
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_Succeed_NeitherReboot) {
    g_sync_system_ret = 0;
    g_ota_bool_overrides()["rebootAfterActivate"] = false;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    phase.m_rebootByDa = false;
    event->sentEvents.clear();
    FuncFinishRes resMsg(FuncFinishRes::FinishResult::kSucceed);
    Message& msg = resMsg;
    PhaseId result = phase.finishRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kCloneSucceed);
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_Succeed_SyncFailed_DegradeToCloneFailed) {
    g_sync_system_ret = 1;
    g_ota_bool_overrides()["rebootAfterActivate"] = true;
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    phase.m_rebootByDa = true;
    event->sentEvents.clear();

    FuncFinishRes resMsg(FuncFinishRes::FinishResult::kSucceed);
    Message& msg = resMsg;
    PhaseId result = phase.finishRes(msg);

    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kCloneFailed);
    for (const auto& record : event->sentEvents) {
        EXPECT_NE(record.eventId, EventId::EventStmRequester);
    }
}

TEST_F(CampaignPhasesTest, Finish_FinishRes_Failed) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    event->sentEvents.clear();
    FuncFinishRes resMsg(FuncFinishRes::FinishResult::kFailed);
    Message& msg = resMsg;
    PhaseId result = phase.finishRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}
