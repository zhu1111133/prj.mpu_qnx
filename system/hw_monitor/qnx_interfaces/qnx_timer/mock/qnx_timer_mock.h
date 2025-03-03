#ifndef _QNX_TIMER_MOCK_H_
#define _QNX_TIMER_MOCK_H_

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "qnx_timer_interface.h"

class qnx_timer_interface_mock : public qnx_timer_interface {
public:
    MOCK_METHOD3(w_timer_create, int(clockid_t clock_id, struct sigevent * evp, timer_t * timerid));
    MOCK_METHOD1(w_timer_delete, int(timer_t timerid));
    MOCK_METHOD1(w_timer_getexpstatus, int(timer_t timerid));
    MOCK_METHOD4(w_timer_settime, int(timer_t timerid, int flags,
                                        const struct itimerspec * value, struct itimerspec * ovalue));
    MOCK_METHOD2(w_timer_gettime, int(timer_t timerid, struct itimerspec * value));
};

#endif // _QNX_TIMER_MOCK_H_