#include <libgpio.h>
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <osal.h>
#include <string.h>
#include <gpio_interface.h>
#include "gpio_resmgr.h"

// peri0 0x39ff5068 ~ 39ff50e4 39ff6018 ~ 39ff6094 480 ~ 511 39ff5040
// peri1 0x39ff50e8 ~ 39ff50fc 39ff6098 ~ 39ff60ac 474 ~ 479 39ff5040
// cam   0x370f4010 ~ 370f30a4 370f4010 ~ 370f4054 456 ~ 473 370f3040
// video 0x36090060 ~ 360900a0 360a0010 ~ 360a0050 439 ~ 455 36090040

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static struct gpio_reg g_io_regs = {
    .dr = 0x0,
    .ddr = 0x4,
    .intr_en = 0x30,
    .intr_mask = 0x34,
    .intr_level = 0x38,
    .intr_polar = 0x3c,
    .intr_status = 0x40,
    .intr_raw_status = 0x44,
    .eoi = 0x4c,
    .ext = 0x50,
    .intr_bothedge = 0x68,
};


struct gpio_group {
    const char *name;      // 名称
    uintptr_t base;        // GPIO 基地址
    uintptr_t mux_base;    // MUX 配置地址
    uintptr_t cfg_base;    // 配置基地址
    uintptr_t pwr_base;    // 电源管理地址
    uint32_t base_num;     // GPIO 起始编号
    uint32_t max_num;      // GPIO 最大编号
};

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static struct gpio_group g_gpio_group[] = {
    {
        .name = "peri0",
        .base = 0x394f0000,
        .mux_base = 0x39ff5068,
        .cfg_base = 0x39ff6018,
        .pwr_base = 0x39ff5040,
        .base_num = 480,
        .max_num = 511,
    },
        {
        .name = "peri1",
        .base = 0x39500000,
        .mux_base = 0x39ff50e8,
        .cfg_base = 0x39ff6098,
        .pwr_base = 0x39ff5040,
        .base_num = 474,
        .max_num = 479,
    },
        {
        .name = "camsys",
        .base = 0x370f5000,
        .mux_base = 0x370f3060,
        .cfg_base = 0x370f4010,
        .pwr_base = 0x370f3040,
        .base_num = 456,
        .max_num = 473,
    },
        {
        .name = "video",
        .base = 0x0360b0000,
        .mux_base = 0x36090060,
        .cfg_base = 0x360a0010,
        .pwr_base = 0x36090040,
        .base_num = 439,
        .max_num = 455,
    },

};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static struct gpio_group g_gpio_group[] = {
    {
        .name = "peri0",
        .base = 0x2500a000,
        .mux_base = 0x25009060,
        .cfg_base = 0x25008010,
        .pwr_base = 0x25009040,
        .base_num = 480,
        .max_num = 511,
    },
        {
        .name = "peri1",
        .base = 0x2500b000,
        .mux_base = 0x250090e0,
        .cfg_base = 0x25008090,
        .pwr_base = 0x25009040,
        .base_num = 457,
        .max_num = 479,
    },
        {
        .name = "camsys",
        .base = 0x24063000,
        .mux_base = 0x24060060,
        .cfg_base = 0x24061010,
        .pwr_base = 0x24061040,
        .base_num = 449,
        .max_num = 456,
    },
};
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static uint32_t read_one_bit(uintptr_t addr, uint32_t bit_index)
{

//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    return (readl(addr) >> bit_index & 0x1U);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static char *read_irq_mode(uintptr_t addr, uint32_t bit_index)
{
    uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
    uint32_t level, polar, edge;

//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    reg_intr_level = addr + g_io_regs.intr_level;
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    reg_intr_polar = addr + g_io_regs.intr_polar;
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg_both_edge = addr + g_io_regs.intr_bothedge;
    level = read_one_bit(reg_intr_level, bit_index);
    polar = read_one_bit(reg_intr_polar, bit_index);
    edge = read_one_bit(reg_both_edge, bit_index);
    if (level == 1u && edge == 1u) {
        return "both";
    }
    if (level == 1u && edge == 0u && polar == 1u) {
        return "rising";
    }
    if (level == 1u && edge == 0u && polar == 0u) {
        return "falling";
    }
    if (level == 0u && polar == 1u) {
        return "high";
    }
    if (level == 0u && polar == 0u) {
        return "low";
    }
    return "";
}

static char * gpio_get_lo(uint32_t cfg)
{
    uint32_t value = (cfg >> 5u)& 0x3u;

    if (value == 0x2u)
        return "hi";
    else if (value == 0x1u)
        return "lo";
    else
        return "";
}

static void gpio_get_status(uint32_t offset, uint32_t group_idx)
{
    struct gpio_group *group = &g_gpio_group[group_idx];
    uint32_t value;
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    uintptr_t base_map = (uintptr_t)osal_iomap(group->base, 0x1000);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    uintptr_t mux_map = (uintptr_t)osal_iomap(group->mux_base, 0x1000);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    uintptr_t cfg_map = (uintptr_t)osal_iomap(group->cfg_base, 0x1000);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    uintptr_t pwr_map = (uintptr_t)osal_iomap(group->pwr_base, 0x1000);

    printf("Num:[%d]", group->base_num + offset);
    printf(", Group:[%s]", group->name);


    uint32_t mux = readl(mux_map + (uint64_t)offset * 0x4u);
    uint32_t cfg = readl(cfg_map + (uint64_t)offset * 0x4u);

    printf(", mux:[0x%x]", mux);
    printf(", cfg:[0x%x](%s)", cfg, gpio_get_lo(cfg));
    if (mux != 3U)
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto iounmap;

    uint32_t dir = (unsigned int)read_one_bit(base_map + g_io_regs.ddr, (unsigned int)offset);
    printf(", Dir:[%s]", dir>0U ? "out": "in");

    if (dir) {
        value = (unsigned int)read_one_bit(base_map + g_io_regs.dr, (unsigned int)offset);
        printf(", value:[%d]", value);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto iounmap;
    }
    else
        value = (unsigned int)read_one_bit(base_map + g_io_regs.ext, (unsigned int)offset);
    printf(", value:[%d]", value);

    uint32_t intr = (unsigned int)read_one_bit(base_map + g_io_regs.intr_en, (unsigned int)offset);
    printf(", irq:[%s]", intr>0U ? "enable" : "disable");
    if (intr == 0U)
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto iounmap;
    char * intr_mode = read_irq_mode(base_map, (unsigned int)offset);
    printf(", mode:[%s]", intr_mode);
iounmap:
    printf("\n");
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    osal_iounmap((void *)base_map);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    osal_iounmap((void *)mux_map);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    osal_iounmap((void *)cfg_map);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    osal_iounmap((void *)pwr_map);
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t gpio_get_irq_value(uint gpio_num) {
    uint32_t offset;

    for (uint32_t i = 0; i < sizeof(g_gpio_group) / sizeof(g_gpio_group[0]); i++) {
        if (gpio_num >= (g_gpio_group[i].base_num) && gpio_num <= (g_gpio_group[i].max_num)) {
            offset = gpio_num - g_gpio_group[i].base_num;
            gpio_get_status(offset, i);
            return 0;
        }
    }

    printf("Error: GPIO number %d not found in any group.\n", gpio_num);
    return -1;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t gpio_show_list(char *name)
{
    for (uint32_t i = 0; i < sizeof(g_gpio_group) /sizeof(g_gpio_group[0]); i++) {
        if (strncmp(name, g_gpio_group[i].name, strlen(g_gpio_group[i].name) + 1U) == 0) {
            for (uint32_t j = g_gpio_group[i].base_num; j <= g_gpio_group[i].max_num; j++)
               gpio_get_irq_value(j);
            return 0;
        }
    }
    printf("Error: Invalid name %s .\n", name);
    return -1;
}