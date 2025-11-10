/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */
#ifndef __MIPI_COMMON_H__
#define __MIPI_COMMON_H__
#if defined __linux__
#include <linux/types.h>
#include <linux/io.h>
#elif defined __QNX__
#include "osal.h"
#endif

#define MAX_MIPI_RX						(6)	/*define max num of MIPI RX supported */
#define MAX_MIPI_TX						(2)	/*define max num of MIPI TX supported */
#define PARTIAL_GOOD_MIN_MIPI_RX		(1u) /*minimum MIPI RX id supported partial good*/
#define PARTIAL_GOOD_MAX_MIPI_RX		(2u) /*maximum MIPI RX id supported partial good*/
#define MAX_MIPI_DPHY_LANE_BITRATE		(4500)	/*max mipi bitrate of one lane */
#define MIN_MIPI_DPHY_LANE_BITRATE		(80)	/*min mipi bitrate of one lane */
#define MAX_MIPI_CPHY_LANE_BITRATE		(3500)	/*max mipi bitrate of one lane (3500Msps) */
#define MIN_MIPI_CPHY_LANE_BITRATE		(80)	/*min mipi bitrate of one lane (80Msps) */

#define ENABLE_CAMSYS					(0)		/*fixme, for isolation code without camsys. When camsys ready, please enable this */
#define VARIES_VAL						(0x0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define NAME(field)						#field
#define US_TO_NS						(1000)
#define MS_TO_US						(1000)
#define S_TO_NS							(1000000000)
#define S_TO_US							(1000000)

