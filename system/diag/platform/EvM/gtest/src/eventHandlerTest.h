#ifndef _EVENT_HANDLER_TEST_H_
#define _EVENT_HANDLER_TEST_H_

#include <iostream>

#include "eventHandler.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"


#define INS_EVENT_HANDLER (eventHandler::getInstance())

class eventHandlerTest: public ::testing::Test
{
protected:
    void SetUp() override;

    void TearDown() override;

};

#endif // _EVENT_HANDLER_TEST_H_