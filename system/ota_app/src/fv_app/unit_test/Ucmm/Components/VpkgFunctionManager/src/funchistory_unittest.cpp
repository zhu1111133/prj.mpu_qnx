#include <memory>

#include "funchistory.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucmm::ARATypes::CampaignHistoryType;
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::FuncHistory;
using bosch::bsw::ucmm::FuncId;
using bosch::bsw::ucmm::UcmGetHistoryReq;
using bosch::bsw::ucmm::UcmGetHistoryRes;
using bosch::bsw::ucmm::VpmGetCampaignHistoryReq;
using bosch::bsw::ucmm::VpmGetCampaignHistoryRes;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::Logger;

class FuncHistoryTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        func = std::make_unique<FuncHistory>(*paraRef, event);
    }

    Event event;
    Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<FuncHistory> func;
};

TEST_F(FuncHistoryTest, VpmGetCampaignHistoryForwardsToUcmRequester)
{
    VpmGetCampaignHistoryReq req(10U, 20U);
    req.setSeqId(42U);

    EXPECT_EQ(func->proc(req), FuncId::kHistory);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmRequester1);
    EXPECT_NE(dynamic_cast<UcmGetHistoryReq*>(event.sentEvents.back().message.get()), nullptr);
}

TEST_F(FuncHistoryTest, UnknownMessageFallsBackToError)
{
    using bosch::bsw::swupdate::com::Message;
    using bosch::bsw::swupdate::com::MsgId;
    Message msg(MsgId::kPmFinish, 5U);

    EXPECT_EQ(func->proc(msg), FuncId::kError);
}

TEST_F(FuncHistoryTest, VpmGetCampaignHistoryWithNullCastReturnsIdle)
{
    using bosch::bsw::swupdate::com::Message;
    using bosch::bsw::swupdate::com::MsgId;
    using bosch::bsw::swupdate::com::MsgType;
    Message msg(MsgType::kError, MsgId::kVpmGetCampaignHistory, 3U);

    EXPECT_EQ(func->proc(msg), FuncId::kIdle);
}

TEST_F(FuncHistoryTest, PmGetHistoryRespondsBackToUcmmProvider)
{
    VpmGetCampaignHistoryReq req(1U, 2U);
    req.setSeqId(7U);
    ASSERT_EQ(func->proc(req), FuncId::kHistory);

    CampaignHistoryType history{};
    history.push_back(1U);
    UcmGetHistoryRes res(history);
    res.setSeqId(7U);

    EXPECT_EQ(func->proc(res), FuncId::kIdle);
    ASSERT_GE(event.sentEvents.size(), 2U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmmProvider);
    EXPECT_NE(dynamic_cast<VpmGetCampaignHistoryRes*>(event.sentEvents.back().message.get()), nullptr);
}

TEST_F(FuncHistoryTest, PmGetHistoryWithNullCastReturnsIdle)
{
    using bosch::bsw::swupdate::com::Message;
    using bosch::bsw::swupdate::com::MsgId;

    VpmGetCampaignHistoryReq req(10U, 20U);
    req.setSeqId(42U);
    ASSERT_EQ(func->proc(req), FuncId::kHistory);

    Message msg(MsgId::kPmGetHistory, 5U);
    EXPECT_EQ(func->proc(msg), FuncId::kIdle);
}

}  // namespace
