/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "../interrupt/hobot-irq-router.h"

#define IRQ_ROUTER_DEV_PATH "/dev/irq_router"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t
hobot_irq_router_trig_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                             uint32_t group, uint32_t index)
{
    int32_t ret;
    int irq_router_fd = -1;

    irq_router_config_t config = {
        .sys = sys,
        .group = group,
        .index = index,
    };

    irq_router_fd = open(IRQ_ROUTER_DEV_PATH, O_RDONLY);
    if(irq_router_fd == -1) {
        pr_err("Open %s device failed\n", IRQ_ROUTER_DEV_PATH);
        return -EINVAL;
    }

    ret = ioctl(irq_router_fd, IRQROUTER_IOC_TRIG_SW_INT, &config);
    if (ret) {
        pr_err("Trig interrupt failed\n");
        close(irq_router_fd);
        return -EINVAL;
    }

    close(irq_router_fd);

    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t
hobot_irq_router_clear_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
                                    uint32_t group, uint32_t index)
{
    int32_t ret;
    int irq_router_fd = -1;
    irq_router_config_t config = {
        .sys = sys,
        .group = group,
        .index = index,
    };

    irq_router_fd = open(IRQ_ROUTER_DEV_PATH, O_RDONLY);
    if(irq_router_fd == -1) {
        pr_err("Open %s device failed\n", IRQ_ROUTER_DEV_PATH);
        return -EINVAL;
    }

    ret = ioctl(irq_router_fd, IRQROUTER_IOC_CLEAR_SW_INT, &config);
    if (ret) {
        pr_err("Clear interrupt failed\n");
        close(irq_router_fd);
        return -EINVAL;
    }

    close(irq_router_fd);

    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t
hobot_irq_router_check_sw_interrupt_status(enum hobot_irq_router_subsys_enum sys,
                                           uint32_t group, uint32_t index)
{
    int32_t ret;
    int irq_router_fd = -1;
    irq_router_config_t config = {
        .sys = sys,
        .group = group,
        .index = index,
    };

    irq_router_fd = open(IRQ_ROUTER_DEV_PATH, O_RDONLY);
    if(irq_router_fd == -1) {
        pr_err("Open %s device failed\n", IRQ_ROUTER_DEV_PATH);
        return -EINVAL;
    }

    ret = ioctl(irq_router_fd, IRQROUTER_IOC_CHECK_SW_INT, &config);
    if (ret < 0) {
        pr_err("Check interrupt status failed\n");
        close(irq_router_fd);
        return -EINVAL;
    }

    close(irq_router_fd);

    return ret;
}

