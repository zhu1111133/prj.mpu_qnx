#ifndef __OSAL_QNX_H__
#define __OSAL_QNX_H__
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/ioctl.h>
#include <ctype.h>

#ifndef __user
#define __user
#endif

#include "osal_debug.h"
#include "osal_spinlock.h"
#include "osal_alloc.h"
#include "osal_atomic.h"
#include "osal_bitops.h"
#include "osal_complete.h"
#include "osal_fifo.h"
#include "osal_io.h"
#include "osal_list.h"
#include "osal_mutex.h"
#include "osal_semaphore.h"
#include "osal_thread.h"
#include "osal_time.h"
#include "osal_waitqueue.h"
#include "osal_misc.h"

#ifndef OSAL_TEST
#include "../linux_compat/linux_compat.h"
#endif

#endif
