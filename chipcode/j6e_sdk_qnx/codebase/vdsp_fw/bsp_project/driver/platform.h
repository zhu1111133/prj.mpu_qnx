/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef HB_VDSP_PLATFORM_H
#define HB_VDSP_PLATFORM_H

#include <stdint.h>
#include "hb_vdsp_common.h"

#define THREAD_STACK_CONST_VAL 0x55

#define WTD_TIMEOUT (1000)

#define VDSP0_VIC 0x43850224
#define VDSP1_VIC 0x43850234
#define ACORE_VIC 0x43850204

#define VDSP0_GEN_VIC 0x43850220
#define VDSP1_GEN_VIC 0x43850230

#define US_PER_S (1000000u)

#define CONST_0X1 0x1u
#define CONST_0X100 0x100u
#define CONST_0X10000 0x10000u
#define CONST_0X1000000 0x1000000u

#define BIT_17 (17)
#define BIT_8 (8)
#define BIT_25 (25)
#define BIT_4 (4)
#define BIT_5 (5)
#define BIT_8 (8)
#define BIT_16 (16)
#define BIT_24 (24)
#define BIT_28 (28)

#define VALUE_2 (2)
#define VALUE_2U (2U)
#define VALUE_3 (3)
#define VALUE_3U (3U)
#define VALUE_4 (4)
#define VALUE_4U (4U)
#define VALUE_5 (5)
#define VALUE_5U (5U)
#define VALUE_6 (6)
#define VALUE_6U (6U)
#define VALUE_7 (7)
#define VALUE_7U (7U)
#define VALUE_8 (8)
#define VALUE_8U (8U)
#define VALUE_9 (9)
#define VALUE_9U (9U)
#define VALUE_10U (10U)
#define VALUE_11U (11U)

#define CONST_1 (1u)
#define CONST_2 (2u)
#define CONST_3 (3u)
#define CONST_4 (4u)
#define CONST_5 (5u)
#define CONST_6 (6u)
#define CONST_7 (7u)
#define CONST_8 (8u)
#define CONST_9 (9u)
#define CONST_10 (10u)
#define CONST_11 (11u)
#define CONST_12 (12u)
#define CONST_13 (13u)
#define CONST_14 (14u)
#define CONST_15 (15u)
#define CONST_16 (16u)
#define CONST_18 (18u)
#define CONST_19 (19u)
#define CONST_20 (20u)
#define CONST_21 (21u)
#define CONST_22 (22u)

#define VALUE_10 (10)
#define VALUE_11 (11)
#define VALUE_12 (12)
#define VALUE_13 (13)
#define VALUE_14 (14)
#define VALUE_15 (15)
#define VALUE_15U (15U)
#define VALUE_16 (16)
#define VALUE_16U (16U)
#define VALUE_17 (17)
#define VALUE_18 (18)

#define VALUE_31 (31)
#define VALUE_31U (31U)
#define VALUE_0X76 (0x76)
#define VALUE_1024 (1024)
#define VALUE_3FFU (0x3FFU)
#define VALUE_7FFU (0x7FFU)
#define VALUE_7FFFU (0x7FFFU)
#define VALUE_FU (0xFU)
#define VALUE_FFU (0xFFU)
#define VALUE_FFFFU (0xFFFFU)
#define VALUE_FFFF (0xFFFF)
#define VALUE_FFFFFFFFU (0xFFFFFFFFU)

#define CONST_1000000000 (1000000000U)
#define CONST_1000000 (1000000U)
#define CONST_1000 (1000U)

#define LOGLEVEL_ADDR (0x2001bf50)

#define IPI_BOOT_TYPE			(0)
#define IPI_LOG_TYPE			(1)
#define IPI_RPMSG_TYPE			(2)

/*
* Interpretation of QACwarning:
*This is a classic register read and write implementation
*/

static inline void __raw_writel(uint32_t value, uint32_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*(volatile uint32_t *)(addr) = (value);
}

static inline uint32_t __raw_readl(const uint32_t addr)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return (*(volatile uint32_t *)(addr));
}

static inline void hobot_memcpy(uint8_t *dst, const uint8_t *src,uint32_t len)
{
	volatile uint8_t *p_d;
	const uint8_t *p_s;
	uint32_t tmp = len;

	p_d = dst;
	p_s = src;
	while(tmp != 0U) {
		tmp = tmp-1U;
		*p_d = *p_s;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p_d = p_d+1;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p_s = p_s+1;
	}
}

static inline void hobot_memset(uint8_t *dst, uint8_t val,uint32_t len)
{
	volatile uint8_t *p_d;
	uint32_t tmp = 0;

	p_d = dst;
	while(tmp != len) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*(p_d + tmp) = val;
		tmp = tmp + 1U;
	}
}


// Uart related
/**
 * @NO{S05E02C05I}
 * @ASIL{B}
 * @brief Initialize the UART.
 *
 * @data_read uart_init_flag: uart init flag
 * @data_updated uart_init_flag: uart init flag
 *
 * @callgraph
 * @callergraph
 * @design
 */
void uart_init(void);

/**
 * @NO{S05E02C05U}
 * @ASIL{B}
 * @brief get byte from UART
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t inbyte(void);

/**
 * @NO{S05E02C05U}
 * @ASIL{B}
 * @brief put byte to UART
 *
 * @param[in] c: byte data
 *
 * @callgraph
 * @callergraph
 * @design
 */
void outbyte(int32_t c);

int32_t hb_is_thread_stop(void);

#endif /* HB_VDSP_PLATFORM_H */
