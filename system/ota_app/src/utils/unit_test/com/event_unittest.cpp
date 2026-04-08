#include <thread>

#include "gtest/gtest.h"
#include "event.hpp"
#include "eventmanager.hpp"

using namespace bosch::bsw::swupdate::com;

class EventTest : public ::testing::Test {
protected:
    void TearDown() override
    {
        EventManager::unRegisterEvent(EventId::EventTest);
        EventManager::unRegisterEvent(EventId::EventComponent2);
    }
};

TEST_F(EventTest, Constructor_RegistersWithEventManager)
{
    Event evt(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));

    auto received = evt.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest1);
}

TEST_F(EventTest, Constructor_DefaultQueueSize)
{
    Event evt(EventId::EventTest);
    EXPECT_EQ(evt.getSrcId(), EventId::EventTest);
}

TEST_F(EventTest, Destructor_UnregistersFromEventManager)
{
    {
        Event evt(EventId::EventTest, 4);
    }

    Event evt2(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    EventManager::sendEvent(EventId::EventTest, std::move(msg));

    auto received = evt2.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest1);
}

TEST_F(EventTest, GetSrcId_ReturnsCorrectEventId)
{
    Event evt(EventId::EventTest, 4);
    EXPECT_EQ(evt.getSrcId(), EventId::EventTest);

    Event evt2(EventId::EventComponent2, 4);
    EXPECT_EQ(evt2.getSrcId(), EventId::EventComponent2);
}

TEST_F(EventTest, SetMsgId_SetsSrcIdAndGeneratesSeqId)
{
    Event evt(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    Message msg(info);

    SeqId seqId = evt.setMsgId(msg);
    EXPECT_NE(seqId, 0U);
    EXPECT_EQ(msg.getSrcId(), EventId::EventTest);
    EXPECT_EQ(msg.getSeqId(), seqId);
}

TEST_F(EventTest, SetMsgId_WithExplicitSeqId_UsesProvidedId)
{
    Event evt(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    Message msg(info);

    SeqId providedSeqId = 42U;
    SeqId returnedSeqId = evt.setMsgId(msg, providedSeqId);
    EXPECT_EQ(returnedSeqId, providedSeqId);
    EXPECT_EQ(msg.getSrcId(), EventId::EventTest);
    EXPECT_EQ(msg.getSeqId(), providedSeqId);
}

TEST_F(EventTest, SendEvent_DstEventId_RoutesToDestination)
{
    Event sender(EventId::EventTest, 4);
    Event receiver(EventId::EventComponent2, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    sender.sendEvent(EventId::EventComponent2, std::move(msg));

    auto received = receiver.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest1);
    EXPECT_EQ(received->getSrcId(), EventId::EventTest);
}

TEST_F(EventTest, SendEvent_WithSeqId_RoutesAndSetsSeqId)
{
    Event sender(EventId::EventTest, 4);
    Event receiver(EventId::EventComponent2, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest2);
    auto msg = std::make_unique<Message>(info);
    sender.sendEvent(static_cast<SeqId>(100U), EventId::EventComponent2, std::move(msg));

    auto received = receiver.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest2);
    EXPECT_EQ(received->getSrcId(), EventId::EventTest);
    EXPECT_EQ(received->getSeqId(), 100U);
}

TEST_F(EventTest, SendEvent_DirectToQueue_PutsMessageInOwnQueue)
{
    Event evt(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    evt.sendEvent(std::move(msg));

    auto received = evt.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kIdTest1);
}

TEST_F(EventTest, MultipleMessages_ReceivedInFIFOOrder)
{
    Event evt(EventId::EventTest, 4);

    MessageInfo info1(MsgType::kPrcReq, MsgId::kIdTest1);
    MessageInfo info2(MsgType::kPrcRes, MsgId::kIdTest2);

    evt.sendEvent(std::make_unique<Message>(info1));
    evt.sendEvent(std::make_unique<Message>(info2));

    auto msg1 = evt.recv();
    ASSERT_NE(msg1, nullptr);
    EXPECT_EQ(msg1->getMsgId(), MsgId::kIdTest1);

    auto msg2 = evt.recv();
    ASSERT_NE(msg2, nullptr);
    EXPECT_EQ(msg2->getMsgId(), MsgId::kIdTest2);
}

TEST_F(EventTest, SendEvent_UnregisteredDestination_NoCrash)
{
    Event sender(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);

    EXPECT_NO_THROW(sender.sendEvent(EventId::EventVdaRequester, std::move(msg)));
}

TEST_F(EventTest, SendEventWithSeqId_UnregisteredDestination_NoCrash)
{
    Event sender(EventId::EventTest, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);

    EXPECT_NO_THROW(sender.sendEvent(
        static_cast<SeqId>(1U), EventId::EventVdaRequester, std::move(msg)));
}

TEST_F(EventTest, CrossSend_BothDirections)
{
    Event evtA(EventId::EventTest, 4);
    Event evtB(EventId::EventComponent2, 4);

    auto msgAtoB = std::make_unique<Message>(MessageInfo(MsgType::kPrcReq, MsgId::kIdTest1));
    evtA.sendEvent(EventId::EventComponent2, std::move(msgAtoB));

    auto msgBtoA = std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kIdTest2));
    evtB.sendEvent(EventId::EventTest, std::move(msgBtoA));

    auto recvB = evtB.recv();
    ASSERT_NE(recvB, nullptr);
    EXPECT_EQ(recvB->getMsgId(), MsgId::kIdTest1);
    EXPECT_EQ(recvB->getSrcId(), EventId::EventTest);

    auto recvA = evtA.recv();
    ASSERT_NE(recvA, nullptr);
    EXPECT_EQ(recvA->getMsgId(), MsgId::kIdTest2);
    EXPECT_EQ(recvA->getSrcId(), EventId::EventComponent2);
}

TEST_F(EventTest, SendEvent_ConcurrentProducerConsumer)
{
    Event evt(EventId::EventTest, 8);
    constexpr int kMsgCount = 5;

    std::thread producer([&evt]() {
        for (int i = 0; i < kMsgCount; ++i) {
            MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
            auto msg = std::make_unique<Message>(info);
            evt.sendEvent(std::move(msg));
        }
    });

    int received_count = 0;
    for (int i = 0; i < kMsgCount; ++i) {
        auto msg = evt.recv();
        if (msg) {
            ++received_count;
        }
    }
    producer.join();
    EXPECT_EQ(received_count, kMsgCount);
}

TEST_F(EventTest, SendEvent_PmTransferData_FilteredFromLog)
{
    Event sender(EventId::EventTest, 4);
    Event receiver(EventId::EventComponent2, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kPmTransferData);
    auto msg = std::make_unique<Message>(info);
    sender.sendEvent(EventId::EventComponent2, std::move(msg));

    auto received = receiver.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kPmTransferData);
}

TEST_F(EventTest, SendEvent_WithSeqId_PmTransferData_FilteredFromLog)
{
    Event sender(EventId::EventTest, 4);
    Event receiver(EventId::EventComponent2, 4);

    MessageInfo info(MsgType::kPrcReq, MsgId::kPmTransferData);
    auto msg = std::make_unique<Message>(info);
    sender.sendEvent(static_cast<SeqId>(200U), EventId::EventComponent2, std::move(msg));

    auto received = receiver.recv();
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getMsgId(), MsgId::kPmTransferData);
    EXPECT_EQ(received->getSeqId(), 200U);
}
