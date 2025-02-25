#include "evmDebounceTest.h"

void evmDebounceTest::SetUp()
{
    std::cout << "SetUp runs before each case." << std::endl;
}

void evmDebounceTest::TearDown()
{
    std::cout << "TearDown runs after each case." << std::endl;
}

TEST_F(evmDebounceTest, countDebounce_1)
{
    uint16_t eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_PMIC_Error;
    // setup precondition
    auto iter = INS_DEBOUNCE.mEventCountList.find(eventNo);
    iter->second = std::make_tuple(1, 1, nullptr);

    auto testCases = std::vector<std::tuple<EVENT_STATUS, EVENT_STATUS>>{
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),
        std::make_tuple(EVENT_STATUS::FAILED, EVENT_STATUS::FAILED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PASSED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),
    };

    MockEventHandler eventHandler;
    EXPECT_CALL(eventHandler, maturedEventHandler).Times(3);
    auto matureEventHandler = [&testCases, &eventNo, &eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
        static int handlerCallCount = 0;
        handlerCallCount++;
        EXPECT_EQ(eventNo, evt);
        EXPECT_EQ(std::get<1>(testCases[handlerCallCount]), status);
        eventHandler.maturedEventHandler(evt, status);
        return true;
    };
    INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);
    for(const auto & testCase : testCases)
    {
        INS_DEBOUNCE.setCountEventStatus(eventNo, std::get<0>(testCase));
    }

    // tear down
    iter->second = std::make_tuple(1, 1, nullptr);
}

TEST_F(evmDebounceTest, countDebounce_3)
{
    uint16_t eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_PMIC_Error;
    // setup precondition
    auto iter = INS_DEBOUNCE.mEventCountList.find(eventNo);
    iter->second = std::make_tuple(3, 3, nullptr);

    auto testCases = std::vector<std::tuple<EVENT_STATUS, EVENT_STATUS>>{
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),      // * mature  0
        std::make_tuple(EVENT_STATUS::FAILED, EVENT_STATUS::FAILED),      // * mature  1 *
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PASSED),   // * mature  4 *
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),     // * mature 7 *
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),     // * mature  8
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),   // * mature 13
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),    // * mature 14 *
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PASSED),     // * mature 15
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),        // * mature 17
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::FAILED, EVENT_STATUS::FAILED)         // * mature 19 *
    };


    MockEventHandler eventHandler;
    EXPECT_CALL(eventHandler, maturedEventHandler).Times(5);
    auto matureEventHandler = [&testCases, &eventNo, &eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
        static int handlerCallCount = 0;
        static int matureStatus[] =
        {
            1, 4, 7, 14, 19
        };

        EXPECT_EQ(eventNo, evt);
        EXPECT_EQ(std::get<1>(testCases[matureStatus[handlerCallCount]]), status);
        eventHandler.maturedEventHandler(evt, status);
        handlerCallCount++;
        return true;
    };
    INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);
    for(const auto & testCase : testCases)
    {
        INS_DEBOUNCE.setCountEventStatus(eventNo, std::get<0>(testCase));
    }

    // tear down
    iter->second = std::make_tuple(3, 3, nullptr);
}


TEST_F(evmDebounceTest, countDebounce_3_5)
{
    uint16_t eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_PMIC_Error;
    // setup precondition
    auto iter = INS_DEBOUNCE.mEventCountList.find(eventNo);
    iter->second = std::make_tuple(3, 5, nullptr);

    auto testCases = std::vector<std::tuple<EVENT_STATUS, EVENT_STATUS>>{
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),        // * mature 0
        std::make_tuple(EVENT_STATUS::FAILED, EVENT_STATUS::FAILED),        // * mature 1 *
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PASSED),     // * mature 4 *
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),     // * mature 9 *
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED),     // * mature 10
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::FAILED), // * mature 17
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),    // * mature 18 *
        std::make_tuple(EVENT_STATUS::PREPASSED, EVENT_STATUS::PASSED), // * mature 19
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::PASSED, EVENT_STATUS::PASSED),    // * mature 21
        std::make_tuple(EVENT_STATUS::PREFAILED, EVENT_STATUS::PREFAILED),
        std::make_tuple(EVENT_STATUS::FAILED, EVENT_STATUS::FAILED)     // * mature 23 *
    };


    MockEventHandler eventHandler;
    EXPECT_CALL(eventHandler, maturedEventHandler).Times(5);
    auto matureEventHandler = [&testCases, &eventNo, &eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
        static int handlerCallCount = 0;
        static int matureStatus[] =
        {
            1, 4, 9, 18, 23
        };

        EXPECT_EQ(eventNo, evt);
        EXPECT_EQ(std::get<1>(testCases[matureStatus[handlerCallCount]]), status);
        eventHandler.maturedEventHandler(evt, status);
        handlerCallCount++;
        return true;
    };
    INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);
    for(const auto & testCase : testCases)
    {
        INS_DEBOUNCE.setCountEventStatus(eventNo, std::get<0>(testCase));

    }

    // tear down
    iter->second = std::make_tuple(3, 5, nullptr);
}

