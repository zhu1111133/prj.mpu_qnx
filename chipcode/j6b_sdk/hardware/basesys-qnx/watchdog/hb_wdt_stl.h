/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_wdt_stl.h
 *
 * @NO{S17E05C02}
 * @ASIL{B}
 */
#ifndef DRIVERS_WATCHDOG_HB_WDT_STL_H_
#define DRIVERS_WATCHDOG_HB_WDT_STL_H_

#ifdef __QNX__
#include <hobot_diag_id.h>
#else
#include <linux/hobot_diag.h>
#endif
#include "hb_wdt.h"

enum sysrst_interupt_mask_switch {
	SYSRST_INT_ON = 1,
	/**< Open interrupt mask. */
	SYSRST_INT_OFF,
	/**< Close interrupt mask. */
};

/**
 * @def  WDT_BIST_TEST_TIMEOUT
 *  The watchdog timeout for bist
 */
#define WDT_BIST_TEST_TIMEOUT (50U)

/**
 * @def  WDT_BIST_WAIT_TIME
 *  The wait time for bist
 */
#define WDT_BIST_WAIT_TIME (500U)

/**
 * @def  WDT_CPUSYS_SW_INT_WINDOW_ERR
 *  The error of dog feeding during non-window period SW RESET INT mode
 */
#define WDT_CPUSYS_SW_INT_WINDOW_ERR (1U)
/**
 * @def  WDT_CPUSYS_SW_NINT_WINDOW_ERR
 *  The error of dog feeding during non-window period SW RESET NINT mode
 */
#define WDT_CPUSYS_SW_NINT_WINDOW_ERR (2U)
/**
 * @def  WDT_INT_ERR
 *  Watchdog window mode interrupt error type
 */
#define WDT_INT_ERR (1U)
/**
 * @def  WDT_TIMEOUT_ERR
 *  Watchdog timeout error type
 */
#define WDT_TIMEOUT_ERR (2U)
/**
 * @def  TIMEOUT_RATE
 *  Watchdog bist timeout rate
 */
#define TIMEOUT_RATE (2U)
/**
 * @def  FUSA_PASSWD
 *  Fusa password
 */
#define FUSA_PASSWD (0x95F2D303)

#ifdef CONFIG_HOBOT_STL_WATCHDOG
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Check whether the error status is right.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 *
 * @retval "true": The error status is right.
 * @retval "false": The error status is wrong.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool	hb_wdt_stl_check_err_status(struct hb_wdt *hb_wdt_ptr);
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Check whether the error code belongs to watchdog timeout error.

 *
 * @param[in] fchm_err_code: Fchm error code
 *
 * @retval "true": The error code belongs to watchdog timeout error.
 * @retval "false": The error code does not belong to watchdog timeout error.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool	hb_wdt_stl_check_timeout_err(uint16_t fchm_err_code);
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Clear the error status.
 *
 * @param[in] hb_wdt: Pointer to hobot watchdog device
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t	hb_wdt_stl_clear_err_status(struct hb_wdt *hb_wdt_ptr);

#endif

#ifdef CONFIG_HOBOT_FCHM_FUSA
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog timeout error mask.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 * @param[in] flag: Flag to operate the watchdog timeout error mask
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void	hb_wdt_stl_switch_timeout_fchm_err_mask(struct hb_wdt *hb_wdt_ptr,
						int8_t	       flag);

/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog interrupt error detect.
 *
 * @param[in] err_type: Watchdog fchm error type
 * @param[in] wdt_index: Watchdog index
 * @param[in] flag: Flag to operate the fchm code detect switch
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void	hb_wdt_stl_code_detect_switch(uint32_t err_type, uint16_t wdt_index,
				      int8_t flag);

/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog timeout error answer core.
 *
 * @param[in] wdt_index: Watchdog index
 * @param[in] answer core: Watchdog timeout error answer core
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void	hb_wdt_stl_set_answer_core(uint16_t wdt_index, int8_t answer_core);
#endif

#endif