/*Define number of lanes*/
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum mipi_lane_num_e {
	LANES0, /*define mipi 0 lanes */
	LANES1, /*define mipi 1 lanes */
	LANES2, /*define mipi 2 lanes */
	LANES3, /*define mipi 3 lanes */
	LANES4, /*define mipi 4 lanes */
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum mipi_field_access_e {
	ACC_NONE,
	ACC_RO,
	ACC_RC,
	ACC_RW,
	ACC_WC,
	ACC_RWC,
	ACC_WO,
	ACC_MAX,
};

enum mipi_rx_phy_e {
	NORMAL_MIPI_RX_PHY,
	BACKUP_MIPI_RX_PHY,
	MAX_MIPI_RX_PHY,
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
struct reg_def_s {
	uint32_t	offset;
	char		*name;
};

struct reg_field_def_s {
	uint32_t					reg;
	char						*name;
	uint8_t						offset;
	uint8_t						length;
	enum mipi_field_access_e	access;
	uint32_t					defval;
};

/*Define MIPI lane bitrate*/
#define LANE_BITRATE_1500 1500	/*Lane bitrate 1500 */

#define MAX_SETTLE_TIME 0x3f	/*MAX settle time */

// #define DEBUG_ONLY
#define MIPI_CHECK_EN      (0)

#define MIPI_CSI_HOST_SPEC_1P4A (1)

#define NULL_OF_VC_ID       (0xFF)
#define MAX_OF_CSI_VC       (4)
#define MAX_OF_PHY_LANES    (4)
#define MAX_OF_MIPI_CHECK   (50)
#ifdef CONFIG_ARCH_HOBOT_PLAT_FPGA
#define CHECK_STEP_MS					(100)
#else
#define CHECK_STEP_MS					(1)
#endif

#if !defined __HOBOT_MIPI_UTILS_H__
#define MIPI_CSI2_DT_EMB_8         (0x12)
#define MIPI_CSI2_DT_YUV420_8      (0x18)
#define MIPI_CSI2_DT_YUV420_10     (0x19)
#define MIPI_CSI2_DT_YUV422_8      (0x1E)
#define MIPI_CSI2_DT_YUV422_10     (0x1F)
#define MIPI_CSI2_DT_RGB565        (0x22)
#define MIPI_CSI2_DT_RGB666        (0x23)
#define MIPI_CSI2_DT_RGB888        (0x24)
#define MIPI_CSI2_DT_RAW_24        (0x27)// New added in MIPI CSI-2 v3
#define MIPI_CSI2_DT_RAW_6         (0x28)
#define MIPI_CSI2_DT_RAW_7         (0x29)
#define MIPI_CSI2_DT_RAW_8         (0x2A)
#define MIPI_CSI2_DT_RAW_10        (0x2B)
#define MIPI_CSI2_DT_RAW_12        (0x2C)
#define MIPI_CSI2_DT_RAW_14        (0x2D)
#define MIPI_CSI2_DT_RAW_16        (0x2E)
#define MIPI_CSI2_DT_RAW_20        (0x2F)
#endif
enum mipi_phy_mode_e {
	MIPI_PHY_MODE_DPHY,	/*phy mode: dphy */
	MIPI_PHY_MODE_CDPHY_DPHY,	/*phy mode: dphy of cdphy */
	MIPI_PHY_MODE_CDPHY_CPHY	/*phy mode: cphy of cdphy */
};

#ifndef ARRAY_SIZE
	#define ARRAY_SIZE(ary) ((uint32_t)sizeof((ary))/(uint32_t)sizeof((ary)[0]))
#endif

#ifndef ARRAY_INFO
#define ARRAY_INFO(ary)	(ary), (uint32_t)ARRAY_SIZE((ary))
#endif

#ifndef MASK
	#define MASK(o, l) ((BIT(l) - 1UL) << o)
#endif

#ifdef DEBUG_ONLY
	#define mipi_read_reg(i, o) printk(KERN_INFO "[mipi]read %pK, 0x%04x\n", i, o)
#else
	#define mipi_read_reg(i, o) readl((i) + (o))
#endif

#ifdef DEBUG_ONLY
	#define mipi_write_reg(i, o, v) printk(KERN_INFO "[mipi]write %pK, 0x%04x 0x%04x\n", i, o, v)
#else
	#define mipi_write_reg(i, o, v) writel((v), (i) + (o))
#endif

#define mipi_set_field_val(rv, fv, o, l) {\
	rv = ((rv) & ~(MASK((o), (l)))) | (((fv) << (o)) & MASK((o), (l)));\
}

#define mipi_get_field_val(v, o, l) (((v) & MASK((o), (l))) >> (o))

#ifdef DEBUG_ONLY
#define mipi_read_field(i, ro, fo, l) {\
	printk(KERN_INFO "[mipi]read %pK 0x%04x [%d:%d]\n", i, ro, fo + l - 1U, fo);\
}
#else
#define mipi_read_field(i, ro, fo, l) {\
	val = readl((i) + (ro));\
	val = mipi_get_field_val((val), (fo), (l));\
}
#endif

#ifdef DEBUG_ONLY
#define mipi_write_field(i, ro, fo, l, v) {\
	printk(KERN_INFO "[mipi]write %pK 0x%04x [%d:%d] 0x%04x\n", i, ro, fo + l - 1U, fo, v);\
}
#else
#define mipi_write_field(i, ro, fo, l, v) {\
	val = readl((i) + (ro));\
	val = (val & ~(MASK((fo), (l)))) | (((uint64_t)(v) << (fo)) & MASK((fo), (l)));\
	writel(val, (i) + (ro));\
}
#endif

#define mipi_dump_regs(i, s) \
do {\
    uint32_t offset = 0;\
    printk(KERN_INFO "================ Resiter Dump ================\n");\
    for (offset = 0; offset < s; offset+=4) {\
        uint32_t val = mipi_read_reg((i), (offset));\
        if (val)\
            printk(KERN_INFO "[mipi] dump 0x%x+0x%04x:0x%08x", i, offset, val);\
    }\
} while (0)

/**
 * @brief Remap a not (necessarily) aligned port region
 * @param phys_addr physical address to map
 * @param size to map
 * @return result of map
 */
void __iomem *_short_map(uint64_t phys_addr, uint64_t size);

/**
 * @brief Unmap a region obtained with short_remap
 * @param virt_addr virtual address to unmap
 * @return none
 */
void _short_unmap(void *virt_add);
#endif//__MIPI_COMMON_H__
