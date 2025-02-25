#ifndef _EVENT_HANDLER_FOR_ASW_TEST_H_
#define _EVENT_HANDLER_FOR_ASW_TEST_H_

#include <iostream>

#include "eventHandlerforAsw.h"
#include "evmDebounce.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"


#define INS_EVENT_HANDLER_FOR_ASW (eventHandlerforAsw::getInstance())

class eventHandlerforAswTest: public ::testing::Test
{
protected:
    void SetUp() override;

    void TearDown() override;

};

#endif // _EVENT_HANDLER_TEST_H_