#include <memory>

#include "funccampaign.hpp"
#include "gtest/gtest.h"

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

}  // namespace
