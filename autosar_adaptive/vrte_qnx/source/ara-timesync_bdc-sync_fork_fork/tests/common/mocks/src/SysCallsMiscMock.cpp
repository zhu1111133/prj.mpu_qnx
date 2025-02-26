// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include "mocks/include/SysCallsMiscMock.h"

namespace ara {
namespace tsync {

mode_t OsUmask(mode_t mode) {
    return misc_mock->OsUmask(mode);
}

int OsClockGetTime(clockid_t clk_id, timespec* tp) {
    return misc_mock->OsClockGetTime(clk_id, tp);
}

int OsThreadCreate(pthread_t* thread, const pthread_attr_t* attr, void* (*start_routine)(void*), void* arg) {
    return misc_mock->OsThreadCreate(thread, attr, start_routine, arg);
}

int OsThreadJoin(pthread_t thread, void** retval) {
    return misc_mock->OsThreadJoin(thread, retval);
}


}  // namespace tsync
}  // namespace ara
