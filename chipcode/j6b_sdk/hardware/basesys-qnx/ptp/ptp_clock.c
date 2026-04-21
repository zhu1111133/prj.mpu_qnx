// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * PTP 1588 clock support
 *
 * Copyright (C) 2010 OMICRON electronics GmbH
 */
#include "posix-clock.h"
#include "ptp_private.h"
#include "timex.h"

#define PTP_MAX_ALARMS 4
#define PTP_MAX_SOURCES 16
#define PTP_PPS_DEFAULTS (PPS_CAPTUREASSERT | PPS_OFFSETASSERT)
#define PTP_PPS_EVENT PPS_CAPTUREASSERT
#define PTP_PPS_MODE (PTP_PPS_DEFAULTS | PPS_CANWAIT | PPS_TSFMT_TSPEC)
#define KTIME_MAX           ((s64)~((u64)1 << 63))
#define KTIME_SEC_MAX           (KTIME_MAX / NSEC_PER_SEC)

static int ptp_clocks_map;

/* Convert ktime_t to nanoseconds */
static inline s64 ktime_to_ns(const ktime_t kt)
{
    return kt;
}

/**
 * ktime_set - Set a ktime_t variable from a seconds/nanoseconds value
 * @secs:   seconds to set
 * @nsecs:  nanoseconds to set
 *
 * Return: The ktime_t representation of the value.
 */
static inline ktime_t ktime_set(const s64 secs, const unsigned long nsecs)
{
    if (unlikely(secs >= KTIME_SEC_MAX))
        return KTIME_MAX;

    return secs * NSEC_PER_SEC + (s64)nsecs;
}

/* convert a timespec to ktime_t format: */
static inline ktime_t timespec_to_ktime(struct timespec ts)
{
    return ktime_set(ts.tv_sec, (unsigned long)ts.tv_nsec);
}

static int idr_alloc(int *idr)
{
	int id = 0;
	unsigned int *tmp = (unsigned int *)idr;
	for (id = 0; id < PTP_MAX_SOURCES; id++) {
		if ((*tmp & ((unsigned int)1 << (unsigned int)id)) == 0U) {
			*tmp |= ((unsigned int)1 << (unsigned int)id);
			return id;
		}
	}

	return -ENOSPC;
}

static void idr_remove(int *idr, int id)
{
	unsigned int *tmp = (unsigned int *)idr;
	*tmp &= ~((unsigned int)1 << (unsigned int)id);
}

/* time stamp event queue operations */

static inline int queue_free(struct timestamp_event_queue *q)
{
	return PTP_MAX_TIMESTAMPS - queue_cnt(q) - 1;
}

static void enqueue_external_timestamp(struct timestamp_event_queue *queue,
				       struct ptp_clock_event *src)
{
	struct ptp_extts_event *dst;
	unsigned long flags;
	s64 seconds;
	u32 remainder;

	seconds = (s64)div_u64_rem(src->timestamp, 1000000000, &remainder);

	osal_spin_lock_irqsave(&queue->lock, &flags);

	dst = &queue->buf[queue->tail];
	dst->index = (unsigned int)src->index;
	dst->t.sec = seconds;
	dst->t.nsec = remainder;

	/* Both WRITE_ONCE() are paired with READ_ONCE() in queue_cnt() */
	if (0 == queue_free(queue))
		WRITE_ONCE((queue->head), ((queue->head + 1) % PTP_MAX_TIMESTAMPS));

	WRITE_ONCE((queue->tail), ((queue->tail + 1) % PTP_MAX_TIMESTAMPS));

	osal_spin_unlock_irqrestore(&queue->lock, &flags);
}

/* posix clock implementation */

static int ptp_clock_getres(struct posix_clock *pc, struct timespec *tp)
{
	tp->tv_sec = 0;
	tp->tv_nsec = 1;
	return 0;
}

static int ptp_clock_settime(struct posix_clock *pc, const struct timespec *tp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct ptp_clock *ptp = container_of(pc, struct ptp_clock, clock);

	return  ptp->info->settime64(ptp->info, tp);
}

static int ptp_clock_gettime(struct posix_clock *pc, struct timespec *tp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct ptp_clock *ptp = container_of(pc, struct ptp_clock, clock);
	int err;

	if (ptp->info->gettimex64 != NULL)
		err = ptp->info->gettimex64(ptp->info, tp, NULL);
	else
		err = ptp->info->gettime64(ptp->info, tp);
	return err;
}

