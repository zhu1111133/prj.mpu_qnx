#include <string>
#include <memory>
#include <vector>
#include <sstream>

#define private public
#define protected public

#include "campaignphasebase.hpp"

#undef private
#undef protected

#include <gtest/gtest.h>

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::com;

class TestPhase : public CampaignPhaseBase {
public:
    using CampaignPhaseBase::CampaignPhaseBase;
    PhaseId proc(Message&) override { return PhaseId::kIdle; }
};

class CampaignPhaseBaseTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<swupdate::log::Logger>();
        persist = std::make_shared<swupdate::per::Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persist);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persist, dataMgr);
        event = std::make_unique<StubEvent>();
        phase = std::make_unique<TestPhase>(*paraRef, PhaseId::kCheck, *event);
    }
    void TearDown() override {
        g_ota_reset_overrides();
    }
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    std::unique_ptr<TestPhase> phase;
};

TEST_F(CampaignPhaseBaseTest, Constructor_SetsPhaseId) {
    EXPECT_EQ(phase->m_phaseId, PhaseId::kCheck);
}

TEST_F(CampaignPhaseBaseTest, GetPhaseId_ReturnsCorrectId) {
    EXPECT_EQ(phase->getPhaseId(), PhaseId::kCheck);
}

TEST_F(CampaignPhaseBaseTest, Error_WithPrcReq_SendsResponse) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase->Error(msg);
    EXPECT_EQ(result, PhaseId::kError);
    EXPECT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseBaseTest, Error_WithNonPrcReq_NoSend) {
    size_t before = event->sentEvents.size();
    Message msg(MessageInfo(MsgType::kEvtInd, MsgId::kDaGetInfo));
    PhaseId result = phase->Error(msg);
    EXPECT_EQ(result, PhaseId::kError);
    EXPECT_EQ(event->sentEvents.size(), before);
}

TEST_F(CampaignPhaseBaseTest, NotifyProgress_SendsTwoEvents) {
    dataMgr->setUpgradeResult(UpgradeResultType::kInstalling);
    phase->notifyProgress();
    EXPECT_GE(event->sentEvents.size(), 2u);
}

TEST_F(CampaignPhaseBaseTest, GetCampaignHistoryRes_Success_ValidCast_ErrorCodeOk_ReturnsIdle) {
    FuncGetCampaignHistoryRes res;
    Message& msg = res;
    PhaseId result = phase->getCampaignHistoryRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhaseBaseTest, GetCampaignHistoryRes_Success_NullCast_ReturnsPhaseId) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory));
    PhaseId result = phase->getCampaignHistoryRes(msg);
    EXPECT_EQ(result, PhaseId::kCheck);
}

TEST_F(CampaignPhaseBaseTest, GetCampaignHistoryRes_Success_ErrorCodeNotOk_SetsErrorAndNotifies) {
    FuncGetCampaignHistoryRes res;
    res.m_failureError = ErrorCode::ActivationFailed;
    Message& msg = res;
    size_t before = event->sentEvents.size();
    PhaseId result = phase->getCampaignHistoryRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
    EXPECT_GT(event->sentEvents.size(), before);
}

TEST_F(CampaignPhaseBaseTest, GetCampaignHistoryRes_Error_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory), ErrorCode::OperationNotPermitted);
    PhaseId result = phase->getCampaignHistoryRes(msg);
    EXPECT_EQ(result, PhaseId::kIdle);
}

TEST_F(CampaignPhaseBaseTest, CleanCampaignFlags_NoThrow) {
    EXPECT_NO_THROW(phase->cleanCampaignFlags());
}
