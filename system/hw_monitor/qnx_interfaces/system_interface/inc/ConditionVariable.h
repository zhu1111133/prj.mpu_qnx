/**
 * @addtogroup qnx_interfaces
 * @{
 * @file
 * @brief This class implements a condition_variable used for abstraction for
 * Google test framework
 * @copyright (c) 2022 Robert Bosch GmbH
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 * @}
 */
#ifndef CONDITION_VARIABLE_H_
#define CONDITION_VARIABLE_H_

#include <condition_variable>
#include "IConditionVariable.h"

class ConditionVariable : public IConditionVariable {
private:
    std::condition_variable condition;

public:
    void wait(std::unique_lock<std::mutex>& lock) override { condition.wait(lock); }
    void notify_all() override { condition.notify_all(); }
};
#endif
