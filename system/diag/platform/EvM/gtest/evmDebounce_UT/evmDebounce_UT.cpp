#include <iostream>
#include <tuple>
#include <vector>

#include "evmDebounce.h"
#include "eventConfig.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using ::testing::Eq;
using namespace Diag::EvM;
class Mock_EventHandler
{
public:
    MOCK_METHOD(bool, matureEvtObserver, (uint16_t event, EVENT_STATUS status));
};

class EvmDebounceTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Ensure the singleton is reset before each test
        evmDebounce::instance.reset();
        std::cout << "SetUp runs before each case." << std::endl;
    }
    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
};

// Test case for getInstance without calling createInstance
TEST_F(EvmDebounceTest, GetInstance_WithoutCreateInstance_ShouldThrow) {
    // Ensure getInstance throws an error if createInstance hasn't been called
    EXPECT_THROW(evmDebounce::getInstance(), std::runtime_error);
}

// Test case for createInstance
TEST_F(EvmDebounceTest, CreateInstance_Success) {

    // Call createInstance
    EXPECT_NO_THROW(evmDebounce::createInstance(evtDebounceMap));

    // Verify that the instance is not null
    EXPECT_NE(nullptr, evmDebounce::instance);

    // Check if data is correctly set (depends on evmDebounce implementation)
    evmDebounce& instance = evmDebounce::getInstance();
    // Add further checks on `instance` if accessible
}

// Test case for singleton behavior
TEST_F(EvmDebounceTest, SingletonBehavior) {

    // Create the instance
    evmDebounce::createInstance(evtDebounceMap);

    // Get the instance multiple times
    evmDebounce& instance1 = evmDebounce::getInstance();
    evmDebounce& instance2 = evmDebounce::getInstance();

    // Ensure the same instance is returned
    EXPECT_EQ(&instance1, &instance2);
}

// Test case for passing data to constructor
TEST_F(EvmDebounceTest, Constructor_DataIntegrity) {

    // Create the instance
    evmDebounce::createInstance(evtDebounceMap);

    // Access the instance and verify internal state (if exposed via public methods)
    evmDebounce& instance = evmDebounce::getInstance();
}

TEST_F(EvmDebounceTest, registAndGetMatureEventHandler)
{
    auto notify = [](uint16_t event, EVENT_STATUS status)->bool{
        std::ignore = event;
        std::ignore = status;
        return true;
    };

    evmDebounce::createInstance(evtDebounceMap);
    evmDebounce& instance = evmDebounce::getInstance();
    instance.registMatureEventHandler(notify);
    instance.getMatureEventHandler();

}

