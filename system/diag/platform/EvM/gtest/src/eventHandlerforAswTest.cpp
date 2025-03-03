#include "eventHandlerforAswTest.h"
#include "EventTimerStatus.h"


void eventHandlerforAswTest::SetUp()
{
    std::cout << "eventHandlerforAswTest::SetUp runs before each case." << std::endl;
}

void eventHandlerforAswTest::TearDown()
{
    std::cout << "eventHandlerforAswTest::TearDown runs after each case." << std::endl;
}


TEST_F(eventHandlerforAswTest, isEventValid)
{
    EXPECT_TRUE(INS_EVENT_HANDLER_FOR_ASW.isEventValid(static_cast<EFaultEventId>(0u)));
    EXPECT_FALSE(INS_EVENT_HANDLER_FOR_ASW.isEventValid(EFaultEventId::EFAULTEVENTID_INVALID));
}

TEST_F(eventHandlerforAswTest, isEventStatusValid)
{
    EXPECT_TRUE(INS_EVENT_HANDLER_FOR_ASW.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_PASSED));
    EXPECT_TRUE(INS_EVENT_HANDLER_FOR_ASW.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_FAILED));
    EXPECT_TRUE(INS_EVENT_HANDLER_FOR_ASW.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_PREPASSED));
    EXPECT_TRUE(INS_EVENT_HANDLER_FOR_ASW.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_PREFAILED));
    EXPECT_FALSE(INS_EVENT_HANDLER_FOR_ASW.isEventStatusValid(EFaultEventStatus::FAULT_STATUS_INVALID));
}

TEST_F(eventHandlerforAswTest, convert)
{
    EXPECT_EQ(EVENT_STATUS::PASSED, INS_EVENT_HANDLER_FOR_ASW.convert(EFaultEventStatus::FAULT_STATUS_PASSED));
    EXPECT_EQ(EVENT_STATUS::FAILED, INS_EVENT_HANDLER_FOR_ASW.convert(EFaultEventStatus::FAULT_STATUS_FAILED));
    EXPECT_EQ(EVENT_STATUS::PREPASSED, INS_EVENT_HANDLER_FOR_ASW.convert(EFaultEventStatus::FAULT_STATUS_PREPASSED));
    EXPECT_EQ(EVENT_STATUS::PREFAILED, INS_EVENT_HANDLER_FOR_ASW.convert(EFaultEventStatus::FAULT_STATUS_PREFAILED));
    EXPECT_EQ(EVENT_STATUS::INVALID, INS_EVENT_HANDLER_FOR_ASW.convert(EFaultEventStatus::FAULT_STATUS_INVALID));

    //
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PASSED, INS_EVENT_HANDLER_FOR_ASW.convert(EVENT_STATUS::PASSED));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_FAILED, INS_EVENT_HANDLER_FOR_ASW.convert(EVENT_STATUS::FAILED));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREPASSED, INS_EVENT_HANDLER_FOR_ASW.convert(EVENT_STATUS::PREPASSED));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREFAILED, INS_EVENT_HANDLER_FOR_ASW.convert(EVENT_STATUS::PREFAILED));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_INVALID, INS_EVENT_HANDLER_FOR_ASW.convert(EVENT_STATUS::INVALID));
}

TEST_F(eventHandlerforAswTest, processGwMsg)
{
    TimerTaskThread::getInstance().start();

    std::vector<FaultEventListItem> obj1 =
    {
        {EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone,EFaultEventStatus::FAULT_STATUS_PREFAILED},
        {EFaultEventId::FAULT_FRM_1_ObjHd_HWFail,EFaultEventStatus::FAULT_STATUS_PREFAILED},
    };

    INS_EVENT_HANDLER_FOR_ASW.processGwMsg(obj1);

    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREFAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREFAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));

    std::this_thread::sleep_for(std::chrono::milliseconds(155));
    
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREFAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREFAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));
    
    std::vector<FaultEventListItem> obj2 =
    {
        {EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone,EFaultEventStatus::FAULT_STATUS_PREPASSED},
        {EFaultEventId::FAULT_FRM_1_ObjHd_HWFail,EFaultEventStatus::FAULT_STATUS_PREPASSED},
    };

    INS_EVENT_HANDLER_FOR_ASW.processGwMsg(obj2);

    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREPASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREPASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));

    std::this_thread::sleep_for(std::chrono::milliseconds(55));

    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREPASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PREPASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));

    std::vector<FaultEventListItem> obj3 =
    {
        {EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone,EFaultEventStatus::FAULT_STATUS_FAILED},
        {EFaultEventId::FAULT_FRM_1_ObjHd_HWFail,EFaultEventStatus::FAULT_STATUS_FAILED},
    };

    INS_EVENT_HANDLER_FOR_ASW.processGwMsg(obj3);

    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_FAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_FAILED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));

    std::vector<FaultEventListItem> obj4 =
    {
        {EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone,EFaultEventStatus::FAULT_STATUS_PASSED},
        {EFaultEventId::FAULT_FRM_1_ObjHd_HWFail,EFaultEventStatus::FAULT_STATUS_PASSED},
    };

    INS_EVENT_HANDLER_FOR_ASW.processGwMsg(obj4);

    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_AlignmentNotDone));
    EXPECT_EQ(EFaultEventStatus::FAULT_STATUS_PASSED,INS_EVENT_HANDLER_FOR_ASW.getEventStatus(EFaultEventId::FAULT_FRM_1_ObjHd_HWFail));

}

