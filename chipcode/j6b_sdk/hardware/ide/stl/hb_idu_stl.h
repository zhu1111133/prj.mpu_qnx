/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_IDU_STL_H
#define HB_IDU_STL_H
#ifdef __linux__
#include <linux/types.h>
#include <linux/hobot_diag.h>
#endif
#include "osal.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define FCHM_NUM_REG_MISSIN_INT	(3)
#define FCHM_NUM_IDU0_REPEATE_FRAME_ERR (91)
#define FCHM_NUM_IDU0_MISSION_INT (92)
#define FCHM_NUM_IDU0_CONFILICT_ERR (93)
#define FCHM_NUM_IDU0_TEST_PATTERN_COMPARE_RESULT (94)
#define FCHM_NUM_IDU0_UPSCALE_MISSION_ERR (95)
#define FCHM_NUM_IDU0_UPSCALE_LATENT_ERR (96)
#define FCHM_NUM_IDU0_CLUT_MISSION_ERR (97)
#define FCHM_NUM_IDU0_CLUT_LATENT_ERR (98)
#define FCHM_NUM_IDU0_LBUF_COMPARE_RESULT (99)
#define FCHM_NUM_IDU0_FUSADCLS_FIFO_CTRL_ERR (100)
#define FCHM_NUM_IDU0_FUSADCLS_DATAPACK_ERR (101)
#define FCHM_NUM_IDU0_TIME_ERR (102)
#define FCHM_NUM_IDU0_DMA_COMPARE_RESULT (103)
#define FCHM_NUM_IDU0_DCLS_MUX_CTRL_ERR (104)
#define FCHM_NUM_MIPI_TX0_DPI_LOCKSTEP_ERR (32)
#define FCHM_NUM_MIPI_TX0_RGB2YUV_LOCKSTEP_ERR (34)
#define FCHM_NUM_MIPI_TX0_RGB2YUV_DPIPARITY_ERR                   (85)
#define FCHM_NUM_MIPI_TX0_DPI2IPI_DPIPARITY_ERR                   (86)
#define FCHM_NUM_MIPI_TX0_DPI2IPI_IPIPARITY_ERR                   (87)


#define FCHM_NUM_IDU1_REPEATE_FRAME_ERR (105)
#define FCHM_NUM_IDU1_MISSION_INT (106)
#define FCHM_NUM_IDU1_CONFILICT_ERR (107)
#define FCHM_NUM_IDU1_TEST_PATTERN_COMPARE_RESULT (108)
#define FCHM_NUM_IDU1_UPSCALE_MISSION_ERR (109)
#define FCHM_NUM_IDU1_UPSCALE_LATENT_ERR (110)
#define FCHM_NUM_IDU1_CLUT_MISSION_ERR (111)
#define FCHM_NUM_IDU1_CLUT_LATENT_ERR (112)
#define FCHM_NUM_IDU1_LBUF_COMPARE_RESULT (113)
#define FCHM_NUM_IDU1_FUSADCLS_FIFO_CTRL_ERR (114)
#define FCHM_NUM_IDU1_FUSADCLS_DATAPACK_ERR (115)
#define FCHM_NUM_IDU1_TIME_ERR (116)
#define FCHM_NUM_IDU1_DMA_COMPARE_RESULT (117)
#define FCHM_NUM_IDU1_DCLS_MUX_CTRL_ERR (118)
#define FCHM_NUM_MIPI_TX1_DPI_LOCKSTEP_ERR (28)
#define FCHM_NUM_MIPI_TX1_RGB2YUV_LOCKSTEP_ERR (30)
#define FCHM_NUM_MIPI_TX1_RGB2YUV_DPIPARITY_ERR                   (88)
#define FCHM_NUM_MIPI_TX1_DPI2IPI_DPIPARITY_ERR                   (89)
#define FCHM_NUM_MIPI_TX1_DPI2IPI_IPIPARITY_ERR                   (90)

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define FCHM_NUM_REG_MISSIN_INT	(11)
#define FCHM_NUM_IDU0_REPEATE_FRAME_ERR (118)
#define FCHM_NUM_IDU0_MISSION_INT (119)
#define FCHM_NUM_IDU0_CONFILICT_ERR (120)
#define FCHM_NUM_IDU0_TEST_PATTERN_COMPARE_RESULT (121)
#define FCHM_NUM_IDU0_UPSCALE_MISSION_ERR (122)
#define FCHM_NUM_IDU0_UPSCALE_LATENT_ERR (123)
#define FCHM_NUM_IDU0_CLUT_MISSION_ERR (124)
#define FCHM_NUM_IDU0_CLUT_LATENT_ERR (125)
#define FCHM_NUM_IDU0_LBUF_COMPARE_RESULT (126)
#define FCHM_NUM_IDU0_FUSADCLS_FIFO_CTRL_ERR (127)
#define FCHM_NUM_IDU0_FUSADCLS_DATAPACK_ERR (128)
#define FCHM_NUM_IDU0_TIME_ERR (129)
#define FCHM_NUM_IDU0_DMA_COMPARE_RESULT (130)
#define FCHM_NUM_IDU0_DCLS_MUX_CTRL_ERR (131)
#define FCHM_NUM_MIPI_TX0_DPI_LOCKSTEP_ERR (56)
#define FCHM_NUM_MIPI_TX0_RGB2YUV_LOCKSTEP_ERR (58)
#define FCHM_NUM_MIPI_TX0_RGB2YUV_DPIPARITY_ERR                   (112)
#define FCHM_NUM_MIPI_TX0_DPI2IPI_DPIPARITY_ERR                   (113)
#define FCHM_NUM_MIPI_TX0_DPI2IPI_IPIPARITY_ERR                   (114)


