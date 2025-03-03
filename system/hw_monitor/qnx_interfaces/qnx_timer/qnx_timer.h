#ifndef _QNX_TIMER_H_
#define _QNX_TIMER_H_

#ifdef UNIT_TEST
#include "mock/qnx_timer_mock.h"
using qnx_timer = qnx_timer_imp;
#else
#include "imp/qnx_timer_imp.h"
using qnx_timer = qnx_timer_mock;
#endif

#endif // _QNX_TIMER_H_