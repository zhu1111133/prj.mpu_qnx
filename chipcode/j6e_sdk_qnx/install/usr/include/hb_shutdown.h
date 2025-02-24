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

#include <stddef.h>

enum shutdown_reason {
	SHUTDOWN_REASON_REBOOT = 1,
	SHUTDOWN_REASON_PANIC,
};

enum shutdown_mode {
	SHUTDOWN_MODE_OS_REBOOT = 1,
	SHUTDOWN_MODE_OS_OFF,
	SHUTDOWN_MODE_SYS_REBOOT,
	SHUTDOWN_MODE_SYS_OFF,
};

int32_t hb_shutdown_init(void);
int32_t shutdown_reason_set(uint32_t reason);
int32_t shutdown_reason_get(uint32_t *reason, uint64_t *timestamp);
int32_t shutdown_mode_set(uint32_t mode);
int32_t syscon_reboot_reason_debugfs_init(void);