static int ptp_clock_adjtime(struct posix_clock *pc, struct __kernel_timex *tx)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct ptp_clock *ptp = container_of(pc, struct ptp_clock, clock);
	struct ptp_clock_info *ops;
	int err = -EOPNOTSUPP;

	ops = ptp->info;

	if (tx->modes & ADJ_SETOFFSET) {
		struct timespec ts;
		ktime_t kt;
		s64 delta;

		ts.tv_sec  = tx->time.tv_sec;
		ts.tv_nsec = tx->time.tv_usec;

		if (0U == (tx->modes & ADJ_NANO))
			ts.tv_nsec *= 1000;

		if (ts.tv_nsec >= NSEC_PER_SEC)
			return -EINVAL;

		kt = timespec_to_ktime(ts);
		delta = ktime_to_ns(kt);
		err = ops->adjtime(ops, delta);
	} else if ((tx->modes & ADJ_FREQUENCY) != 0U) {
		long ppb = scaled_ppm_to_ppb(tx->freq);
		if (ppb > ops->max_adj || ppb < -ops->max_adj)
			return -ERANGE;
		if (ops->adjfine != NULL)
			err = ops->adjfine(ops, tx->freq);
		else
			err = ops->adjfreq(ops, ppb);
		ptp->dialed_frequency = tx->freq;
	} else if ((tx->modes & ADJ_OFFSET) != 0U) {
		if (ops->adjphase != NULL) {
			s32 offset = (s32)tx->offset;

			if (0U == (tx->modes & ADJ_NANO))
				offset *= NSEC_PER_USEC;

			err = ops->adjphase(ops, offset);
		}
	} else if (tx->modes == 0U) {
		tx->freq = ptp->dialed_frequency;
		err = 0;
	} else {

	}

	return err;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct posix_clock_operations ptp_clock_ops = {
	.owner		= THIS_MODULE,
	.clock_adjtime	= ptp_clock_adjtime,
	.clock_gettime	= ptp_clock_gettime,
	.clock_getres	= ptp_clock_getres,
	.clock_settime	= ptp_clock_settime,
	.ioctl		= ptp_ioctl,
	.open		= ptp_open,
	.poll		= ptp_poll,
	.read		= ptp_read,
};

#if 0
static void ptp_clock_release(struct device *dev)
{
    struct ptp_clock *ptp = container_of(dev, struct ptp_clock, dev);

    idr_remove(&ptp_clocks_map, ptp->index);
    osal_free(ptp);
}
#endif

/* public interface */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
struct ptp_clock *ptp_clock_register(struct ptp_clock_info *info,
				     struct device *parent)
{
	struct ptp_clock *ptp;
	int err = 0, index;

	if (info->n_alarm > PTP_MAX_ALARMS)
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return ERR_PTR(-EINVAL);

	/* Initialize a clock structure. */
	err = -ENOMEM;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ptp = osal_malloc(sizeof(struct ptp_clock));
	if (ptp == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto no_memory;
	memset((void *)ptp, 0, sizeof(struct ptp_clock));

	index = idr_alloc(&ptp_clocks_map);
	if (index < 0) {
		err = index;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto no_slot;
	}

	ptp->clock.ops = ptp_clock_ops;
	ptp->info = info;
	ptp->devid = (dev_t)index;
	ptp->index = index;
	osal_spin_init(&ptp->tsevq.lock);
	osal_mutex_init(&ptp->tsevq_mux);
	osal_mutex_init(&ptp->pincfg_mux);
	osal_waitqueue_init(&ptp->tsev_wq);

	/* Initialize a new device of our class in our clock structure. */
	ptp->dev.parent = parent;
	dev_set_drvdata(&ptp->dev, ptp);
	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
	snprintf(ptp->dev.name, sizeof(ptp->dev.name), "ptp%d", ptp->index);

	/* Create a posix clock and link it to the device. */
	err = posix_clock_register(&ptp->clock, &ptp->dev);
	if (err != 0) {
		put_device(&ptp->dev);

		osal_pr_err("failed to create posix clock\n");
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return ERR_PTR(err);
	}

	return ptp;

no_slot:
	osal_free(ptp);
no_memory:
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return ERR_PTR(err);
}
EXPORT_SYMBOL(ptp_clock_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int ptp_clock_unregister(struct ptp_clock *ptp)
{
	ptp->defunct = 1;
	osal_wake_up(&ptp->tsev_wq);

	/* Release the clock's resources. */
	posix_clock_unregister(&ptp->clock);

	idr_remove(&ptp_clocks_map, ptp->index);
    osal_free(ptp);

	return 0;
}
EXPORT_SYMBOL(ptp_clock_unregister);

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void ptp_clock_event(struct ptp_clock *ptp, struct ptp_clock_event *event)
{
	enqueue_external_timestamp(&ptp->tsevq, event);
	osal_wake_up(&ptp->tsev_wq);
}
EXPORT_SYMBOL(ptp_clock_event);