#define FCHM_NUM_IDU1_REPEATE_FRAME_ERR (132)
#define FCHM_NUM_IDU1_MISSION_INT (133)
#define FCHM_NUM_IDU1_CONFILICT_ERR (134)
#define FCHM_NUM_IDU1_TEST_PATTERN_COMPARE_RESULT (135)
#define FCHM_NUM_IDU1_UPSCALE_MISSION_ERR (136)
#define FCHM_NUM_IDU1_UPSCALE_LATENT_ERR (137)
#define FCHM_NUM_IDU1_CLUT_MISSION_ERR (138)
#define FCHM_NUM_IDU1_CLUT_LATENT_ERR (139)
#define FCHM_NUM_IDU1_LBUF_COMPARE_RESULT (140)
#define FCHM_NUM_IDU1_FUSADCLS_FIFO_CTRL_ERR (141)
#define FCHM_NUM_IDU1_FUSADCLS_DATAPACK_ERR (142)
#define FCHM_NUM_IDU1_TIME_ERR (143)
#define FCHM_NUM_IDU1_DMA_COMPARE_RESULT (144)
#define FCHM_NUM_IDU1_DCLS_MUX_CTRL_ERR (145)
#define FCHM_NUM_MIPI_TX1_DPI_LOCKSTEP_ERR (52)
#define FCHM_NUM_MIPI_TX1_RGB2YUV_LOCKSTEP_ERR (54)
#define FCHM_NUM_MIPI_TX1_RGB2YUV_DPIPARITY_ERR                   (115)
#define FCHM_NUM_MIPI_TX1_DPI2IPI_DPIPARITY_ERR                   (116)
#define FCHM_NUM_MIPI_TX1_DPI2IPI_IPIPARITY_ERR                   (117)

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define FCHM_NUM_REG_MISSIN_INT	(7)
#define FCHM_NUM_IDU0_REPEATE_FRAME_ERR           (32)
#define FCHM_NUM_IDU0_FUSADCLS_YUV_CONVERSION_ERR (33)
#define FCHM_NUM_IDU0_MISSION_INT                 (34)
#define FCHM_NUM_IDU0_FUSADCLS_DITHER_YUV_ERR     (35)
#define FCHM_NUM_IDU0_LBUF_COMPARE_RESULT         (36)
#define FCHM_NUM_IDU0_FUSADCLS_FIFO_CTRL_ERR      (37)
#define FCHM_NUM_IDU0_FUSADCLS_DATAPACK_ERR       (38)
#define FCHM_NUM_IDU0_TIME_ERR                    (39)
#define FCHM_NUM_IDU0_DMA_COMPARE_RESULT          (40)
#endif
typedef enum {
	REPEAT_FRAME = 0,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	YUV_CONVERSION_ERR,
#endif
	MISSION_INT,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	CONFILICT_ERR,
	TEST_PATTERN_COMPARE_RESULT,
	UPSCALE_MISSION_ERR,
	UPSCALE_LATENT_ERR,
	CLUT_MISSION_ERR,
	CLUT_LATENT_ERR,
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	YUV_DITHER_ERR,
#endif
	LBUF_COMPARE_RESULT,
	FUSADCLS_FIFO_CTRL_ERR,
	FUSADCLS_DATAPACK_ERR,
	TIME_ERR,
	DMA_COMPARE_RESULT,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	DCLS_MUX_CTRL_ERR,
	DPI2IPI_IPI_PARITY_ERR,
	DPI2IPI_DPI_PARITY_ERR,
	RGB2YUV_DPI_PARITY_ERR,
	RGB2YUV_DCLS_ERR,
	DPI2IPI_DPI_DCLS_ERR,
#endif
	IDE_REG_PARITY_ERR,
	IDU_STL_FUSA_ERR_MAX,
} idu_err_code_e;

