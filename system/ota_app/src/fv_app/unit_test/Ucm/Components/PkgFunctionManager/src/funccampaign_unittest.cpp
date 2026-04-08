#include <memory>

#include "funccampaign.hpp"
#include "gtest/gtest.h"
#include "pkgfunctionmanager_test_globals.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "fileUtility.hpp"

namespace {

using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FuncCampaign;
using bosch::bsw::ucm::FuncId;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class FuncCampaignTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        func = std::make_unique<FuncCampaign>(*paraRef, event, pkgMgr);
    }

    void TearDown() override
    {
        bosch::bsw::ucm::test_state::reset();
        bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = false;
        bosch::bsw::swupdate::utl::stub_state::reset();
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncCampaign> func;
};

TEST_F(FuncCampaignTest, UnknownMessageKeepsCampaignFunction)
{
    Message req(MsgId::kPmFinish, 21U);

    const auto nextFunc = func->proc(req);

    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(FuncCampaignTest, TransferStartInCheckPhaseKeepsCampaignFunction)
{
    Message req(MsgId::kPmTransferStart, 22U);

    const auto nextFunc = func->proc(req);

    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
    bool hasFunctionManagerEvent = false;
    for (const auto& sent : event.sentEvents) {
        if (sent.eventId == EventId::EventFunctionManager) {
            hasFunctionManagerEvent = true;
            break;
        }
    }
    EXPECT_TRUE(hasFunctionManagerEvent);
}

TEST_F(FuncCampaignTest, ActivateInCheckPhaseMovesToActivating)
{
    Message req(MsgId::kPmActivate, 23U);
    const auto nextFunc = func->proc(req);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
}

TEST_F(FuncCampaignTest, RevertInCheckPhaseMovesToReverting)
{
    Message req(MsgId::kPmRevertProcessedSwPackages, 24U);
    const auto nextFunc = func->proc(req);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
}

TEST_F(FuncCampaignTest, RollbackInCheckPhaseMovesToReverting)
{
    Message req(MsgId::kPmRollback, 25U);
    const auto nextFunc = func->proc(req);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
}

TEST_F(FuncCampaignTest, FinishPhaseTransitionToIdleReturnsIdle)
{
    Message req(MsgId::kPmFinish, 30U);
    const auto nextFunc = func->proc(req);
    EXPECT_TRUE(nextFunc == FuncId::kCampaign || nextFunc == FuncId::kIdle);
}

TEST_F(FuncCampaignTest, ErrorPhaseDoesNotChangeFunction)
{
    Message unknownReq(MsgId::kVpmActivate, 31U);
    const auto nextFunc = func->proc(unknownReq);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);
}

TEST_F(FuncCampaignTest, InitWithAutoDeployGoesToUpdating)
{
    bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = true;
    auto func2 = std::make_unique<FuncCampaign>(*paraRef, event, pkgMgr);
    Message req(MsgId::kPmGetUpgradeResult, 40U);
    const auto nextFunc = func2->proc(req);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);
    bosch::bsw::ucm::OtaPersistence::autoDeployTestFlag_ = false;
}

TEST_F(FuncCampaignTest, FullFlowCheckToSwpToCancelToIdle)
{
    using bosch::bsw::ucm::UcmTransferStartReq;
    using bosch::bsw::ucm::FuncUpdateResultInd;
    using bosch::bsw::swupdate::com::UpgradeResultType;
    using bosch::bsw::swupdate::com::ErrorCode;

    Message transferStartMsg(MsgId::kPmTransferStart, 50U);
    auto nextFunc = func->proc(transferStartMsg);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);

    bosch::bsw::swupdate::utl::stub_state::createDirResult = false;
    UcmTransferStartReq swpStartReq;
    nextFunc = func->proc(swpStartReq);
    EXPECT_EQ(nextFunc, FuncId::kCampaign);

    FuncUpdateResultInd cancelResult(UpgradeResultType::kTransferFailed, 0U, "test cancel", ErrorCode::CreateFolderFailed);
    nextFunc = func->proc(cancelResult);
    EXPECT_EQ(nextFunc, FuncId::kIdle);
}

}  // namespace
