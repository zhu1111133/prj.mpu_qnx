/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_LINUX_MISC_H__
#define __OSAL_LINUX_MISC_H__

#include <linux/random.h>
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <linux/bug.h>

static inline uint32_t osal_get_pid(void)
{
    return (uint32_t)task_pid_nr(current->group_leader);
}

static inline uint32_t osal_get_random_u32(void)
{
    return get_random_u32();
}

static inline void osal_enable_irq(uint32_t irq)
{
    enable_irq(irq);
}

static inline void osal_disable_irq(uint32_t irq)
{
    disable_irq(irq);
}

static inline void osal_disable_irq_nosync(uint32_t irq)
{
	disable_irq_nosync(irq);
}

#define osal_panic  panic


#endif
