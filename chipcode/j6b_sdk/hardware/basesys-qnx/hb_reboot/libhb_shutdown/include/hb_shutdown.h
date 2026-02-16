/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb_shutdown.h
 * @
 * @NO{S15E07C01}
 * @ASIL{B}
 */
#ifndef _LIBHB_SHUTDOWN_HB_SHUTDOWN_H
#define _LIBHB_SHUTDOWN_HB_SHUTDOWN_H

#include <stddef.h>

/**
 * @enum shutdown_reason
 * Reboot reason type
 * @NO{S15E07C01}
 */
enum shutdown_reason {
	SHUTDOWN_REASON_REBOOT = 1,
	SHUTDOWN_REASON_PANIC,
};

/**
 * @enum shutdown_mode
 * Reboot mode type
 * @NO{S15E07C01}
 */
enum shutdown_mode {
	SHUTDOWN_MODE_OS_REBOOT = 1,
	SHUTDOWN_MODE_OS_OFF,
	SHUTDOWN_MODE_SYS_REBOOT,
	SHUTDOWN_MODE_SYS_OFF,
	SHUTDOWN_MODE_NORMAL,
	SHUTDOWN_MODE_RECOVERY,
	SHUTDOWN_MODE_BOOTLOADER,
	SHUTDOWN_MODE_USB_DOWNLOAD,
	SHUTDOWN_MODE_UART_DOWNLOAD,
	SHUTDOWN_MODE_FLASH,
	SHUTDOWN_MODE_USB_DOWNLOAD_SEC,
	SHUTDOWN_MODE_UART_DOWNLOAD_SEC,
	SHUTDOWN_MODE_FLASH_SEC,
};

/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t shutdown_reason_set(uint32_t reason);
//int32_t shutdown_reason_get(uint32_t *reason, uint64_t *timestamp);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t shutdown_mode_set(uint32_t mode);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t shutdown_mode_get(uint32_t *mode);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t syscon_reboot_reason_debugfs_init(void);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t shutdown_mode_get_byname(char *name, uint32_t *mode);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t hb_shutdown_init(void);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
void psci_sys_poweroff(void);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
int32_t psci_sys_reset(uint32_t rebootmode);
void hb_shutdown_system(int32_t type, uint32_t shut_mode);
/* coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01 */
void psci_system_suspend(void);

#endif /* _LIBHB_SHUTDOWN_HB_SHUTDOWN_H */
