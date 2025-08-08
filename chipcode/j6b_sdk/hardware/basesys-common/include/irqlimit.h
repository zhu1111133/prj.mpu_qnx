/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _IRQLIMIT_TYPES_H
#define _IRQLIMIT_TYPES_H

#define DEFAULT_IRQLIMIT_INTERVAL	(1000000000) // 1s
#define DEFAULT_IRQLIMIT_BURST		(5)

struct irqlimit_state {
	int		interval;
	int		burst;
	int		happened;
	int		overed;
	unsigned long	begin;
};

#define IRQLIMIT_STATE_INIT(name, interval_init, burst_init) {          \
		.interval	= interval_init,			\
		.burst		= burst_init,				\
	}

#define DEFINE_IRQLIMIT_STATE(name, interval_init, burst_init)		\
									\
	struct irqlimit_state name =					\
		IRQLIMIT_STATE_INIT(name, interval_init, burst_init)	\

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason 20_10_violation
#define singleirq_limitcheck(moduleid)					\
({									\
	static DEFINE_IRQLIMIT_STATE(_rs,				\
				      DEFAULT_IRQLIMIT_INTERVAL,	\
				      DEFAULT_IRQLIMIT_BURST);		\
						  			\
	if (!__ratelimit(&_rs))				                \
		diag_send_event_software(moduleid, EventId_IrqHighFrequency, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);	\
})


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason 20_10_violation
#define singleirq_limitcheck_diy(moduleid, interval, burst)		\
({									\
	static DEFINE_IRQLIMIT_STATE(_rs,				\
				      interval,				\
				      burst);				\
									\
	if (!__ratelimit(&_rs))				                \
		diag_send_event_software(moduleid, EventId_IrqHighFrequency, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);	\
})


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason 20_10_violation
#define multiirq_limitcheck_diy(moduleid, irq, minirq, maxirq, Interval, Burst)		\
({											\
	static uint32_t is_first = 1U;							\
	static struct irqlimit_state _rs[maxirq - minirq];				\
	if (is_first) {									\
		for (int i = 0; i < maxirq - minirq; i++) {				\
			_rs[i].interval = Interval;					\
			_rs[i].burst    = Burst;					\
		}									\
	}										\
	is_first=0;									\
	if (!__ratelimit(&_rs[irq - minirq]))						\
		diag_send_event_software(moduleid, EventId_IrqHighFrequency, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);	\
})

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason 20_10_violation
#define multiirq_limitcheck(moduleid, irq, minirq, maxirq)		\
({									\
	static uint32_t is_first = 1U;					\
	static struct irqlimit_state _rs[maxirq - minirq];		\
	if (is_first) {							\
		for (int i = 0; i < maxirq - minirq; i++) {		\
			_rs[i].interval = DEFAULT_IRQLIMIT_INTERVAL;	\
			_rs[i].burst    = DEFAULT_IRQLIMIT_BURST;	\
		}							\
	}								\
	is_first=0;							\
	if (!__ratelimit(&_rs[irq - minirq]))				\
		diag_send_event_software(moduleid, EventId_IrqHighFrequency, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);	\
})

static inline int __ratelimit(struct irqlimit_state *rs)
{
	int interval = rs->interval;
	int burst = rs->burst;
	int ret;
	unsigned long now = 0UL;

	if (interval == 0)
		return 1;

	if (rs->begin == 0UL)
		rs->begin = osal_time_get_ns();

	now = osal_time_get_ns();
	if (now > (rs->begin + (unsigned long)interval)) {
		if (rs->overed)
			rs->overed = 0;
		rs->begin   = now;
		rs->happened = 0;
	}
	if ((burst != 0) && (burst > rs->happened)) {
		rs->happened++;
		ret = 1;
	} else {
		rs->overed++;
		ret = 0;
	}

	return ret;
}

#endif /* _IRQLIMIT_TYPES_H */
