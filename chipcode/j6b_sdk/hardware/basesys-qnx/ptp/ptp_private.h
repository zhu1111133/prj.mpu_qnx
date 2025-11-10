/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * PTP 1588 clock support - private declarations for the core module.
 *
 * Copyright (C) 2010 OMICRON electronics GmbH
 */
#ifndef _PTP_PRIVATE_H_
#define _PTP_PRIVATE_H_

#include "osal.h"
#include "posix-clock.h"
#include "ptp_clock.h"
#include "ptp_clock_kernel.h"
#include <sys/poll.h>

#define PTP_MAX_TIMESTAMPS 128
#define PTP_BUF_TIMESTAMPS 30
#define PTP_DEFAULT_MAX_VCLOCKS 20

struct timestamp_event_queue {
    struct ptp_extts_event buf[PTP_MAX_TIMESTAMPS];
    int head;
    int tail;
    osal_spinlock_t lock;
};

struct ptp_clock {
	struct posix_clock clock;
	struct device dev;
	struct ptp_clock_info *info;
	dev_t devid;
	int index; /* index into clocks.map */
	struct timestamp_event_queue tsevq; /* simple fifo for time stamps */
	osal_mutex_t tsevq_mux; /* one process at a time reading the fifo */
	osal_mutex_t pincfg_mux; /* protect concurrent info->pin_config access */
	osal_waitqueue_t tsev_wq;
	iofunc_notify_t notify[3];  /* notify */
	int defunct; /* tells readers to go away when clock is being removed */
	long dialed_frequency; /* remembers the frequency adjustment */
};

/*
 * The function queue_cnt() is safe for readers to call without
 * holding q->lock. Readers use this function to verify that the queue
 * is nonempty before proceeding with a dequeue operation. The fact
 * that a writer might concurrently increment the tail does not
 * matter, since the queue remains nonempty nonetheless.
 */
static inline int queue_cnt(const struct timestamp_event_queue *q)
{
    /*
     * Paired with WRITE_ONCE() in enqueue_external_timestamp(),
     * ptp_read(), extts_fifo_show().
     */
    int cnt = __OSAL_READ_ONCE(q->tail) - __OSAL_READ_ONCE(q->head);
    return cnt < 0 ? PTP_MAX_TIMESTAMPS + cnt : cnt;
}

/*
 * see ptp_chardev.c
 */

/* caller must hold pincfg_mux */
long ptp_ioctl(struct posix_clock *pc,
	       unsigned int cmd, unsigned long arg);

int ptp_open(struct posix_clock *pc, fmode_t fmode);

ssize_t ptp_read(struct posix_clock *pc,
		 uint flags, char __user *buf, size_t cnt);

__poll_t ptp_poll(struct posix_clock *pc,
	      struct file *fp, struct poll_table_struct *wait);

#endif
