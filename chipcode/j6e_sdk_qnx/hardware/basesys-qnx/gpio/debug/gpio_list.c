#include <libgpio.h>
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <osal.h>
#include <string.h>
#include <gpio_interface.h>

// peri0 0x39ff5068 ~ 39ff50e4 39ff6018 ~ 39ff6094 480 ~ 511 39ff5040
// peri1 0x39ff50e8 ~ 39ff50fc 39ff6098 ~ 39ff60ac 474 ~ 479 39ff5040
// cam   0x370f4010 ~ 370f30a4 370f4010 ~ 370f4054 456 ~ 473 370f3040
// video 0x36090060 ~ 360900a0 360a0010 ~ 360a0050 439 ~ 455 36090040


struct gpio_reg g_io_regs = {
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

// 定义 gpio_group 结构体
struct gpio_group {
    const char *name;      // 名称
    uintptr_t base;        // GPIO 基地址
    uintptr_t mux_base;    // MUX 配置地址
    uintptr_t cfg_base;    // 配置基地址
    uintptr_t pwr_base;    // 电源管理地址
    uint32_t base_num;     // GPIO 起始编号
    uint32_t max_num;      // GPIO 最大编号
};

struct gpio_group g_gpio_group[] = {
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


int32_t read_one_bit(void *addr, uint32_t bit_index)
{
    return readl(addr) >> bit_index & 0x1;
}

char *read_irq_mode(void *addr, uint32_t bit_index)
{
    void* reg_intr_level = NULL;
	void* reg_intr_polar = NULL;
	void* reg_both_edge = NULL;
    int32_t level, polar, edge;

    reg_intr_level = addr + g_io_regs.intr_level;
    reg_intr_polar = addr + g_io_regs.intr_polar;
	reg_both_edge = addr + g_io_regs.intr_bothedge;
    level = read_one_bit(reg_intr_level, bit_index);
    polar = read_one_bit(reg_intr_polar, bit_index);
    edge = read_one_bit(reg_both_edge, bit_index);
    if (level == 1 && edge == 1) {
        return "both";
    }
    if (level == 1 && edge == 0 && polar == 1) {
        return "rising";
    }
    if (level == 1 && edge == 0 && polar == 0) {
        return "falling";
    }
    if (level == 0 && polar == 1) {
        return "high";
    }
    if (level == 0 && polar == 0) {
        return "low";
    }
    return "";
}
char * gpio_get_lo(int32_t cfg)
{
    int32_t value = (cfg >> 5)& 0x3;
    if (value == 0x2)
        return "hi";
    else if (value == 0x1)
        return "lo";
    else
        return "";
}

// 读取 GPIO 状态
void gpio_get_status(int32_t offset, int group_idx) {
    struct gpio_group *group = &g_gpio_group[group_idx];
    uint32_t value;
    // 映射地址
    void *base_map = osal_iomap(group->base, 0x1000);
    void *mux_map = osal_iomap(group->mux_base, 0x1000);
    void *cfg_map = osal_iomap(group->cfg_base, 0x1000);
    void *pwr_map = osal_iomap(group->pwr_base, 0x1000);
    // 打印结果
    printf("Num:[%d]", group->base_num + offset);
    printf(", Group:[%s]", group->name);

    uint32_t mux = readl(mux_map + offset * 0x4);
    uint32_t cfg = readl(cfg_map + offset * 0x4);

    printf(", mux:[0x%x]", mux);
    printf(", cfg:[0x%x](%s)", cfg, gpio_get_lo(cfg));
    if (mux != 3)
        goto iounmap;

    uint32_t dir = read_one_bit(base_map + g_io_regs.ddr, offset);
    printf(", Dir:[%s]", dir ? "out": "in");

    if (dir) {
        value = read_one_bit(base_map + g_io_regs.ext, offset);
        printf(", value:[%d]", value);
        goto iounmap;
    }
    else
        value = read_one_bit(base_map + g_io_regs.dr, offset);
    printf(", value:[%d]", value);

    uint32_t intr = read_one_bit(base_map + g_io_regs.intr_en, offset);
    printf(", irq:[%s]", intr ? "enable" : "disable");
    if (intr == 0)
        goto iounmap;
    char * intr_mode = read_irq_mode(base_map, offset);
    printf(", mode:[%s]", intr_mode);
iounmap:
    printf("\n");

    // 解除映射
    osal_iounmap(base_map);
    osal_iounmap(mux_map);
    osal_iounmap(cfg_map);
    osal_iounmap(pwr_map);
}

// 根据 GPIO 编号获取并打印状态
int32_t gpio_get_irq_value(int gpio_num) {
    int32_t offset;

    for (int i = 0; i < sizeof(g_gpio_group) / sizeof(g_gpio_group[0]); i++) {
        if (gpio_num >= g_gpio_group[i].base_num && gpio_num <= g_gpio_group[i].max_num) {
            offset = gpio_num - g_gpio_group[i].base_num;
            gpio_get_status(offset, i);
            return 0; // 成功处理后返回
        }
    }

    printf("Error: GPIO number %d not found in any group.\n", gpio_num);
    return -1; // GPIO 编号不在定义范围
}
int32_t gpio_show_list(char *name)
{
    for (int i = 0; i < sizeof(g_gpio_group) / sizeof(g_gpio_group[0]); i++) {
        if (strncmp(name, g_gpio_group[i].name, strlen(g_gpio_group[i].name) + 1) == 0) {
            for (int j = g_gpio_group[i].base_num; j <= g_gpio_group[i].max_num; j++)
               gpio_get_irq_value(j);
            return 0;
        }
    }
    printf("Error: Invalid name %s .\n", name);
    return -1; // GPIO 编号不在定义范围
}