TEST_F(evmDebounceTest, timerDebounce_120)
{
    TimerTaskThread::getInstance().start();
    const uint32_t DEBOUNCE_TIMER_DELAY = 2u;
    uint16_t eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_STG;
    // setup precondition
    auto iter = INS_DEBOUNCE.mEventTimerList.find(eventNo);
    if(iter != INS_DEBOUNCE.mEventTimerList.end())
    {
        iter->second = std::make_tuple(120, 120, nullptr);
    }

    auto testCases = std::vector<std::tuple<EVENT_STATUS, uint32_t, EVENT_STATUS>>{
        std::make_tuple(EVENT_STATUS::PASSED, 0u, EVENT_STATUS::PASSED),          // case 0
        std::make_tuple(EVENT_STATUS::FAILED, 0u, EVENT_STATUS::FAILED),          // case 1  * 0
        std::make_tuple(EVENT_STATUS::PREPASSED, 120u, EVENT_STATUS::PASSED),     // case 2  * 1
        std::make_tuple(EVENT_STATUS::PREFAILED, 120u, EVENT_STATUS::FAILED),     // case 3  * 2
        std::make_tuple(EVENT_STATUS::PREPASSED, 100u, EVENT_STATUS::PREPASSED),  // case 4 sleep 100ms to go to next step
        std::make_tuple(EVENT_STATUS::PREPASSED, 20u, EVENT_STATUS::PASSED),      // case 5  * 3
        std::make_tuple(EVENT_STATUS::PREFAILED, 100u, EVENT_STATUS::PREFAILED),  // case 6
        std::make_tuple(EVENT_STATUS::PREPASSED, 120u, EVENT_STATUS::PASSED),     // case 7
        std::make_tuple(EVENT_STATUS::PASSED, 0u, EVENT_STATUS::PASSED),          // case 8
        std::make_tuple(EVENT_STATUS::PREPASSED, 0u, EVENT_STATUS::PASSED),       // case 9
        std::make_tuple(EVENT_STATUS::PREFAILED, 100u, EVENT_STATUS::PREFAILED),       // case 10
        std::make_tuple(EVENT_STATUS::FAILED, 0u, EVENT_STATUS::FAILED)       // case 11  * 4
    };


    MockEventHandler eventHandler;
    EXPECT_CALL(eventHandler, maturedEventHandler).Times(5);
    auto matureEventHandler = [&testCases, &eventNo, &eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
        static int handlerCallCount = 0;
        static int matureStatus[] =
        {
            1, 2, 3, 5, 11
        };

        EXPECT_EQ(eventNo, evt);
        EXPECT_EQ(std::get<2>(testCases[matureStatus[handlerCallCount]]), status);
        eventHandler.maturedEventHandler(evt, status);
        handlerCallCount++;
        return true;
    };
    INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);
    for(const auto & testCase : testCases)
    {
        INS_DEBOUNCE.setTimerEventStatus(eventNo, std::get<0>(testCase));
        uint32_t delay = (std::get<1>(testCase)) + DEBOUNCE_TIMER_DELAY;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }

    // tear down
    iter->second = std::make_tuple(120, 120, nullptr);
}

