#ifndef _QNX_TIMER_IMP_H_
#define _QNX_TIMER_IMP_H_

#include "qnx_timer_interface.h"

class qnx_timer_interface_imp : public qnx_timer_interface
{
public:
    qnx_timer_interface_imp() = default;
    virtual ~ qnx_timer_interface_imp() = default;

    virtual int w_timer_create( clockid_t clock_id, struct sigevent * evp, timer_t * timerid ) override
    {
        return timer_create(clock_id, evp, timerid);
    }

    virtual int w_timer_delete( timer_t timerid ) override
    {
        return timer_delete(timerid);
    }

    virtual int w_timer_getexpstatus( timer_t timerid ) override
    {
        return timer_getexpstatus(timerid);
    }

    virtual int w_timer_settime( timer_t timerid, int flags,
                                const struct itimerspec * value, struct itimerspec * ovalue ) override
    {
        return timer_settime(timeid, flags, value, ovalue);
    }

    virtual int w_timer_gettime( timer_t timerid, struct itimerspec *value ) override
    {
        return timer_gettime(timerid, value);
    }
};
#endif // _QNX_TIMER_IMP_H_