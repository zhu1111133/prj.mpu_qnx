/**
 * @addtogroup qnx_interfaces
 * @{
 * @file
 * @brief This class implements a mock for a condition_variable used for
 * abstraction for Google test framework
 * @copyright (c) 2022 Robert Bosch GmbH
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 * @}
 */
#ifndef CONDITION_VARIABLE_MOCK_H_
#define CONDITION_VARIABLE_MOCK_H_

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "IConditionVariable.h"

class ConditionVariableMock : public IConditionVariable {
public:
    MOCK_METHOD1(wait, void(std::unique_lock<std::mutex>&));
    MOCK_METHOD0(notify_all, void());
};
#endif
