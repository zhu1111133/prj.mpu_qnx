// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Linaro Limited
 */

#ifndef __HOBOT_EFUSE_H__
#define __HOBOT_EFUSE_H__

/* UUID of the efuse */
#define HB_AUTOSENSE_UUID { 0x69746e1c, 0x8fe0, 0x4ab2, \
		{ 0xbe, 0xb7, 0xb5, 0x70, 0x04, 0x5f, 0x46, 0x7b} }

#define TA_AUTOSENSE_CMD_READ				0

int32_t hb_autosense_read(uint32_t bank, uint32_t *value);
#endif /* __HOBOT_EFUSE_H__ */
