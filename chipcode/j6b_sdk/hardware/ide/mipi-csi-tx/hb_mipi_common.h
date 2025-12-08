/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_MIPI_COMMON_H
#define HB_MIPI_COMMON_H

#if defined(HOBOT_MCU_CAMSYS)
#include <camsys_common.h>
#endif
#ifdef __linux__
#include <linux/types.h>
#endif


#ifndef MIPI_PRINT_INFO
#define MIPI_PRINT_INFO "MIPI"
#endif

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef ARRAY_INFO
#define ARRAY_INFO(ary)	(ary), (uint32_t)ARRAY_SIZE((ary))
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_INFO(format, ...) \
		osal_pr_info("[I|%s|%s+%d]: " format  , \
		 MIPI_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_WARN(format, ...) \
		osal_pr_warn("[W|%s|%s+%d]: " format  , \
		 MIPI_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_DBG(format, ...) \
		osal_pr_debug("[D|%s|%s+%d]: " format  , \
		 MIPI_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_ERR(format, ...) \
		osal_pr_err("[E|%s|%s+%d]: " format  , \
		 MIPI_PRINT_INFO, __FILENAME__, __LINE__, ##__VA_ARGS__);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define MAX_MIPI_TX						(2)	/*define max num of MIPI TX supported */
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define MAX_MIPI_TX						(1)	/*define max num of MIPI TX supported */
#endif
#define MAX_MIPI_DPHY_LANE_BITRATE		(4500)	/*max mipi bitrate of one lane */
#define MIN_MIPI_DPHY_LANE_BITRATE		(80)	/*min mipi bitrate of one lane */
#define SRCAL_LANE_RATE_THR			(1500U)
#define MIPI_CSI_TX_HD_FIFO_EMPTYZ	(0x1UL << 0)
#define MIPI_CSI_TX_PL_FIFO_EMPTYZ	(0x1UL << 1)
#define MIPI_CSI_TX_HD_FIFO_FULL	(0x1UL << 2)
#define MIPI_CSI_TX_PL_FIFO_FULL	(0x1UL << 3)

#define ENABLE_CAMSYS		(0)		/*fixme, for isolation code without camsys. When camsys ready, please enable this */
#define VARIES_VAL			(0x0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MIPI_REG_NAME(field)			#field

/*Define number of lanes*/
enum mipi_lane_num_e {
	LANES0, /*define mipi 0 lanes */
	LANES1, /*define mipi 1 lanes */
	LANES2, /*define mipi 2 lanes */
	LANES3, /*define mipi 3 lanes */
	LANES4, /*define mipi 4 lanes */
};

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

struct mipi_reg_info_t {
	uint32_t	offset;
	char		*reg_name;
};

struct mipi_reg_field_info_t {
	uint32_t					reg_offset;
	char						*field_name;
	uint8_t						field_offset;
	uint8_t						field_length;
	enum mipi_field_access_e	access;
	uint32_t					reset_val;
};

/*Define MIPI lane bitrate*/
#define LANE_BITRATE_1500 1500	/*Lane bitrate 1500 */

#define MAX_SETTLE_TIME 0x3f	/*MAX settle time */

//#define DEBUG_ONLY
#define MIPI_CHECK_EN      (0)

#define MIPI_CSI_HOST_SPEC_1P4A (1)

#define NULL_OF_VC_ID       (0xFF)
#define MAX_OF_CSI_VC       (4U)
#define MAX_OF_PHY_LANES    (4U)
#define MAX_OF_MIPI_CHECK   (50U)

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

enum hobot_mipi_data_type {
	DT_YUV420_8,
	DT_YUV420_10,
	DT_YUV422_8,
	DT_YUV422_10,
	DT_RGB565,
	DT_RGB888,
	DT_RAW_24,
	DT_RAW_6,
	DT_RAW_7,
	DT_RAW_8,
	DT_RAW_10,
	DT_RAW_12,
	DT_RAW_14,
	DT_RAW_16,
	DT_RAW_20,
};

#ifndef MASK
	#define MASK(o, l) ((BIT(l) - 1U) << (o))
#endif

#ifdef DEBUG_ONLY
	#define mipi_read_reg(i, o) printk(KERN_INFO "[mipi]read %pK, 0x%04x\n", (i), (o))
#else
	#define mipi_read_reg(i, o) readl((i)+(o))
#endif

#ifdef DEBUG_ONLY
	#define mipi_write_reg(i, o, v) printk(KERN_INFO "[mipi]write %pK, 0x%04x 0x%04x\n", (i), (o), (v))
#else
	#define mipi_write_reg(i, o, v) writel((v), (i)+(o))
#endif

#define mipi_set_field_val(rv, fv, o, l) {\
	(rv) = ((rv) & ~((uint32_t)MASK((o), (l)))) | (((fv) << (o)) & (uint32_t)MASK((o), (l)));\
}

#define mipi_get_field_val(v, o, l) (((v) & (uint32_t)MASK((o), (l))) >> (o))

#ifdef DEBUG_ONLY
#define mipi_read_field(i, ro, fo, l) {\
	printk(KERN_INFO "[mipi]read %pK 0x%04x [%d:%d]\n", (i), (ro), (fo) + (l) - 1, (fo));\
}
#else
#define mipi_read_field(i, ro, fo, l) {\
	val = readl((i) + (ro));\
	val = mipi_get_field_val(val, (fo), (l));\
}
#endif

#ifdef DEBUG_ONLY
#define mipi_write_field(i, ro, fo, l, v) {\
	printk(KERN_INFO "[mipi]write %pK 0x%04x [%d:%d] 0x%04x\n", (i), (ro), (fo) + (l) - 1, (fo), (v));\
}
#else
#define mipi_write_field(i, ro, fo, l, v) {\
	val = readl((i) + (ro));\
	val = (val & ~((uint32_t)MASK((fo), (l)))) | (((v) << (fo)) & (uint32_t)MASK((fo), (l)));\
	writel(val, (i) + (ro));\
}
#endif

#define mipi_dump_regs(i, s) \
do {\
    uint32_t offset = 0;\
    printk(KERN_INFO "================ Resiter Dump ================\n");\
    for (offset = 0; offset < (s); offset+=4) {\
        uint32_t val = mipi_read_reg((i), offset);\
        if (val)\
            printk(KERN_INFO "[mipi] dump 0x%x+0x%04x:0x%08x", (i), offset, val);\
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

#define DPHY_TEST_CLK_RESETN (0x00000000)
#define DPHY_TEST_EN_RESETN  (0x00000000)

#define EN_WRITEDATA         (0x0)
#define EN_WRITEADDR         (0x1)

enum mipi_phy_test_clk_st_e {
	TEST_CLK_LOW,
	TEST_CLK_HIGH,
	TEST_CLK_MODE_MAX,
};


#define BIT_15_8(n)          (((n) >> 8U) & 0xffU)
#define BIT_7_0(n)           ((n) & 0xffU)

#endif//HB_MIPI_COMMON_H
