#include "gtest/gtest.h"
#include "eventmanager.hpp"

using namespace bosch::bsw::swupdate::com;

class EventManagerTest : public ::testing::Test {
protected:
    void TearDown() override
    {
        EventManager::unRegisterEvent(EventId::EventTest);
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
