/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2025 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

 #ifndef __HB_TMAX96755_H__
#define __HB_TMAX96755_H__

#ifdef __cplusplus
extern "C" {
#endif

#define INVALID_DEV_ADDR	(0xFF)
#define MAX96755_DEFAULT_ADDR	(0x40)
#define MAX96752_DEFAULT_ADDR	(0x48)

enum MODE_TYPE {
	MAX96755_NOP,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

typedef struct emode_data_s {
	const char *setting_name;
	uint32_t setting_size;
	uint8_t *setting_regs;
} emode_data_t;

#define EMDATA_ADD(n, s) {n, sizeof(s), s}

uint8_t max96755_reset_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0x80,		// Link Mode: Auto.
	0x00, 0x64,
};

uint8_t max96755_NOP_init_setting[] = {
	0x00, 0x0A,
};

#ifdef __cplusplus
}
#endif
#endif