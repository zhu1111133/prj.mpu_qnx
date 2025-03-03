/**
 * @addtogroup qnx_interfaces
 * @{
 * @file
 * @brief This interface is used for abstraction for Google test framework
 * @copyright (c) 2022 Robert Bosch GmbH
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 * @}
 */
#ifndef ICONDITION_VARIABLE_H_
#define ICONDITION_VARIABLE_H_

#include <mutex>

class IConditionVariable {
public:
    virtual void wait(std::unique_lock<std::mutex>&) = 0;
    virtual void notify_all() = 0;
};
#endif