TEST_F(EvmDebounceTest, SetAndGetEventStatus)
{
    evmDebounce::createInstance(evtDebounceMap);
    evmDebounce& mTestee = evmDebounce::getInstance();
    uint16_t wTypeEvt = 6553;
    mTestee.mEventList.emplace(wTypeEvt,   std::make_tuple(1, 1, static_cast<EventType>(3) , nullptr));

    mTestee.setEventStatus(DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_BlockCount, EVENT_STATUS::FAILED);      // no handler to send matured event
    VFaultEvent v_evts_status_pre_init{
            {DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_BlockCount, EVENT_STATUS::PASSED}
        };
    mTestee.setEventStatus(v_evts_status_pre_init);

    Mock_EventHandler evtHandler;
    auto matureEventHandler = [&evtHandler](uint16_t event, EVENT_STATUS status)->bool{
        static int times = 0;
        ++times;
        std::cout << "called times:" << times << std::endl;
        std::cout << "[event, status]:" << "[" << event << "," << static_cast<uint8_t>(status) << "]" << std::endl;
        return evtHandler.matureEvtObserver(event, status);
    };
    mTestee.registMatureEventHandler(matureEventHandler);
    uint16_t evt = DemConf_DemEventParameter_RBMON_CdHdl_GnssConstellationAlert;

    mTestee.setEventStatus(578, EVENT_STATUS::PASSED);   // invalid event
    EXPECT_EQ(EVENT_STATUS::INVALID, mTestee.getEventStatus(578));
    
    std::get<0>(mTestee.mEventList[DemConf_DemEventParameter_FAULT_Viper_Parking_Activity_Error]) = 4u;
    mTestee.setEventStatus(DemConf_DemEventParameter_FAULT_Viper_Parking_Activity_Error, EVENT_STATUS::INVALID);   // invalid status
    EXPECT_EQ(EVENT_STATUS::PASSED, mTestee.getEventStatus(DemConf_DemEventParameter_FAULT_Viper_Parking_Activity_Error));

    mTestee.setEventStatus(wTypeEvt, EVENT_STATUS::PASSED);


    // EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::PASSED)));      // count event/PASSED
    mTestee.setEventStatus(evt, EVENT_STATUS::PASSED);
    EXPECT_EQ(EVENT_STATUS::PASSED, mTestee.getEventStatus(evt));

    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::FAILED)));   // count event/FAILED
    mTestee.setEventStatus(evt, EVENT_STATUS::FAILED);
    EXPECT_EQ(EVENT_STATUS::FAILED, mTestee.getEventStatus(evt));

    // std::get<0>(mTestee.mEventList[evt]) = 2u;
    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::PASSED)));   // count event/PrePASSED
    mTestee.setEventStatus(evt, EVENT_STATUS::PREPASSED);
    EXPECT_EQ(EVENT_STATUS::PREPASSED, mTestee.getEventStatus(evt));
    mTestee.setEventStatus(evt, EVENT_STATUS::PREPASSED);
    EXPECT_EQ(EVENT_STATUS::PASSED, mTestee.getEventStatus(evt));

    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::FAILED)));   // count event/PreFAILED
    mTestee.setEventStatus(evt, EVENT_STATUS::PREFAILED);
    EXPECT_EQ(EVENT_STATUS::PREFAILED, mTestee.getEventStatus(evt));
    mTestee.setEventStatus(evt, EVENT_STATUS::PREFAILED);
    EXPECT_EQ(EVENT_STATUS::FAILED, mTestee.getEventStatus(evt));

    TimerTaskThread::getInstance().join();
    TimerTaskThread::getInstance().start();
    TimerTaskThread::getInstance().start();
    evt = DemConf_DemEventParameter_FAULT_Viper_Parking_Activity_Error;
    // EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::PASSED)));      // count event/PASSED
    mTestee.setEventStatus(evt, EVENT_STATUS::PASSED);
    EXPECT_EQ(EVENT_STATUS::PASSED, mTestee.getEventStatus(evt));

    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::FAILED)));   // count event/FAILED
    mTestee.setEventStatus(evt, EVENT_STATUS::FAILED);
    EXPECT_EQ(EVENT_STATUS::FAILED, mTestee.getEventStatus(evt));

    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::PASSED)));   // count event/PrePASSED
    mTestee.setEventStatus(evt, EVENT_STATUS::PREPASSED);
    EXPECT_EQ(EVENT_STATUS::PREPASSED, mTestee.getEventStatus(evt));
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    EXPECT_CALL(evtHandler, matureEvtObserver(Eq(evt), Eq(EVENT_STATUS::FAILED)));   // count event/PreFAILED
    mTestee.setEventStatus(evt, EVENT_STATUS::PREFAILED);
    EXPECT_EQ(EVENT_STATUS::PREFAILED, mTestee.getEventStatus(evt));
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    {
        uint16_t cntEvt = DemConf_DemEventParameter_RBMON_GNSS_IOStat_ME1;
        uint16_t timerEvt = DemConf_DemEventParameter_FAULT_Viper_Driving_Activity_Error;

        EXPECT_CALL(evtHandler, matureEvtObserver(Eq(cntEvt), Eq(EVENT_STATUS::FAILED)));   // count event/PreFAILED
        EXPECT_CALL(evtHandler, matureEvtObserver(Eq(timerEvt), Eq(EVENT_STATUS::FAILED)));   // timer event/PreFAILED
        VFaultEvent v_evts_status{
            {cntEvt, EVENT_STATUS::FAILED},
            {timerEvt, EVENT_STATUS::PASSED},
            {timerEvt, EVENT_STATUS::PREFAILED},
            {timerEvt, EVENT_STATUS::PREFAILED},
            {timerEvt, EVENT_STATUS::FAILED},
            {wTypeEvt, EVENT_STATUS::FAILED},
            {timerEvt, static_cast<EVENT_STATUS>(10)},
            {6554, EVENT_STATUS::PREFAILED}
        };
        mTestee.setEventStatus(v_evts_status);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        EXPECT_CALL(evtHandler, matureEvtObserver(Eq(timerEvt), Eq(EVENT_STATUS::PASSED)));   // timer event/PrePassed
        v_evts_status.clear();
        FaultEvent pass{timerEvt, EVENT_STATUS::PASSED};
        // FaultEvent fail{timerEvt, EVENT_STATUS::PREFAILED};
        v_evts_status.push_back(pass);
        // v_evts_status.push_back(fail);
        mTestee.setEventStatus(v_evts_status);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // EXPECT_CALL(evtHandler, matureEvtObserver(Eq(timerEvt), Eq(EVENT_STATUS::FAILED)));   // timer event/PrePassed
        // v_evts_status.clear();
        // FaultEvent fail{timerEvt, EVENT_STATUS::FAILED};
        // mTestee.setEventStatus(v_evts_status);
        // std::this_thread::sleep_for(std::chrono::milliseconds(200));

        TimerTask invalid_task;
        TimerTaskThread::getInstance().addTask(timerEvt, invalid_task);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

    }


    TimerTaskThread::getInstance().stop();
    TimerTaskThread::getInstance().join();
    TimerTaskThread::getInstance().stop();
}


TEST_F(EvmDebounceTest, setEventsStatus)
{
    auto cbk = [](EVENT_STATUS status)->bool
    {
        std::ignore = status;
        return true;
    };

    EventStatus *p_cnt = new EventCountStatus();
    p_cnt->setStatusWithoutDebounce(DemConf_DemEventParameter_FAULT_Someip_Gateway_Error, EVENT_STATUS::PASSED, cbk);
    p_cnt->setStatusWithoutAction(EVENT_STATUS::PASSED);
    p_cnt->setMatureStatus(EVENT_STATUS::PREPASSED, cbk);
    p_cnt->setMatureStatus(EVENT_STATUS::FAILED, nullptr);
    delete p_cnt;
    p_cnt = nullptr;

    EventStatus *p_timer = new EventTimerStatus();
    p_timer->setStatus(DemConf_DemEventParameter_FAULT_VMPS_Gateway_Error, EVENT_STATUS::PREPASSED, 200, cbk);
    p_timer->setStatus(DemConf_DemEventParameter_FAULT_VMPS_Gateway_Error, EVENT_STATUS::PREPASSED, 200, cbk);
    delete p_timer;
    p_timer = nullptr;
}
