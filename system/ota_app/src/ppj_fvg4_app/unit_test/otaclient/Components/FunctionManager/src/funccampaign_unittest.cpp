#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "funccampaign.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaseupdating.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaseactivate.hpp"
#include "campaignphaserevert.hpp"
#include "campaignphasefinish.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class FuncCampaignTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        campaign = std::make_unique<FuncCampaign>(*paraRef, *event, pkgMgr);
    }
    void TearDown() override {
        g_ota_reset_overrides();
        g_stub_da_result_ref() = DaGetResultInd::DaGetResultDef::kIdle;
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncCampaign> campaign;
};

TEST_F(FuncCampaignTest, Constructor_InitializesCheckPhase) {
    EXPECT_EQ(campaign->m_phaseId, PhaseId::kCheck);
    EXPECT_NE(campaign->m_phase, nullptr);
    EXPECT_EQ(campaign->getFuncId(), FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, Proc_UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = campaign->proc(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncCampaignTest, Proc_DaNotifyResult_Dispatches) {
    DaNotifyResultReq req;
    Message& msg = req;
    FuncId result = campaign->proc(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, Proc_UnknownMsg_DelegatesToPhase) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    FuncId result = campaign->proc(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, ChangePhase_ToIdle_ReturnsIdle) {
    FuncId result = campaign->changePhase(PhaseId::kIdle);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncCampaignTest, ChangePhase_ToCheck_AlreadyCheck_NoChange) {
    EXPECT_EQ(campaign->m_phaseId, PhaseId::kCheck);
    FuncId result = campaign->changePhase(PhaseId::kCheck);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_EQ(campaign->m_phaseId, PhaseId::kCheck);
}

TEST_F(FuncCampaignTest, ChangePhase_ToError_ReturnsCampaign) {
    FuncId result = campaign->changePhase(PhaseId::kError);
    EXPECT_EQ(result, FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, ChangePhase_ToVp_ChangesPhase) {
    FuncId result = campaign->changePhase(PhaseId::kVp);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_EQ(campaign->m_phaseId, PhaseId::kVp);
}

TEST_F(FuncCampaignTest, ChangePhase_ToSwp_ChangesPhase) {
    FuncId result = campaign->changePhase(PhaseId::kSwp);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_EQ(campaign->m_phaseId, PhaseId::kSwp);
}

TEST_F(FuncCampaignTest, BuildPhase_Check) {
    auto phase = campaign->buildPhase(PhaseId::kCheck);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Vp) {
    auto phase = campaign->buildPhase(PhaseId::kVp);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Swp) {
    auto phase = campaign->buildPhase(PhaseId::kSwp);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Updating) {
    auto phase = campaign->buildPhase(PhaseId::kUpdating);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Cancelling) {
    auto phase = campaign->buildPhase(PhaseId::kCancelling);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Activating) {
    auto phase = campaign->buildPhase(PhaseId::kActivating);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Reverting) {
    auto phase = campaign->buildPhase(PhaseId::kReverting);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Finishing) {
    auto phase = campaign->buildPhase(PhaseId::kFinishing);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Idle_ReturnsNull) {
    auto phase = campaign->buildPhase(PhaseId::kIdle);
    EXPECT_EQ(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Error_ReturnsNull) {
    auto phase = campaign->buildPhase(PhaseId::kError);
    EXPECT_EQ(phase, nullptr);
}

TEST_F(FuncCampaignTest, UcmmReset_ReturnsIdle) {
    Message msg;
    FuncId result = campaign->ucmmReset(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncCampaignTest, DaNotifyResult_InvalidMsg_LogsError) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyResult));
    FuncId result = campaign->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(FuncCampaignTest, DaNotifyResult_ValidMsg_ResultMatches) {
    DaNotifyResultReq req;
    Message& msg = req;
    FuncId result = campaign->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(FuncCampaignTest, DaNotifyResult_ValidMsg_ResultNotMatch) {
    DaNotifyResultReq req;
    req.m_result = DaGetResultInd::DaInstallErrorCode::kGeneralError;
    Message& msg = req;
    FuncId result = campaign->daNotifyResult(msg);
    EXPECT_EQ(result, FuncId::kCampaign);
    EXPECT_FALSE(event->sentEvents.empty());
}
