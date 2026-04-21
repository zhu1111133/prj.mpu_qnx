/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDE_WRAPPER_HARDWARE_H
#define HB_IDE_WRAPPER_HARDWARE_H

#if defined(HOBOT_MCU_CAMSYS)
#include <camsys_common.h>
#endif
#include <osal.h>

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "hb_ide_reg_j6p.h"
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#include "hb_ide_reg_j6b.h"
#else
#include "hb_ide_reg_j6e.h"
#endif

#ifndef MASK
#define MASK(o, l) ((BIT((l)) - 1U) << (o))
#endif

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(ary) (sizeof((ary))/sizeof((ary)[0]))
#endif

#define ide_field_mask(f) (MASK((uint32_t)ide_fields[(f)].offset, (uint32_t)ide_fields[(f)].length))

#define ide_set_field_val(rv, f, fv) {\
	(rv) |= ((uint32_t)((fv) << ide_fields[(f)].offset) & (uint32_t)ide_field_mask((f)));\
}

#define ide_get_field_val(v, f) (((v) & (uint32_t)ide_field_mask(f)) >> ide_fields[(f)].offset)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ide_info(format, ...) {\
	osal_pr_info("Info:  " format "\n" , ##__VA_ARGS__); \
}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ide_err(format, ...) { \
	osal_pr_err("\033[1;31mError: " format " | %s:%d\033[0m\n" , \
		##__VA_ARGS__, __FILE__, __LINE__); \
}

enum idi_vc_id_e {
	VC0 = 0U,
	VC1,
	VC2,
	VC3,
	VC_ID_MAX
};

enum tx_wrapper_id_e {
	TX_WRAP0 = 0U,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	TX_WRAP1,
#endif
	TX_WRAP_ID_MAX
};

enum ide_tx_intf_e {
	TX_DPI = 0U,
	TX_IPI,
	TX_IDI,
	TX_NONE,
};

enum rgb2yuv_output_dt_e {
	RGB2YUV_OUT_DT_RGB565_CONFIG1,
	RGB2YUV_OUT_DT_RGB565_CONFIG2,
	RGB2YUV_OUT_DT_RGB565_CONFIG3,
	RGB2YUV_OUT_DT_RGB666_CONFIG1,
	RGB2YUV_OUT_DT_RGB666_CONFIG2,
	RGB2YUV_OUT_DT_RGB888,
	RGB2YUV_OUT_DT_RGB101010,
	RGB2YUV_OUT_DT_YCC422_16BIT,
	RGB2YUV_OUT_DT_YUV422_8BIT,
	RGB2YUV_OUT_DT_MAX,
};

enum dpi2ipi_input_dt_e {
	DPI2IPI_DT_RGB888,
	DPI2IPI_DT_YUV422_8BIT = DPI2IPI_DT_RGB888,
	DPI2IPI_DT_RGB666_CONFIG1,
	DPI2IPI_DT_RGB666_CONFIG2,
	DPI2IPI_DT_RGB565_CONFIG1,
	DPI2IPI_DT_RGB565_CONFIG2,
	DPI2IPI_DT_RGB565_CONFIG3,
};

void ide_set_ioreg_addr(void *p_base);
void* ide_get_ioreg_addr(void);
osal_raw_spinlock_t* ide_get_hw_lock(void);
int32_t ide_mipi_tx_idi_frame_id_set(uint32_t id, uint32_t vc, uint32_t set);
int32_t ide_mipi_tx_idi_frame_id_en(uint32_t id, uint32_t vc, uint32_t en);
int32_t ide_mipi_tx_idi_frame_id_init(uint32_t id, uint32_t vc, uint16_t init_frame_id);
int32_t ide_mipi_tx_idi_vc_mask(uint32_t id, uint32_t vc, bool mask);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
int32_t ide_mipi_tx_dsi_dpicolorm(uint32_t id, bool reduced_colorm);
int32_t ide_mipi_tx_dsi_dpishutdn(uint32_t id, bool shutdn);
int32_t ide_mipi_tx_dsi_dpiupdatecfg(uint32_t id, bool updatecfg);
int32_t ide_mipi_tx_dsi_hw_tear_request(uint32_t id, bool activate_hw_te);
int32_t ide_mipi_tx_dsi_edpite(uint32_t id, uint32_t *te_indication);
int32_t ide_dpi2ipi_wrapper_cfg(uint32_t id, enum ide_tx_intf_e intf, int8_t rgb2yuv_dt, uint32_t src_yuv);
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
int ide_dpi2idi_cfg(uint8_t id, uint32_t width, uint32_t height, uint8_t vc_idx);
#endif
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void ide_fusa_enable(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void ide_fusa_disable(void);

#endif //HB_IDE_WRAPPER_HARDWARE_H
