/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_dw_wdt_hw.h
 *
 * @NO{S17E05C01}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E05C02-00009}
 * @brief hobot watchdog hardware header
 */

#ifndef _DRIVERS_HB_DW_WDT_HW_H
#define _DRIVERS_HB_DW_WDT_HW_H

#ifdef __linux__
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#else
#include <hobot_diag_id.h>
#include <hobot_diag.h>
#include "osal.h"
#endif

#ifdef __QNX__

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "WATCHDOG"
#endif

#ifndef pr_err
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_warn
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_dbg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...)	(void)osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#ifndef pr_info
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif

#endif


/**
 * @def WDOG_CONTROL_REG_OFFSET
 * DW watchdog control register offset
 */
#define WDOG_CONTROL_REG_OFFSET			(0x00U)
/**
 * @def WDOG_CONTROL_REG_WDT_EN_MASK
 * DW watchdog enable bit mask
 */
#define WDOG_CONTROL_REG_WDT_EN_MASK		(0x01U)
/**
 * @def WDOG_CONTROL_REG_RESP_MODE_MASK
 * DW watchdog response mode bit mask
 */
#define WDOG_CONTROL_REG_RESP_MODE_MASK		(0x02U)
/**
 * @def WDOG_CONTROL_REG_INT_MODE_MASK
 * DW watchdog interrupt mode bit mask
 */
#define WDOG_CONTROL_REG_INT_MODE_MASK		(0x20U)
/**
 * @def WDOG_TIMEOUT_RANGE_REG_OFFSET
 * DW watchdog timeout range rigister offset
 */
#define WDOG_TIMEOUT_RANGE_REG_OFFSET		(0x04U)
/**
 * @def WDOG_TIMEOUT_RANGE_TOP_MASK
 * DW watchdog top value mask
 */
#define WDOG_TIMEOUT_RANGE_TOP_MASK		(0x0FU)
/**
 * @def WDOG_CURRENT_COUNT_REG_OFFSET
 * DW watchdog current count register offset
 */
#define WDOG_CURRENT_COUNT_REG_OFFSET		(0x08U)
/**
 * @def WDOG_COUNTER_RESTART_REG_OFFSET
 * DW watchdog counter restart register offset
 */
#define WDOG_COUNTER_RESTART_REG_OFFSET		(0x0CU)
/**
 * @def  WDOG_COUNTER_RESTART_KICK_VALUE
 * DW watchdog kick value to restart counter
 */
#define WDOG_COUNTER_RESTART_KICK_VALUE		(0x76U)
/**
 * @def  WDOG_INTERRUPT_STATUS_REG_OFFSET
 * DW watchdog interrupt status register offset
 */
#define WDOG_INTERRUPT_STATUS_REG_OFFSET	(0x10U)
/**
 * @def  WDOG_INTERRUPT_STATUS_REG_MASK
 * DW watchdog interrupt status register mask
 */
#define WDOG_INTERRUPT_STATUS_REG_MASK		(0x01U)
/**
 * @def  WDOG_INTERRUPT_CLEAR_REG_OFFSET
 *  DW watchdog interrupt clear register offset
 */
#define WDOG_INTERRUPT_CLEAR_REG_OFFSET		(0x14U)
/**
 * @def  WDT_MAX_NUM
 *  The max wdt ip number of J6X
 */
#define WDT_MAX_NUM					(18)
/**
 * @def  HB_WDT_MIN_TOP
 *  The minimum TOP (timeout period) value that can be set in the watchdog
 */
#define HB_WDT_MIN_TOP				(1U)
/**
 * @def  HB_WDT_MAX_TOP
 *  The maximum TOP (timeout period) value that can be set in the watchdog
 */
#define HB_WDT_MAX_TOP				(16U)
/**
 * @def  HW_RESET
 *  Watchdog mode: when first timeout comes, hardware reset
 */
#define HW_RESET				(0U)
/**
 * @def  SW_RESET_NINT
 *  Watchdog mode: when first timeout happens,
 *  no irq will be triggered; when second timeout happens, software reset
 */
#define SW_RESET_NINT				(0x2U)
/**
 * @def  SW_RESET_INT
 *  Watchdog mode: when first timeout happens,
 *  an irq will be triggered; when second timeout happens, software reset
 */
#define SW_RESET_INT				(0x22U)
/**
 * @def  SEC_TO_MSEC
 *  Convert seconds to milliseconds
 */
#define SEC_TO_MSEC				(1000U)

/**
 * @struct hb_wdt_hw
 * @brief Structure to descripe hobot watchdog hardware.
 * @NO{S17E05C01}
 */
