#include <memory>

#include "campaignphasebase.hpp"
#define private public
#include "campaignphasecancel.hpp"
#undef private
#include "message_fun.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::CampaignPhaseCancel;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FuncUpdateResultInd;
using bosch::bsw::ucm::PhaseId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::UpgradeResultType;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class CampaignPhaseCancelTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
};

TEST_F(CampaignPhaseCancelTest, ProcUnknownRequestFallsBackToError)
{
    CampaignPhaseCancel phase(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmActivate, 7U);

    const auto nextPhase = phase.proc(req);

    EXPECT_EQ(nextPhase, PhaseId::kError);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(CampaignPhaseCancelTest, ProcUpdateFinishUpdatesDataAndNotifiesProgress)
{
    CampaignPhaseCancel phase(*paraRef, event, pkgMgr);
    FuncUpdateResultInd ind(UpgradeResultType::kCloneFailed, 50U, "clone failed", ErrorCode::CloneFailed);

    const auto nextPhase = phase.proc(ind);

    EXPECT_EQ(nextPhase, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kCloneFailed);
    EXPECT_EQ(dataMgr->getErrorCode(), ErrorCode::CloneFailed);
    ASSERT_EQ(event.sentEvents.size(), 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

TEST_F(CampaignPhaseCancelTest, UpdateFinishWithNullCastStaysInDone)
{
    CampaignPhaseCancel phase(*paraRef, event, pkgMgr);
    Message msg(MsgId::kFuncUpdateResult, 10U);

    const auto nextPhase = phase.proc(msg);

    EXPECT_EQ(nextPhase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseCancelTest, UpdateFinishWithDifferentResults)
{
    CampaignPhaseCancel phase(*paraRef, event, pkgMgr);
    FuncUpdateResultInd ind(UpgradeResultType::kInstallFailed, 50U, "install failed", ErrorCode::ActivationFailed);
    const auto nextPhase = phase.proc(ind);
    EXPECT_EQ(nextPhase, PhaseId::kIdle);
    EXPECT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kInstallFailed);
    EXPECT_EQ(dataMgr->getErrorCode(), ErrorCode::ActivationFailed);
}

// 覆盖 if (msg.getMsgId() != MsgId::kFuncUpdateResult)
TEST_F(CampaignPhaseCancelTest, FuncUpdateResultIndWithWrongMsgId_ReturnsDone)
{
    CampaignPhaseCancel phase(*paraRef, event, pkgMgr);
    Message wrongMsg(MsgId::kFuncStartActivating, 300U); // 非 kFuncUpdateResult
    auto ret = phase.updateFinish(wrongMsg);
    EXPECT_EQ(ret, PhaseId::kIdle);
}
}  // namespace
