#include "gtest/gtest.h"
#include "gtest_context.hpp"
#include "message.hpp"

#include "EventLoop.hpp"
#include "EventHelper.hpp"

#include "global_config.hpp"

#include "evt/message_osm.hpp"

#include "evt/message_sm.hpp"

namespace stm
{
namespace testing
{

class Dummy
{
public:
    void Run() {}
    void Method() {}
};

TEST(GenericTimer, Run)
{
    Dummy dummy;
    msg_loop::OneshotTimer<Dummy> timer{1, dummy, &Dummy::Run};
    timer.run();
    EXPECT_FALSE(timer.IsRunning());

    timer.SetMethod(&Dummy::Method);

    msg_loop::EventHelper event_helper{EventId::EventEcuModeManager};
    event_helper.AttachTimer(timer);
    event_helper.DeattachTimer(timer);
}

TEST(Message, CreateAllMessages)
{
    {
        evt::OsmStateMsg msg{evt::OsmState::OSM_STATE_RUN};
        EXPECT_EQ(msg.getOsmState(), evt::OsmState::OSM_STATE_RUN);
    } 

    {
        std::string fg_name{FunctionGroupMachineFG::NAME};
        std::string fg_state{"START"};

        evt::FGStateChange msg{fg_name, fg_state};
        EXPECT_EQ(msg.getFGName(), fg_name);
        EXPECT_EQ(msg.getFGState(), fg_state);
    }
}

TEST(EventHelper, StartNamedEvent)
{
    msg_loop::EventHelper event_helper{EventId::EventEcuModeManager};

    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);
    event_helper.RegisterEventCallback(private_id, [](Message&){});

    event_helper.Start();

    {
        msg_loop::MessageOneWayBase msg(private_id);
        event_helper.setMsgId(msg);
        EXPECT_EQ(msg.getSeqId(), 1);

        // seq id is used by setMsgId() call
        EXPECT_EQ(event_helper.getSeqId(), 2);
        
        std::ostringstream out;
        out << msg_loop::MsgId::kAliveTokenReq;
        out << EventId::EventEcuModeManager;
        out << EventId::EventAnonymous;
    }

    event_helper.Stop();
}

TEST(EventHelper, SendEvent)
{
    msg_loop::EventHelper event_helper{EventId::EventAnonymous};

    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);
    event_helper.RegisterEventCallback(private_id, [](Message&){});

    event_helper.Start();

    {
        std::unique_ptr<msg_loop::MessageOneWayBase> msg{new msg_loop::MessageOneWayBase(private_id)};
        event_helper.SendEventTo<EventId::EventEcuModeManager>(std::move(msg));
    }

    {
        std::unique_ptr<msg_loop::MessageAsyncRequestBase> msg{new msg_loop::MessageAsyncRequestBase(private_id)};
        event_helper.SendEventTo<EventId::EventEcuModeManager>(std::move(msg));  
    }

    {
        std::unique_ptr<msg_loop::Message> msg{new msg_loop::Message(private_id)};
        event_helper._sendEventTo<EventId::EventEcuModeManager>(std::move(msg));  
    }

    {
        std::unique_ptr<msg_loop::MessageSyncRequestBase> msg{new msg_loop::MessageSyncRequestBase(private_id)};
    }

    event_helper.Stop();
}

TEST(Event, PostEvent)
{
    msg_loop::internal::Event event{EventId::EventAnonymous};

    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);
    event.RegisterEventCallback(private_id, [](Message&){});

    event.Start();

    {
        std::unique_ptr<msg_loop::Message> msg{new msg_loop::Message(private_id)};
        event.inner_PostEvent(std::move(msg));
    }

    event.Stop();
}

TEST(Event, PostEventWithoutRegistered)
{
    msg_loop::internal::Event event{EventId::EventAnonymous};

    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);

    event.Start();

    {
        std::unique_ptr<msg_loop::Message> msg{new msg_loop::Message(private_id)};
        event.inner_PostEvent(std::move(msg));
    }

    event.Stop();
}

TEST(EventHelper, CreateTwiceWithTheSameEventId)
{
    msg_loop::EventHelper event_helper_1{EventId::EventEcuModeManager};
    msg_loop::EventHelper event_helper_2{EventId::EventEcuModeManager};

    event_helper_1.Start();
    event_helper_2.Start();


    event_helper_2.Stop();
    event_helper_1.Stop();
}

TEST(EventHelper, SendUnregisteredEvent)
{
    msg_loop::EventHelper event_helper{EventId::EventEcuModeManager};

    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);
    event_helper.RegisterEventCallback(private_id, [](Message&){});

    event_helper.Start();

    {
        std::unique_ptr<msg_loop::MessageAsyncRequestBase> msg{new msg_loop::MessageAsyncRequestBase(private_id)};
        event_helper.SendEventTo<EventId::EventEcuModeManager>(std::move(msg));  
    }

    event_helper.Stop();
}

TEST(EventHelper, RegisterTwiceEventCallback)
{
    msg_loop::EventHelper event_helper{EventId::EventEcuModeManager};
    msg_loop::MsgId private_id = static_cast<msg_loop::MsgId>(1);
    event_helper.RegisterEventCallback(private_id, [](Message&){});
    event_helper.RegisterEventCallback(private_id, [](Message&){});
}

TEST(EventHelper, SeqIdWrapAround)
{
    msg_loop::EventHelper event_helper{EventId::EventAnonymous};

    // static variable 
    msg_loop::internal::EventManager::m_seqId = std::numeric_limits<msg_loop::SeqId>::max();
    // seq id wraps around
    EXPECT_EQ(event_helper.getSeqId(), 1);

}

TEST(EventLoop, PostTask)
{
    msg_loop::EventLoop event_loop{"test"};

    event_loop.Start();


    event_loop.PostTask([]{});

    Dummy dummy;
    msg_loop::OneshotTimer<Dummy> timer{1, dummy, &Dummy::Run};
    event_loop.AttachTimer(timer);
    event_loop.DeattachTimer(timer);


    event_loop.Stop();
}

}
}
