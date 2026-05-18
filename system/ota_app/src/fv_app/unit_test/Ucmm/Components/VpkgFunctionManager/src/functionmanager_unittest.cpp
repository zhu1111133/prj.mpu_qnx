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

TEST(FunctionManagerTest, DestructorHandlesStdException)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    auto mgr = std::make_unique<FunctionManager>(paraRef, eventPtr);
    bosch::bsw::swupdate::log::g_logThrowMode() = 1;
    mgr.reset();
    bosch::bsw::swupdate::log::g_logThrowMode() = 0;
}

TEST(FunctionManagerTest, DestructorHandlesUnknownException)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    auto mgr = std::make_unique<FunctionManager>(paraRef, eventPtr);
    bosch::bsw::swupdate::log::g_logThrowMode() = 2;
    mgr.reset();
    bosch::bsw::swupdate::log::g_logThrowMode() = 0;
}

TEST(FunctionManagerTest, RecvProcessesMessagesAndStops)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);

    auto idleMsg = std::make_unique<bosch::bsw::swupdate::com::Message>(
        bosch::bsw::swupdate::com::MsgId::kVpmTransferVehiclePackage);
    eventPtr->recvQueue.push(std::move(idleMsg));
    eventPtr->onRecvEmpty = [&mgr]() { mgr.stop(); };

    mgr.start();
    mgr.Recv();
}

TEST(FunctionManagerTest, RecvExitsOnNullMessage)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);
    mgr.start();
    eventPtr->onRecvEmpty = [&mgr]() { mgr.stop(); };
    mgr.Recv();
}

TEST(FunctionManagerTest, BuildFuncForHistory)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);

    auto historyMsg = std::make_unique<bosch::bsw::swupdate::com::Message>(
        bosch::bsw::swupdate::com::MsgId::kVpmGetCampaignHistory);
    eventPtr->recvQueue.push(std::move(historyMsg));
    eventPtr->onRecvEmpty = [&mgr]() { mgr.stop(); };

    mgr.start();
    mgr.Recv();
}

TEST(FunctionManagerTest, RecvWithErrorMessage)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);
    mgr.start();

    auto errMsg = std::make_unique<bosch::bsw::swupdate::com::Message>(
        bosch::bsw::swupdate::com::MsgId::kError);
    eventPtr->recvQueue.push(std::move(errMsg));
    eventPtr->onRecvEmpty = [&mgr]() { mgr.stop(); };
    mgr.Recv();
}

TEST(FunctionManagerTest, FuncIdStreamOperatorAllValues)
{
    const bosch::bsw::ucmm::FuncId ids[] = {
        bosch::bsw::ucmm::FuncId::kinit,
        bosch::bsw::ucmm::FuncId::kIdle,
        bosch::bsw::ucmm::FuncId::kSync,
        bosch::bsw::ucmm::FuncId::kCampaign,
        bosch::bsw::ucmm::FuncId::kDelPkg,
        bosch::bsw::ucmm::FuncId::kHistory,
        bosch::bsw::ucmm::FuncId::kError,
    };
    for (const auto& id : ids) {
        std::ostringstream oss;
        bosch::bsw::ucmm::operator<<(oss, id);
        EXPECT_FALSE(oss.str().empty());
    }
}

TEST(FunctionManagerTest, BuildFuncSyncKinitError)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);

    auto funcSync = mgr.buildFunc(bosch::bsw::ucmm::FuncId::kSync);
    EXPECT_NE(funcSync, nullptr);

    auto funcInit = mgr.buildFunc(bosch::bsw::ucmm::FuncId::kinit);
    EXPECT_NE(funcInit, nullptr);

    auto funcErr = mgr.buildFunc(bosch::bsw::ucmm::FuncId::kError);
    EXPECT_NE(funcErr, nullptr);
}

}  // namespace
