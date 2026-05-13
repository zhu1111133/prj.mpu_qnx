#include <memory>

#include "functionmanager.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::FunctionManager;
using bosch::bsw::ucmm::ARATypes::CampaignStateType;
using bosch::bsw::ucmm::ARATypes::TransferStateType;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::Logger;

TEST(FunctionManagerTest, StartAndStopDoNotThrow)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);

    EXPECT_NO_THROW(mgr.start());
    EXPECT_NO_THROW(mgr.stop());
}

TEST(FunctionManagerTest, SetCampaignStateSendsOnlyOnChange)
{
    Event event;
    FunctionManager::setCampaignState(CampaignStateType::kIdle, event);
    const auto before = event.sentEvents.size();

    FunctionManager::setCampaignState(CampaignStateType::kTransferring, event);

    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventVdaProvider);
}

TEST(FunctionManagerTest, SetTransferStateSendsOnlyOnChange)
{
    Event event;
    FunctionManager::setTransferState(TransferStateType::kIdle, event);
    const auto before = event.sentEvents.size();

    FunctionManager::setTransferState(TransferStateType::kTransferring, event);

    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmmProvider);
}

TEST(FunctionManagerTest, SetCampaignStateSameStateDoesNotSend)
{
    Event event;
    FunctionManager::setCampaignState(CampaignStateType::kIdle, event);
    const auto before = event.sentEvents.size();

    FunctionManager::setCampaignState(CampaignStateType::kIdle, event);
    EXPECT_EQ(event.sentEvents.size(), before);
}

TEST(FunctionManagerTest, SetTransferStateSameStateDoesNotSend)
{
    Event event;
    FunctionManager::setTransferState(TransferStateType::kIdle, event);
    const auto before = event.sentEvents.size();

    FunctionManager::setTransferState(TransferStateType::kIdle, event);
    EXPECT_EQ(event.sentEvents.size(), before);
}

TEST(FunctionManagerTest, DestructorDoesNotThrow)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    {
        FunctionManager mgr(paraRef, eventPtr);
        EXPECT_NO_THROW(mgr.start());
        EXPECT_NO_THROW(mgr.stop());
    }
}

TEST(FunctionManagerTest, SetCampaignStateMultipleTransitions)
{
    Event event;
    FunctionManager::setCampaignState(CampaignStateType::kIdle, event);
    event.sentEvents.clear();

    FunctionManager::setCampaignState(CampaignStateType::kTransferring, event);
    ASSERT_EQ(event.sentEvents.size(), 1U);

    FunctionManager::setCampaignState(CampaignStateType::kProcessing, event);
    ASSERT_EQ(event.sentEvents.size(), 2U);

    FunctionManager::setCampaignState(CampaignStateType::kProcessing, event);
    EXPECT_EQ(event.sentEvents.size(), 2U);
}

TEST(FunctionManagerTest, SetTransferStateMultipleTransitions)
{
    Event event;
    FunctionManager::setTransferState(TransferStateType::kIdle, event);
    event.sentEvents.clear();

    FunctionManager::setTransferState(TransferStateType::kTransferring, event);
    ASSERT_EQ(event.sentEvents.size(), 1U);

    FunctionManager::setTransferState(TransferStateType::kUpdating, event);
    ASSERT_EQ(event.sentEvents.size(), 2U);

    FunctionManager::setTransferState(TransferStateType::kUpdating, event);
    EXPECT_EQ(event.sentEvents.size(), 2U);
}

TEST(FunctionManagerTest, StartStopMultipleTimes)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);
    mgr.start();
    mgr.stop();
    mgr.start();
    mgr.stop();
}

TEST(FunctionManagerTest, FuncIdStreamOperator)
{
    std::ostringstream oss;
    bosch::bsw::ucmm::operator<<(oss, bosch::bsw::ucmm::FuncId::kIdle);
    EXPECT_FALSE(oss.str().empty());
}

}  // namespace
