#include "eventHandlerTest.h"
// #include "evmFsiHandler.h"

void eventHandlerTest::SetUp()
{
    std::cout << "eventHandlerTest::SetUp runs before each case." << std::endl;
    // evmFsiHandler::getInstance().start();

}

void eventHandlerTest::TearDown()
{
    std::cout << "eventHandlerTest::TearDown runs after each case." << std::endl;
    // evmFsiHandler::getInstance().stop();
}


TEST_F(eventHandlerTest, isEventValid)
{
    EXPECT_TRUE(INS_EVENT_HANDLER.isEventValid(static_cast<EventID_type>(0u)));
    EXPECT_FALSE(INS_EVENT_HANDLER.isEventValid(EventID_type::EVNET_MAXVALUE_MASTER));
}

TEST_F(eventHandlerTest, isEventStatusValid)
{
    EXPECT_TRUE(INS_EVENT_HANDLER.isEventStatusValid(EventStatus_type::FAULT_STATUS_PASSED));
    EXPECT_TRUE(INS_EVENT_HANDLER.isEventStatusValid(EventStatus_type::FAULT_STATUS_FAILED));
    EXPECT_TRUE(INS_EVENT_HANDLER.isEventStatusValid(EventStatus_type::FAULT_STATUS_PREPASSED));
    EXPECT_TRUE(INS_EVENT_HANDLER.isEventStatusValid(EventStatus_type::FAULT_STATUS_PREFAILED));
    EXPECT_FALSE(INS_EVENT_HANDLER.isEventStatusValid(EventStatus_type::FAULT_STATUS_MAXVALUE));
}

TEST_F(eventHandlerTest, convert)
{
    EXPECT_EQ(EVENT_STATUS::PASSED, INS_EVENT_HANDLER.convert(EventStatus_type::FAULT_STATUS_PASSED));
    EXPECT_EQ(EVENT_STATUS::FAILED, INS_EVENT_HANDLER.convert(EventStatus_type::FAULT_STATUS_FAILED));
    EXPECT_EQ(EVENT_STATUS::PREPASSED, INS_EVENT_HANDLER.convert(EventStatus_type::FAULT_STATUS_PREPASSED));
    EXPECT_EQ(EVENT_STATUS::PREFAILED, INS_EVENT_HANDLER.convert(EventStatus_type::FAULT_STATUS_PREFAILED));
    EXPECT_EQ(EVENT_STATUS::INVALID, INS_EVENT_HANDLER.convert(EventStatus_type::FAULT_STATUS_MAXVALUE));

    //
    EXPECT_EQ(EventStatus_type::FAULT_STATUS_PASSED, INS_EVENT_HANDLER.convert(EVENT_STATUS::PASSED));
    EXPECT_EQ(EventStatus_type::FAULT_STATUS_FAILED, INS_EVENT_HANDLER.convert(EVENT_STATUS::FAILED));
    EXPECT_EQ(EventStatus_type::FAULT_STATUS_PREPASSED, INS_EVENT_HANDLER.convert(EVENT_STATUS::PREPASSED));
    EXPECT_EQ(EventStatus_type::FAULT_STATUS_PREFAILED, INS_EVENT_HANDLER.convert(EVENT_STATUS::PREFAILED));
    EXPECT_EQ(EventStatus_type::FAULT_STATUS_MAXVALUE, INS_EVENT_HANDLER.convert(EVENT_STATUS::INVALID));
}


TEST_F(eventHandlerTest, setEventStatus)
{
    ara::core::Future<rb::diag::OutputsetEventStatus> furture;
    furture = INS_EVENT_HANDLER.setEventStatus(static_cast<EventID_type>(0u), EventStatus_type::FAULT_STATUS_PASSED);
    EXPECT_EQ(furture.get().err_code, DIA_SUCCESS);
    furture = INS_EVENT_HANDLER.setEventStatus(static_cast<EventID_type>(0u), EventStatus_type::FAULT_STATUS_MAXVALUE);
    EXPECT_EQ(furture.get().err_code, DIA_FAILED);
    furture = INS_EVENT_HANDLER.setEventStatus(EventID_type::EVNET_MAXVALUE_MASTER, EventStatus_type::FAULT_STATUS_MAXVALUE);
    EXPECT_EQ(furture.get().err_code, DIA_FAILED);
}