TEST_F(evmDebounceTest, timerDebounce_120_180)
{
    const uint32_t DEBOUNCE_TIMER_DELAY = 2u;
    uint16_t eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_STG;
    // setup precondition
    auto iter = INS_DEBOUNCE.mEventTimerList.find(eventNo);
    if(iter != INS_DEBOUNCE.mEventTimerList.end())
    {
        iter->second = std::make_tuple(120, 180, nullptr);
    }

    auto testCases = std::vector<std::tuple<EVENT_STATUS, uint32_t, EVENT_STATUS>>{
        std::make_tuple(EVENT_STATUS::PASSED, 0u, EVENT_STATUS::PASSED),          // case 0
        std::make_tuple(EVENT_STATUS::FAILED, 0u, EVENT_STATUS::FAILED),          // case 1
        std::make_tuple(EVENT_STATUS::PREPASSED, 120u, EVENT_STATUS::PASSED),     // case 2
        std::make_tuple(EVENT_STATUS::PREFAILED, 180u, EVENT_STATUS::FAILED),     // case 3
        std::make_tuple(EVENT_STATUS::PREPASSED, 100u, EVENT_STATUS::PREPASSED),  // case 4 sleep 100ms to go to next step
        std::make_tuple(EVENT_STATUS::PREPASSED, 20u, EVENT_STATUS::PASSED),      // case 5
        std::make_tuple(EVENT_STATUS::PREFAILED, 170u, EVENT_STATUS::PREFAILED),  // case 6
        std::make_tuple(EVENT_STATUS::PREPASSED, 120u, EVENT_STATUS::PASSED),     // case 7
        std::make_tuple(EVENT_STATUS::PASSED, 0u, EVENT_STATUS::PASSED),          // case 8
        std::make_tuple(EVENT_STATUS::PREPASSED, 0u, EVENT_STATUS::PASSED),       // case 9
        std::make_tuple(EVENT_STATUS::PREFAILED, 170u, EVENT_STATUS::PREFAILED),       // case 10
        std::make_tuple(EVENT_STATUS::FAILED, 0u, EVENT_STATUS::FAILED)       // case 11
    };


    MockEventHandler eventHandler;
    EXPECT_CALL(eventHandler, maturedEventHandler).Times(5);
    auto matureEventHandler = [&testCases, &eventNo, &eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
        static int handlerCallCount = 0;
        static int matureStatus[] =
        {
            1, 2, 3, 5, 11
        };

        EXPECT_EQ(eventNo, evt);
        EXPECT_EQ(std::get<2>(testCases[matureStatus[handlerCallCount]]), status);
        eventHandler.maturedEventHandler(evt, status);
        handlerCallCount++;
        return true;
    };
    INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);
    for(const auto & testCase : testCases)
    {
        INS_DEBOUNCE.setTimerEventStatus(eventNo, std::get<0>(testCase));
        uint32_t delay = (std::get<1>(testCase)) + DEBOUNCE_TIMER_DELAY;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));

    }

    // tear down
    iter->second = std::make_tuple(120, 180, nullptr);
    TimerTaskThread::getInstance().stop();
    TimerTaskThread::getInstance().join();
}

TEST_F(evmDebounceTest, debounce_unnormal)
{
    // uint16_t eventNo =static_cast<uint16_t>(EventID_type::EVNET_MAXVALUE_MASTER);
    // INS_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_PASSED);
    // INS_DEBOUNCE.collectTimerEvtMature(INS_HANDLER.mMatureEvtList);
    // EXPECT_EQ(0u, INS_HANDLER.mMatureEvtList.size());
    // INS_HANDLER.mMatureEvtList.erase(INS_HANDLER.mMatureEvtList.begin(),  INS_HANDLER.mMatureEvtList.end());

    // eventNo = DemConf_DemEventParameter_Event_Near_Range_Front_PMIC_Error;
    // // setup precondition
    // auto iter = INS_DEBOUNCE.mEventCountList.find(eventNo);
    // iter->second = std::make_tuple(3, 3, nullptr);

    // MockEventHandler eventHandler;
    // EXPECT_CALL(eventHandler, maturedEventHandler).Times(0);
    // auto matureEventHandler = [&eventHandler](uint16_t evt, EVENT_STATUS status)->bool{
    //     eventHandler.maturedEventHandler(evt, status);
    //     return true;
    // };
    // INS_DEBOUNCE.registMatureEventHandler(matureEventHandler);

    // INS_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_MAXVALUE);
    // INS_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_MAXVALUE);
    // INS_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_MAXVALUE);
    // INS_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_MAXVALUE);

    // INS_HANDLER.mMatureEvtList.erase(INS_HANDLER.mMatureEvtList.begin(),  INS_HANDLER.mMatureEvtList.end());
}
