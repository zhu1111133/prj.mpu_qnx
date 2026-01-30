/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_LINUX_MISC_H__
#define __OSAL_LINUX_MISC_H__

static inline uint32_t osal_get_pid(void)
{
    return 0;
}

static inline uint32_t osal_get_random_u32(void)
{
    return 0;
}

static inline void osal_enable_irq(uint32_t irq)
{
}

static inline void osal_disable_irq(uint32_t irq)
{
}

#endif
