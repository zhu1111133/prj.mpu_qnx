#include "gtest/gtest.h"
#include "eventservice.hpp"
#include <atomic>
#include <chrono>
#include <thread>

using namespace bosch::bsw::swupdate::app;
using namespace bosch::bsw::swupdate::com;

TEST(EventServiceTest, StartAndStopDoesNotCrash)
{
    auto event = std::make_unique<Event>(EventId::EventTest);
    EventService service(std::move(event), "TestService");
    service.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    service.stop();
}

TEST(EventServiceTest, RegisteredCallbackIsInvokedOnMessage)
{
    auto event = std::make_unique<Event>(EventId::EventTest);
    EventService service(std::move(event), "TestService");

    std::atomic<bool> called{false};
    service.registerEventCallback(MsgId::kIdTest1, [&called](Message&) {
        called.store(true);
    });

    service.start();

    MessageInfo info(MsgType::kPrcReq, MsgId::kIdTest1);
    auto msg = std::make_unique<Message>(info);
    service.getEvent().sendEvent(std::move(msg));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    service.stop();

    EXPECT_TRUE(called.load());
}
