#ifndef __OSAL_H__
#define __OSAL_H__

#ifdef __linux__
#include <linux/types.h>
#include <linux/ioctl.h>
#include <linux/errno.h>
#include <asm/io.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/seq_file.h>
#include <linux/fs.h>
#include <linux/debugfs.h>
#include <linux/of.h>
#include <linux/of_address.h>
#endif

#include "osal_spinlock.h"
#include "osal_alloc.h"
#include "osal_atomic.h"
#include "osal_bitops.h"
#include "osal_complete.h"
#include "osal_debug.h"
#include "osal_fifo.h"
#include "osal_io.h"
#include "osal_list.h"
#include "osal_mutex.h"
#include "osal_semaphore.h"
#include "osal_thread.h"
#include "osal_time.h"
#include "osal_waitqueue.h"
#include "osal_misc.h"
#include "osal_moduleparam.h"

#endif