enum {
	IDU_INJECT_FAULT,
	IDU_SELFCHECK,
};

struct idu_error_desp_s;
typedef int32_t (*idu_stl_callback_t)(void *data, struct idu_error_desp_s *desp, struct fchm_info *fchm_err);
typedef int32_t (*idu_stl_inject_callback_t)(void *data, struct idu_error_desp_s *desp, uint32_t err_source_id);

struct idu_error_desp_s {
	uint8_t index;
	const char *name;
	uint16_t code;
	uint16_t err_type;
	uint32_t src_cnt;
	uint32_t is_selfcheck;
	const struct idu_error_source_s *src_ptr;
	idu_stl_callback_t fault_parse_cb;
	idu_stl_inject_callback_t fault_inject_cb;
	idu_stl_callback_t selfcheck_cb;
	idu_stl_callback_t fault_clear_cb;
	idu_stl_callback_t periodic_check_cb;
};

#define IDU_ERR_DESP(i, n, c, l, s, p, pa, in, ch, cl, pe)                                               \
	{                                                                                                \
		.index = (i), .name = (n), .code = (c), .err_type = (l), .src_cnt = (s), .src_ptr = (p), \
		.fault_parse_cb = (idu_stl_callback_t)(pa), .fault_inject_cb = (idu_stl_inject_callback_t)(in), \
		.selfcheck_cb = (idu_stl_callback_t)(ch), .fault_clear_cb = (idu_stl_callback_t)(cl),    \
		.periodic_check_cb = (idu_stl_callback_t)(pe),                                           \
	}

struct idu_error_source_s {
	uint8_t index;
	const char *name;
	uint32_t reg_mask;
	uint32_t reg_set;
	uint32_t reg_status;
	uint32_t mask;
	uint16_t event_id;
	uint8_t enable;
};

#define IDU_ERR_SOURCE(i, n, rm, rf, rs, m, e, s)                                                              \
	{                                                                                                      \
		.index = (i), .name = (n), .reg_mask = (rm), .reg_set = (rf), .reg_status = (rs), .mask = (m), \
		.event_id = (e), .enable = (s),                                                        \
	}

struct idu_fusa_cfg {
	uint32_t pattern_frame; /* test pattern frame number, 0-7 */
	uint32_t frame_repeate_time; /* function frame repeate time */
	uint8_t tg_mnr_en; /* dpi timing check enable */
	uint32_t dpi_data_mnr_thr; /* dpi timing check threshold */
	uint8_t upscale_mnr_en; /* upscale timing check enable */
	uint32_t upscale_data_mnr_thr; /* upscale timing check threshold */
};

struct idu_stl_priv_s {
	uint32_t port;
	void __iomem *iomem;
	uint16_t module_id;
	uint16_t flow_module_id;
	uint16_t err_cnt;
	uint32_t is_selfcheck;
	uint32_t de_revision;
	struct idu_fusa_cfg fusa;
	struct diag_fusa_register *register_info;
	struct idu_error_desp_s *err_info;
	osal_atomic_t total_err_num;
	uint64_t input_state;
	uint32_t input_data_timeout;
	uint32_t idu_output_err;
	uint32_t monitor_timeout;
	uint32_t monitor_enable;
	uint32_t flow_stop;
#ifdef __linux__
	struct timer_list datamonitor;
	struct timer_list outmonitor;
#endif
#ifdef __QNX__
	osal_timer_t datamonitor;
	osal_timer_t outmonitor;
#endif
	osal_sem_t fusa_sem;
	uint64_t fusa_status;
	osal_atomic_t fusa_enable;
	osal_spinlock_t fusa_lock;
};

#endif
