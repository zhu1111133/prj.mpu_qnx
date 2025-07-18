/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIDEOSYS_HW_COMMON_API_H
#define VIDEOSYS_HW_COMMON_API_H

#ifdef __linux__
#include <linux/types.h>
#include <linux/kernel.h>
#if defined(CONFIG_HOBOT_FUSA_DIAG)
#include <linux/hobot_diag.h>
#endif
#else
#include "linux_compat/types.h"
#endif

#define BIT_WIDTH_32 (32U)
#define STL_RET_COMP_FAIL (-1)
#define STL_RET_BASE_NULL (-2)

#define MASK_8BIT 0xffu
#define BIT_8 8u
#define FUSA_SW_ERR_CODE 0xffffu
#define FUSA_ENV_LEN 4u

enum videosys_event_id {
	EventIdSwVideosysDevAddrErr = 33,
	EventIdSwVideosysDevModRstErr,
	EventIdSwVideosysDevProbeErr,
	EventIdSwVideosysDevInitResErr,
	EventIdSwVideosysDevParamCheckErr,
};

enum videosys_err_seq {
	ERR_SEQ_0,
	ERR_SEQ_1,
	ERR_SEQ_2,
	ERR_SEQ_3,
	ERR_SEQ_4,
	ERR_SEQ_5,
};

enum videosys_regdata_type {
	/* read write */
	RW = 0,
	/* read only */
	RO = 1,
	/* write only */
	WO = 2,
	/* clear after read */
	RAC = 3,
	/* write 1 -> clear */
	W1C = 4,
	/* write 1 set */
	W1S = 5,
	/* write 1 trigger */
	W1T = 6,

	/* FUSA register*/
	FUSA_RW = 10,
	FUSA_RO = 11,
	FUSA_WO = 12,
	FUSA_W1C = 13,
};

struct videosys_reg_def {
	const char *reg_name;
	uint32_t sfr_offset;
	enum videosys_regdata_type attr;
	uint32_t module_id;
};

struct videosys_field_def {
	uint32_t reg;
	uint32_t index;
	uint8_t bit_start;
	uint8_t bit_width;
	uint32_t default_val;
};

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
int32_t videosys_stl_report_event(uint32_t module_id, uint32_t event_id,
				uint32_t event_prio, uint32_t err_code);
void videosys_fusa_rback_compare(uint32_t value, void __iomem *addr,
				enum videosys_regdata_type attr);
#endif
void videosys_hw_set_reg(void __iomem *base_addr, const struct videosys_reg_def *reg,
				uint32_t val);
uint32_t videosys_hw_get_field(const void __iomem *base_addr, const struct videosys_reg_def *reg,
				const struct videosys_field_def *field);
void videosys_hw_set_field(void __iomem *base_addr, const struct videosys_reg_def *reg,
				const struct videosys_field_def *field, uint32_t val);

uint32_t videosys_hw_reg_read(const void __iomem *addr, int32_t offset);

void videosys_hw_reg_write(void __iomem *addr, int32_t offset, uint32_t value);

void videosys_hw_dump_regs(const void __iomem *base_addr, const struct videosys_reg_def *regs,
				uint32_t total_cnt);
void videosys_send_diag_error_event(u16 id,
			u8 sub_id, u8 pri_data, u16 line_num);
#endif /* VIDEOSYS_HW_COMMON_API_H */
