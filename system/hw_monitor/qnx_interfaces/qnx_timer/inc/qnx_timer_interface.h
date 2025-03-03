#ifndef _QNX_TIMER_INTERFACE_H_
#define _QNX_TIMER_INTERFACE_H_

#include <time.h>
#include <signal.h>

class qnx_timer_interface{
public:
    virtual ~qnx_timer_interface(){};
    virtual int w_timer_create( clockid_t clock_id, struct sigevent * evp, timer_t * timerid )=0;
    virtual int w_timer_delete( timer_t timerid )=0;
    virtual int w_timer_getexpstatus( timer_t timerid )=0;
    virtual int w_timer_settime( timer_t timerid, int flags,
                                const struct itimerspec * value, struct itimerspec * ovalue )=0;
    virtual int w_timer_gettime( timer_t timerid, struct itimerspec *value ) = 0;
};


#endif // _QNX_TIMER_INTERFACE_H_