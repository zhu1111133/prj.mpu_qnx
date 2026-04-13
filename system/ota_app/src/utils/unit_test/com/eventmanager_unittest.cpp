#include "gtest/gtest.h"
#include "eventmanager.hpp"

using namespace bosch::bsw::swupdate::com;

class EventManagerTest : public ::testing::Test {
protected:
    void TearDown() override
    {
        EventManager::unRegisterEvent(EventId::EventTest);
        EventManager::unRegisterEvent(EventId::EventComponent2);
    }
};

TEST_F(EventManagerTest, RegisterAndSendEventDeliversMessage)
{
    Event evt(EventId::EventTest, 4);
    EventManager::registerEvent(EventId::EventTest, evt);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));

    auto received = evt.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest1);
}

TEST_F(EventManagerTest, SetMsgSeqIdAssignsNonZeroId)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest2);
    Message msg(info);

    SeqId id = EventManager::setMsgSeqId(msg);
    EXPECT_NE(id, 0U);
    EXPECT_EQ(msg.getSeqId(), id);
}

TEST_F(EventManagerTest, RegisterDuplicateEventIsIgnored)
{
    Event evt1(EventId::EventTest, 4);
    Event evt2(EventId::EventTest, 4);
    
    EventManager::registerEvent(EventId::EventTest, evt1);
    EventManager::registerEvent(EventId::EventTest, evt2);
    
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));
    
    auto received = evt1.recv();
    EXPECT_NE(received, nullptr);
}

TEST_F(EventManagerTest, UnregisterNonExistentEventIsNoOp)
{
    EventManager::unRegisterEvent(EventId::EventComponent2);
}

TEST_F(EventManagerTest, SendEventToUnregisteredEventIsNoOp)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));
}

TEST_F(EventManagerTest, SendEventWithSeqIdToUnregisteredEventIsNoOp)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(static_cast<SeqId>(1), EventId::EventTest, std::move(msg));
}

TEST_F(EventManagerTest, SendEventWithPmTransferDataMsgId)
{
    Event evt(EventId::EventTest, 4);
    EventManager::registerEvent(EventId::EventTest, evt);

    MessageInfo info(MsgType::kPrcReq, MsgId::kPmTransferData);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));

    auto received = evt.recv();
    EXPECT_NE(received, nullptr);
}

TEST_F(EventManagerTest, SendEventWithSeqIdAndPmTransferData)
{
    Event evt(EventId::EventTest, 4);
    EventManager::registerEvent(EventId::EventTest, evt);

    MessageInfo info(MsgType::kPrcReq, MsgId::kPmTransferData);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(static_cast<SeqId>(100), EventId::EventTest, std::move(msg));

    auto received = evt.recv();
    EXPECT_NE(received, nullptr);
}

TEST_F(EventManagerTest, SetMsgSeqIdWithNonZeroSeqIdUsesProvidedId)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    Message msg(info);

    SeqId providedId = 12345;
    SeqId returnedId = EventManager::setMsgSeqId(msg, providedId);
    
    EXPECT_EQ(returnedId, providedId);
    EXPECT_EQ(msg.getSeqId(), providedId);
}

TEST_F(EventManagerTest, SendEventWithSeqIdSetsMessageSeqId)
{
    Event evt(EventId::EventTest, 4);
    EventManager::registerEvent(EventId::EventTest, evt);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(static_cast<SeqId>(999), EventId::EventTest, std::move(msg));

    auto received = evt.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getSeqId(), 999U);
}

TEST_F(EventManagerTest, SeqIdOverflowHandledCorrectly)
{
    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    Message msg(info);
    
    constexpr uint32_t maxIterations = 65536U;
    for (uint32_t i = 0; i < maxIterations; ++i) {
        SeqId id = EventManager::setMsgSeqId(msg, 0);
        EXPECT_NE(id, 0U);
    }
}
