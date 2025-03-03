#ifndef _EVM_DEBOUNCE_TEST_H_
#define _EVM_DEBOUNCE_TEST_H_

#include <iostream>

#include "evmDebounce.h"
#include "eventHandler.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"


#define INS_HANDLER  (eventHandler::getInstance())
#define INS_DEBOUNCE  (evmDebounce::getInstance())


class MockEventHandler
{
public:
    MOCK_METHOD2(maturedEventHandler, bool(uint16_t, EVENT_STATUS));
};

class evmDebounceTest: public ::testing::Test
{
protected:
    void SetUp() override;

    void TearDown() override;

};

#endif // _EVM_DEBOUNCE_TEST_H_