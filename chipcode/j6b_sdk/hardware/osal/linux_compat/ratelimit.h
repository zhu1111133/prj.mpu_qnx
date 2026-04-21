/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_RATELIMIT_TYPES_H
#define _LINUX_RATELIMIT_TYPES_H


#define DEFAULT_RATELIMIT_INTERVAL	(1000000000) // 1s
#define DEFAULT_RATELIMIT_BURST		(5)

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ratelimit_state {
	// raw_spinlock_t	lock;		/* protect the state */

	int		interval;
	int		burst;
	int		printed;
	int		missed;
	unsigned long	begin;
	unsigned long	flags;
};

#define RATELIMIT_STATE_INIT_FLAGS(name, interval_init, burst_init, flags_init) { \
		.interval	= interval_init,				  \
		.burst		= burst_init,					  \
		.flags		= flags_init,					  \
	}

#define RATELIMIT_STATE_INIT(name, interval_init, burst_init) \
	RATELIMIT_STATE_INIT_FLAGS((name), (interval_init), (burst_init), (0))

#define DEFINE_RATELIMIT_STATE(name, interval_init, burst_init)		\
									\
	struct ratelimit_state name =					\
		RATELIMIT_STATE_INIT(name, interval_init, burst_init)	\

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define printk_ratelimited(fmt, ...)					\
({									\
	static DEFINE_RATELIMIT_STATE(_rs,				\
				      DEFAULT_RATELIMIT_INTERVAL,	\
				      DEFAULT_RATELIMIT_BURST);		\
									\
	if (__ratelimit(&_rs, __func__))				\
		osal_pr_info(fmt, ##__VA_ARGS__);				\
})

static inline int __ratelimit(struct ratelimit_state *rs, const char *func)
{
	/* Paired with WRITE_ONCE() in .proc_handler().
	 * Changing two values seperately could be inconsistent
	 * and some message could be lost.  (See: net_ratelimit_state).
	 */
	int interval = rs->interval;
	int burst = rs->burst;
	// unsigned long flags;
	int ret;
	unsigned long now = 0UL;

	if (interval == 0)
		return 1;

	/*
	 * If we contend on this state's lock then almost
	 * by definition we are too busy to print a message,
	 * in addition to the one that will be printed by
	 * the entity that is holding the lock already:
	 */
	// if (!raw_spin_trylock_irqsave(&rs->lock, flags))
	// 	return 0;

	if (rs->begin == 0UL)
		rs->begin = osal_time_get_ns();

	now = osal_time_get_ns();
	if (now > (rs->begin + (unsigned long)interval)) {
		if (rs->missed) {
			osal_pr_warn("%s: %d callbacks suppressed\n",
						func, rs->missed);
			rs->missed = 0;
		}
		rs->begin   = now;
		rs->printed = 0;
	}
	if ((burst != 0) && (burst > rs->printed)) {
		rs->printed++;
		ret = 1;
	} else {
		rs->missed++;
		ret = 0;
	}
	// raw_spin_unlock_irqrestore(&rs->lock, flags);

	return ret;
}

#endif /* _LINUX_RATELIMIT_TYPES_H */