struct hb_wdt_hw {
	uint32_t	timeout;
	/**< Timeout of hobot watchdog hardware. */
	uint32_t	mode;
	/**< Mode of hobot watchdog hardware. */
	ulong		rate;
	/**< Clock rate of hobot watchdog hardware. */
	void __iomem	*regs;
	/**< Registers of hobot watchdog hardware. */
#ifdef CONFIG_HOBOT_STL_WATCHDOG
	uint16_t moduleid;
	/**< Module Id of wathchdog hardware, used for stl. */
#endif
	/**< The flag describing if watchdog is kept alive. */
	bool		is_alive;
	/**< Time describing keepalive function calling. */
	uint64_t	alive_timeMs;
	/**< Counts describing keepalive function calling. */
	uint64_t	alive_count;
};

static inline uint64_t TIME_GET(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)(ts.tv_sec * 1000 + (ts.tv_nsec + 999999) / 1000000);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Safety write regs with readback check.
 *
 * @param[in] val: Value to write
 * @param[in] addr: Address to write value
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval Time value in milliseconds
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_safety_writel(uint32_t val, void __iomem *addr, const struct hb_wdt_hw *hw)
{
#ifdef CONFIG_HOBOT_STL_WATCHDOG
	uint32_t i = 0U;
	uint32_t times = 3U;
	uint32_t readback_check_ok = 0U;
	int32_t ret = 0;
	for (i = 0; i < times; i++)
	{
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		writel(val, addr);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		if (readl(addr) == val) {
			readback_check_ok = 1U;
			break;
		}
	}
	if (readback_check_ok == 0U)
	{
		pr_err("Watchdog readback check failed\n");
		ret = diag_send_event_software(hw->moduleid, (uint16_t)EventId_RBackErr, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
		if (ret < 0)
		{
			pr_err("%s diagnose_send_event failed\n", __func__);
		}
	}
#else
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(val, addr);
#endif
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Convert top value to time value in milliseconds.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 * @param[in] top: timeout period value
              range: [0, 15]
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_top_in_ms(const struct hb_wdt_hw *hw, uint32_t top)
{
	/*
	 * There are 16 possible timeout values in 0..15 where the number of
	 * cycles is 2 ^ (16 + i) and the watchdog counts down.
	 * counter/rate *1000 = mseconds
	 */
	if (top == 0U) {
		top = HB_WDT_MAX_TOP;
	}
	return (uint32_t)((1UL << (HB_WDT_MAX_TOP + top)) /
	       (hw->rate / SEC_TO_MSEC));
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Get the watchdog timeout value in milliseconds from top value stored in register.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval timeout value in milliseconds
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_get_top_ms(const struct hb_wdt_hw *hw)
{
	uint32_t top =
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		readl(hw->regs + WDOG_TIMEOUT_RANGE_REG_OFFSET) &
		WDOG_TIMEOUT_RANGE_TOP_MASK;
	return hb_wdt_hw_top_in_ms(hw, top);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Set the timeout (milliseconds) according to the value passed by the user
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 * @param[in] top_ms: Timeout value passed by the user
               range: [0, 4294967295]
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_hw_set_timeout_ms(struct hb_wdt_hw *hw, uint32_t top_ms)
{
	uint32_t i, top_val = 0;
	/*
	 * Iterate over the timeout values until we find the closest match.
	 * We always look for >=.
	 */
	for (i = HB_WDT_MIN_TOP; i <= HB_WDT_MAX_TOP; ++i) {
		if ((uint32_t)hb_wdt_hw_top_in_ms(hw, i) >= top_ms) {
			top_val = i;
			break;
		}
	}
	/* top_val == 0, means max timeout */
	if (top_val == HB_WDT_MAX_TOP) {
		top_val = 0;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	hb_wdt_safety_writel(top_val, hw->regs + WDOG_TIMEOUT_RANGE_REG_OFFSET, hw);
	hw->timeout = hb_wdt_hw_top_in_ms(hw, top_val);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Set the watchdog mode
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 * @param[in] mode:  0x0U - HW_RESET MODE; 0x2U - SW_RESET_INT MODE; 0x22U - SW_RESET-NINT MODE
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_hw_set_mode(struct hb_wdt_hw *hw, uint32_t mode)
{
	uint32_t val;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	val = readl(hw->regs + WDOG_CONTROL_REG_OFFSET);
	if ((mode & WDOG_CONTROL_REG_RESP_MODE_MASK) !=
	    (val & WDOG_CONTROL_REG_RESP_MODE_MASK)) {
		if ((mode & WDOG_CONTROL_REG_RESP_MODE_MASK) == 0U) {
			/* WDT_CR.RMOD==0, WDT_CR.INT_EN is ignored */
			/* Disable window mode; always perform system reset. */
			val &= ~(uint32_t)WDOG_CONTROL_REG_RESP_MODE_MASK;
		} else {
			/* WDT_CR.RMOD==1 */
			val |= (uint32_t)WDOG_CONTROL_REG_RESP_MODE_MASK;
		}
	}

	if ((mode & WDOG_CONTROL_REG_INT_MODE_MASK) !=
	    (val & WDOG_CONTROL_REG_INT_MODE_MASK)) {
		if ((mode & WDOG_CONTROL_REG_INT_MODE_MASK) == 0U) {
			val &= ~(uint32_t)WDOG_CONTROL_REG_INT_MODE_MASK;
		} else {
			val |= (uint32_t)WDOG_CONTROL_REG_INT_MODE_MASK;
		}
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	hb_wdt_safety_writel(val, hw->regs + WDOG_CONTROL_REG_OFFSET, hw);
	hw->mode = mode;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Read dw watchdog rmod register value.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval rmod register value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_read_rmod(const struct hb_wdt_hw *hw)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return readl(hw->regs + WDOG_CONTROL_REG_OFFSET);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Check if the current state of watchdog is interrupted.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval "= 1": The current state is interrupted.
 * @retval "= 0": The current state is not interrupted.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_is_irq_stat(const struct hb_wdt_hw *hw)
{
	uint32_t local_irq_stat = 0;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	local_irq_stat =  readl(hw->regs + WDOG_INTERRUPT_STATUS_REG_OFFSET);
	return (local_irq_stat & WDOG_INTERRUPT_STATUS_REG_MASK);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Clear watchdog interrupt.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_hw_clear_irq_stat(const struct hb_wdt_hw *hw)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	readl(hw->regs + WDOG_INTERRUPT_CLEAR_REG_OFFSET);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Check if the current state of watchdog is enabled.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval "= 1": The current state is enabled.
 * @retval "= 0": The current state is enabled.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_is_enabled(const struct hb_wdt_hw *hw)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return readl(hw->regs + WDOG_CONTROL_REG_OFFSET) &
	       WDOG_CONTROL_REG_WDT_EN_MASK;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Get the watchdog minimum timeout value.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval minumum timeout value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_get_min_timeout(const struct hb_wdt_hw *hw)
{
	return hb_wdt_hw_top_in_ms(hw, HB_WDT_MIN_TOP);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Get the watchdog maximum timeout value.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval maximum timeout value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_get_max_timeout(const struct hb_wdt_hw *hw)
{
	return hb_wdt_hw_top_in_ms(hw, HB_WDT_MAX_TOP);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Enable the watchdog
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_hw_enable(struct hb_wdt_hw *hw)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	uint32_t val = readl(hw->regs + WDOG_CONTROL_REG_OFFSET);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(WDOG_COUNTER_RESTART_KICK_VALUE,
	       hw->regs + WDOG_COUNTER_RESTART_REG_OFFSET);
	/* Enable watchdog. */
	val |= WDOG_CONTROL_REG_WDT_EN_MASK;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	hb_wdt_safety_writel(val, hw->regs + WDOG_CONTROL_REG_OFFSET, hw);
}


/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Get the watchdog's remaining time (milliseconds) of the current timeout period.
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @retval The watchdog's remaining time (milliseconds) of the current timeout period.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hb_wdt_hw_get_timeleft_ms(struct hb_wdt_hw *hw)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return readl(hw->regs + WDOG_CURRENT_COUNT_REG_OFFSET) /
	       (uint32_t)(hw->rate / SEC_TO_MSEC);
}


/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Restart the watchdog
 *
 * @param[in] hw: Pointer to hobot watchdog hardware
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hb_wdt_hw_restart(struct hb_wdt_hw *hw)
{
	uint64_t last_timeMs, now_timeMs, periodMs;

	last_timeMs = hw->alive_timeMs;
	now_timeMs = TIME_GET();
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(WDOG_COUNTER_RESTART_KICK_VALUE,
	       hw->regs + WDOG_COUNTER_RESTART_REG_OFFSET);

	periodMs = now_timeMs - last_timeMs;
	hw->alive_timeMs = now_timeMs;
	hw->alive_count ++;

	if (!hw->is_alive)
	{
		hw->is_alive = true;
		printf("%s: first keep alive %ld ms, count %ld\n", __func__, now_timeMs, hw->alive_count);
	}
	else
	{
		if (periodMs > hw->timeout)
		{
			printf("%s: period %ld ms over threshold, count %ld\n", __func__, periodMs, hw->alive_count);
		}
		// else
		// 	printf("%s: period %ld ms, count %ld\n", __func__, periodMs, hw->alive_count);
	}
}

#endif
