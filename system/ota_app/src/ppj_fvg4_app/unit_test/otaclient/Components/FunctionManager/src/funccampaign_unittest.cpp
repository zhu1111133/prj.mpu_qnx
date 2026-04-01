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
}

TEST_F(FuncCampaignTest, Proc_UcmmReset_ReturnsIdle) {
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kUcmmReset));
    FuncId result = campaign->proc(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncCampaignTest, ChangePhase_ToIdle_ReturnsIdle) {
    FuncId result = campaign->changePhase(PhaseId::kIdle);
    EXPECT_EQ(result, FuncId::kIdle);
}

TEST_F(FuncCampaignTest, BuildPhase_Check_ReturnsNonNull) {
    auto phase = campaign->buildPhase(PhaseId::kCheck);
    EXPECT_NE(phase, nullptr);
}

TEST_F(FuncCampaignTest, BuildPhase_Invalid_ReturnsNull) {
    auto phase = campaign->buildPhase(PhaseId::kIdle);
    EXPECT_EQ(phase, nullptr);
}

TEST_F(FuncCampaignTest, UcmmReset_ReturnsIdle) {
    Message msg;
    FuncId result = campaign->ucmmReset(msg);
    EXPECT_EQ(result, FuncId::kIdle);
}
