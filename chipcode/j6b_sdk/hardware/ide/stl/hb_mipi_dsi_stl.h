/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_DSI_STL_H
#define HB_MIPI_DSI_STL_H
#ifdef __linux__
#include <linux/device.h>
#include <linux/types.h>

#include <linux/hobot_diag.h>
#else
#include <hobot_diag.h>
#endif
#include "osal.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MIPI_DSI_HOST0_DIAG_INTERRUPT (34)

#define FCHM_NUM_MIPI_DSI_HOST0_REG_DPIWADDRPARITY (75)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_DPIRADDRPARITY (76)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADWADDRPARITY (77)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADRADDRPARITY (78)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDWADDRPARITY (79)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDRADDRPARITY (80)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_DSI_APB_OUT_PARITY (86)

#define MIPI_DSI_HOST1_DIAG_INTERRUPT (16)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DPIWADDRPARITY (59)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DPIRADDRPARITY (60)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADWADDRPARITY (61)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADRADDRPARITY (62)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDWADDRPARITY (63)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDRADDRPARITY (64)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DSI_APB_OUT_PARITY (70)
#else
#define MIPI_DSI_HOST0_DIAG_INTERRUPT (18)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_DPIWADDRPARITY (48)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_DPIRADDRPARITY (49)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADWADDRPARITY (50)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADRADDRPARITY (51)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDWADDRPARITY (52)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDRADDRPARITY (53)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_DSI_APB_OUT_PARITY (59)
#define FCHM_NUM_MIPI_DSI_HOST0_REG_EDPI_OUT_PARITY (60)

#define MIPI_DSI_HOST1_DIAG_INTERRUPT (8)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DPIWADDRPARITY (35)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DPIRADDRPARITY (36)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADWADDRPARITY (37)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADRADDRPARITY (38)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDWADDRPARITY (39)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDRADDRPARITY (40)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_DSI_APB_OUT_PARITY (46)
#define FCHM_NUM_MIPI_DSI_HOST1_REG_EDPI_OUT_PARITY (47)
#endif

typedef enum {
	DSI_DIAG_INTERRUPT = 0,
	DSI_REG_DPIWADDRPARITY,
	DSI_REG_DPIRADDRPARITY,
	DSI_REG_GENREADWADDRPARITY,
	DSI_REG_GENREADRADDRPARITY,
	DSI_REG_GENPLDWADDRPARITY,
	DSI_REG_GENPLDRADDRPARITY,
	DSI_REG_DSI_APB_OUT_PARITY,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	DSI_REG_EDPI_OUT_PARITY,
#endif
	DSI_DIAG_NUM,
} dsi_errcode_e;

enum {
	MIPI_DSI_INJECT_FAULT,
	MIPI_DSI_SELFCHECK,
};

struct mipi_dsi_error_desp_s;
typedef int32_t (*mipi_dsi_stl_callback_t)(void *data, struct mipi_dsi_error_desp_s *desp, struct fchm_info *fchm_err);
typedef int32_t (*mipi_dsi_stl_inject_callback_t)(void *data, struct mipi_dsi_error_desp_s *desp, struct diag_cb_info* info);

struct mipi_dsi_error_desp_s {
	uint8_t			index;
	uint8_t			inject_selfcheck;
	const char		*name;
	uint16_t		code;
	uint16_t		err_type;
	uint16_t		src_cnt;
	struct mipi_dsi_error_source_s	*src_ptr;
	mipi_dsi_stl_callback_t	fault_parse_cb;
	mipi_dsi_stl_inject_callback_t	fault_inject_cb;
	mipi_dsi_stl_callback_t	selfcheck_cb;
	mipi_dsi_stl_callback_t	fault_clear_cb;
	mipi_dsi_stl_callback_t	periodic_check_cb;
};

#define	MIPI_DSI_ERR_D(i, n, c, t, r, s, pa, in, ch, cl, pe)	{ \
	.index = (uint8_t)(i), \
	.name = (n), \
	.code = (uint16_t)(c), \
	.err_type =  (uint16_t)(t), \
	.src_cnt = (uint16_t)(r), \
	.src_ptr = (struct mipi_dsi_error_source_s*)(s), \
	.fault_parse_cb = (mipi_dsi_stl_callback_t)(pa), \
	.fault_inject_cb = (mipi_dsi_stl_inject_callback_t)(in), \
	.selfcheck_cb = (mipi_dsi_stl_callback_t)(ch), \
	.fault_clear_cb = (mipi_dsi_stl_callback_t)(cl), \
	.periodic_check_cb = (mipi_dsi_stl_callback_t)(pe), \
}

struct mipi_dsi_error_item_s {
	uint32_t mask;
	Hobot_EventId event_id;
	const char* name;
};

#define MIPI_DSI_ERR_I(m, e, n) { \
	.mask = (m), \
	.event_id = (e), \
	.name = (n), \
}

struct mipi_dsi_error_source_s {
	uint8_t 	index;
	const char*	name;
	uint32_t	reg_mask;
	uint32_t	reg_set;
	uint32_t	reg_status;
	struct mipi_dsi_error_item_s *items;
	uint32_t	item_cnt;
	uint8_t		inject_support;
};

#define MIPI_DSI_ERR_SOURCE(i, n, s, m, f, b, e, j) { \
	.index = (i), \
	.name = (n), \
	.reg_mask = (s), \
	.reg_set = (m), \
	.reg_status = (f), \
	.items = (struct mipi_dsi_error_item_s *)(b), \
	.item_cnt = (e), \
	.inject_support = (j), \
}

struct mipi_dsi_stl_priv_s {
	uint32_t port;
	void __iomem *iomem;
	struct device *dev;
	uint16_t module_id;
	uint16_t event_cnt;
	uint16_t err_cnt;
	uint32_t dsi_version;
	uint32_t is_selfcheck;
	struct diag_fusa_register *register_info;
	struct mipi_dsi_error_desp_s *err_info;
	osal_mutex_t fusa_lock;
	osal_atomic_t fusa_enable;
	osal_sem_t fusa_sem;
	uint64_t fusa_status;
};

#endif