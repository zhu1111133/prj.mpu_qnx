#include <string>
#include <memory>
#include <vector>
#include <sstream>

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
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persist;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<StubEvent> event;
    PkgMgr::Ptr pkgMgr;
};

// --- CampaignPhaseCheck ---
TEST_F(CampaignPhasesTest, Check_Constructor_DefaultIdle) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseCheck::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kCheck);
}

TEST_F(CampaignPhasesTest, Check_Proc_Error_InIdle) {
    CampaignPhaseCheck phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseVp ---
TEST_F(CampaignPhasesTest, Vp_Constructor_DefaultIdle) {
    CampaignPhaseVp phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseVp::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kVp);
}

TEST_F(CampaignPhasesTest, Vp_Proc_Error_InIdle) {
    CampaignPhaseVp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseSwp ---
TEST_F(CampaignPhasesTest, Swp_Constructor_DefaultIdle) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseSwp::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kSwp);
}

TEST_F(CampaignPhasesTest, Swp_Proc_Error_InIdle) {
    CampaignPhaseSwp phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseUpdating ---
TEST_F(CampaignPhasesTest, Updating_Constructor_DefaultIdle) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseUpdating::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kUpdating);
}

TEST_F(CampaignPhasesTest, Updating_Proc_Error_InIdle) {
    CampaignPhaseUpdating phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseActivate ---
TEST_F(CampaignPhasesTest, Activate_Constructor_DefaultIdle) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseActivate::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kActivating);
}

TEST_F(CampaignPhasesTest, Activate_Proc_Error_InIdle) {
    CampaignPhaseActivate phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseCancel ---
TEST_F(CampaignPhasesTest, Cancel_Constructor_DefaultIdle) {
    CampaignPhaseCancel phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kCancelling);
}

// --- CampaignPhaseRevert ---
TEST_F(CampaignPhasesTest, Revert_Constructor_DefaultIdle) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseRevert::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kReverting);
}

TEST_F(CampaignPhasesTest, Revert_Proc_Error_InIdle) {
    CampaignPhaseRevert phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}

// --- CampaignPhaseFinish ---
TEST_F(CampaignPhasesTest, Finish_Constructor_DefaultIdle) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    EXPECT_EQ(phase.m_stsId, CampaignPhaseFinish::StsId::kIdle);
    EXPECT_EQ(phase.getPhaseId(), PhaseId::kFinishing);
}

TEST_F(CampaignPhasesTest, Finish_Proc_Error_InIdle) {
    CampaignPhaseFinish phase(*paraRef, *event, pkgMgr);
    Message msg(MessageInfo(MsgType::kPrcReq, MsgId::kError));
    msg.setSrcId(EventId::EventDaProvider);
    PhaseId result = phase.proc(msg);
    EXPECT_EQ(result, PhaseId::kError);
}
