/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_CSI_TX_STL_H
#define HB_MIPI_CSI_TX_STL_H
#ifdef __linux__
#include <linux/types.h>

#include <linux/hobot_diag.h>
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#include "hardware/hb_mipi_csi_device_reg.h"
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "hardware/hb_mipi_csi_device_reg_j6p.h"
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hardware/hb_mipi_csi_device_reg_v4_j6b.h"
#endif
#include "hb_ide_wrapper_hardware.h"
#include "osal.h"

#define  UNKNOW 65535

/* FCHM Error Code Define*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MIPI_CSI_TX0_DIAG_INT_ERRCODE			(33)
#define MIPI_CSI_TX0_DIAG_FAULT0_ERRCODE		(35)
#define MIPI_CSI_TX0_DIAG_FAULT1_ERRCODE		(36)
#define MIPI_CSI_TX0_DIAG_FAULT2_ERRCODE		(37)
#define MIPI_CSI_TX0_DIAG_FAULT3_ERRCODE		(38)
#define MIPI_CSI_TX0_DIAG_FAULT4_ERRCODE		(39)
#define MIPI_CSI_TX0_DIAG_FAULT5_ERRCODE		(40)
#define MIPI_CSI_TX0_DIAG_FAULT6_ERRCODE		(41)
#define MIPI_CSI_TX0_DIAG_FAULT7_ERRCODE		(42)
#define MIPI_CSI_TX0_IDI_RMEM_PARITY_ERRCODE		(81)
#define MIPI_CSI_TX0_IPI_RMEM_PARITY_ERRCODE		(82)
#define MIPI_CSI_TX0_IDI_WMEM_PARITY_ERRCODE		(83)
#define MIPI_CSI_TX0_IPI_WMEM_PARITY_ERRCODE		(84)
#define MIPI_CSI_TX0_APB_OUT_PARITY_ERRCODE		(85)
#define MIPI_CSI_TX0_VC_REG_PARITY_ERRCODE		(109)
#define MIPI_CSI_TX0_FRMID_REG_PARITY_ERRCODE		(108)
#define MIPI_CSI_TX0_IPI_LOCKSTEP_ERR 			(55)
#define MIPI_CSI_TX0_IDI_LOCKSTEP_ERR 			(57)

#define MIPI_CSI_TX1_DIAG_INT_ERRCODE			(15)
#define MIPI_CSI_TX1_DIAG_FAULT0_ERRCODE		(17)
#define MIPI_CSI_TX1_DIAG_FAULT1_ERRCODE		(18)
#define MIPI_CSI_TX1_DIAG_FAULT2_ERRCODE		(19)
#define MIPI_CSI_TX1_DIAG_FAULT3_ERRCODE		(20)
#define MIPI_CSI_TX1_DIAG_FAULT4_ERRCODE		(21)
#define MIPI_CSI_TX1_DIAG_FAULT5_ERRCODE		(22)
#define MIPI_CSI_TX1_DIAG_FAULT6_ERRCODE		(23)
#define MIPI_CSI_TX1_DIAG_FAULT7_ERRCODE		(24)
#define MIPI_CSI_TX1_IDI_RMEM_PARITY_ERRCODE		(65)
#define MIPI_CSI_TX1_IPI_RMEM_PARITY_ERRCODE		(66)
#define MIPI_CSI_TX1_IDI_WMEM_PARITY_ERRCODE		(67)
#define MIPI_CSI_TX1_IPI_WMEM_PARITY_ERRCODE		(68)
#define MIPI_CSI_TX1_APB_OUT_PARITY_ERRCODE		(69)
#define MIPI_CSI_TX1_VC_REG_PARITY_ERRCODE		(111)
#define MIPI_CSI_TX1_FRMID_REG_PARITY_ERRCODE		(110)
#define MIPI_CSI_TX1_IPI_LOCKSTEP_ERR 			(51)
#define MIPI_CSI_TX1_IDI_LOCKSTEP_ERR 			(53)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define MIPI_CSI_TX0_DIAG_INT_ERRCODE			(17)
#define MIPI_CSI_TX0_DIAG_FAULT0_ERRCODE		(19)
#define MIPI_CSI_TX0_DIAG_FAULT1_ERRCODE		(20)
#define MIPI_CSI_TX0_DIAG_FAULT2_ERRCODE		(21)
#define MIPI_CSI_TX0_DIAG_FAULT3_ERRCODE		(22)
#define MIPI_CSI_TX0_DIAG_FAULT4_ERRCODE		(23)
#define MIPI_CSI_TX0_DIAG_FAULT5_ERRCODE		(24)
#define MIPI_CSI_TX0_DIAG_FAULT6_ERRCODE		(25)
#define MIPI_CSI_TX0_DIAG_FAULT7_ERRCODE		(26)
#define MIPI_CSI_TX0_IDI_RMEM_PARITY_ERRCODE		(54)
#define MIPI_CSI_TX0_IPI_RMEM_PARITY_ERRCODE		(55)
#define MIPI_CSI_TX0_IDI_WMEM_PARITY_ERRCODE		(56)
#define MIPI_CSI_TX0_IPI_WMEM_PARITY_ERRCODE		(57)
#define MIPI_CSI_TX0_APB_OUT_PARITY_ERRCODE		(58)
#define MIPI_CSI_TX0_VC_REG_PARITY_ERRCODE		(82)
#define MIPI_CSI_TX0_FRMID_REG_PARITY_ERRCODE		(81)
#define MIPI_CSI_TX0_IPI_LOCKSTEP_ERR 			(31)
#define MIPI_CSI_TX0_IDI_LOCKSTEP_ERR 			(33)

#define MIPI_CSI_TX1_DIAG_INT_ERRCODE			(7)
#define MIPI_CSI_TX1_DIAG_FAULT0_ERRCODE		(9)
#define MIPI_CSI_TX1_DIAG_FAULT1_ERRCODE		(10)
#define MIPI_CSI_TX1_DIAG_FAULT2_ERRCODE		(11)
#define MIPI_CSI_TX1_DIAG_FAULT3_ERRCODE		(12)
#define MIPI_CSI_TX1_DIAG_FAULT4_ERRCODE		(13)
#define MIPI_CSI_TX1_DIAG_FAULT5_ERRCODE		(14)
#define MIPI_CSI_TX1_DIAG_FAULT6_ERRCODE		(15)
#define MIPI_CSI_TX1_DIAG_FAULT7_ERRCODE		(16)
#define MIPI_CSI_TX1_IDI_RMEM_PARITY_ERRCODE		(41)
#define MIPI_CSI_TX1_IPI_RMEM_PARITY_ERRCODE		(42)
#define MIPI_CSI_TX1_IDI_WMEM_PARITY_ERRCODE		(43)
#define MIPI_CSI_TX1_IPI_WMEM_PARITY_ERRCODE		(44)
#define MIPI_CSI_TX1_APB_OUT_PARITY_ERRCODE		(45)
#define MIPI_CSI_TX1_VC_REG_PARITY_ERRCODE		(84)
#define MIPI_CSI_TX1_FRMID_REG_PARITY_ERRCODE		(83)
#define MIPI_CSI_TX1_IPI_LOCKSTEP_ERR 			(27)
#define MIPI_CSI_TX1_IDI_LOCKSTEP_ERR 			(29)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define MIPI_CSI_TX0_DIAG_INT_ERRCODE			(8)
#define MIPI_CSI_TX0_DIAG_FAULT0_ERRCODE		(9)
#define MIPI_CSI_TX0_DIAG_FAULT1_ERRCODE		(10)
#define MIPI_CSI_TX0_DIAG_FAULT2_ERRCODE		(11)
#define MIPI_CSI_TX0_DIAG_FAULT3_ERRCODE		(12)
#define MIPI_CSI_TX0_DIAG_FAULT4_ERRCODE		(13)
#define MIPI_CSI_TX0_DIAG_FAULT5_ERRCODE		(14)
#define MIPI_CSI_TX0_DIAG_FAULT6_ERRCODE		(15)
#define MIPI_CSI_TX0_DIAG_FAULT7_ERRCODE		(16)
#define MIPI_CSI_TX0_DIAG_DPI2IDI_DCLS_ERRCODE		(18)
#define MIPI_CSI_TX0_DIAG_IDIMEM_ODDPARITY_ERRCODE	(19)
#define MIPI_CSI_TX0_DIAG_IDIMEM_EVNPARITY_ERRCODE	(21)
#define MIPI_CSI_TX0_APB_OUT_PARITY_ERRCODE		(23)
#define MIPI_CSI_TX0_FRMID_REG_PARITY_ERRCODE		(28)
#define MIPI_CSI_TX0_VC_REG_PARITY_ERRCODE		(29)
#define MIPI_CSI_TX0_DIAG_DPI2IDI_PARITY_ERRCODE	(31)
#endif
typedef enum {
	NCF = 0,
	CF,
} fault_level_e;

struct mipi_csi_tx_error_desp_s;
typedef int32_t (*mipi_tx_stl_callback_t)(void *data, struct mipi_csi_tx_error_desp_s *desp, struct fchm_info *fchm_err);
typedef int32_t (*mipi_tx_stl_inject_callback_t)(void *data, struct mipi_csi_tx_error_desp_s *desp, struct diag_cb_info* info);


typedef enum {
	CSI_TX_DIAG_INT = 0,
	CSI_TX_DIAG_FAULT0,
	CSI_TX_DIAG_FAULT1,
	CSI_TX_DIAG_FAULT2,
	CSI_TX_DIAG_FAULT3,
	CSI_TX_DIAG_FAULT4,
	CSI_TX_DIAG_FAULT5,
	CSI_TX_DIAG_FAULT6,
	CSI_TX_DIAG_FAULT7,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	CSI_TX_IDI_RMEM_PARITY,
	CSI_TX_IPI_RMEM_PARITY,
	CSI_TX_IDI_WMEM_PARITY,
	CSI_TX_IPI_WMEM_PARITY,
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	CSI_TX_DPI2IDI_DCLS,
	CSI_TX_IDIMEM_ODD_PARITY,
	CSI_TX_IDIMEM_EVN_PARITY,
#endif
	CSI_TX_APB_OUT_PARITY,
	CSI_TX_VC_REG_PARITY,
	CSI_TX_FRMID_REG_PARITY,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	CSI_TX_DPI2IPI_IDI_DCLS_ERR,
	CSI_TX_DPI2IPI_IPI_DCLS_ERR,
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	CSI_TX_DPI2IDI_PARITY_ERR,
#endif
	CSI_TX_FUSA_ERR_MAX,
} csi_tx_errcode_e;

enum {
	MIPI_CSI_DEV_INJECT_FAULT,
	MIPI_CSI_DEV_SELFCHECK,
};

struct mipi_csi_tx_error_desp_s {
	uint8_t					index;
	uint8_t					inject_selfcheck;
	const char				*name;
	uint16_t				code;
	uint16_t				err_type;
	uint16_t				src_cnt;
	struct mipi_csi_tx_error_source_s	*src_ptr;
	mipi_tx_stl_callback_t			fault_parse_cb;
	mipi_tx_stl_inject_callback_t		fault_inject_cb;
	mipi_tx_stl_callback_t			fault_clear_cb;
	mipi_tx_stl_callback_t			periodic_check_cb;
};

#define	MIPI_CSI_TX_ERR_D(i, j, n, c, t, r, s, pa, in, cl, pe)	{ \
	.index = (uint8_t)(i), \
	.inject_selfcheck = (j), \
	.name = (n), \
	.code = (uint16_t)(c), \
	.err_type =  (uint16_t)(t), \
	.src_cnt = (uint16_t)(r), \
	.src_ptr = (struct mipi_csi_tx_error_source_s *)(s), \
	.fault_parse_cb = (mipi_tx_stl_callback_t)(pa), \
	.fault_inject_cb = (mipi_tx_stl_inject_callback_t)(in), \
	.fault_clear_cb = (mipi_tx_stl_callback_t)(cl), \
	.periodic_check_cb = (mipi_tx_stl_callback_t)(pe), \
}

struct mipi_csi_tx_error_source_s {
	uint8_t 	index;
	const char*	name;
	uint32_t	reg_mask;
	uint32_t	reg_set;
	uint32_t	reg_status;
	struct mipi_csi_tx_error_item_s *items;
	uint32_t	item_cnt;
};

#define MIPI_CSI_TX_ERR_SOURCE(i, n, s, m, f, b, c) { \
	.index = (i), \
	.name = (n), \
	.reg_mask = (s), \
	.reg_set = (m), \
	.reg_status = (f), \
	.items = (struct mipi_csi_tx_error_item_s *)(b), \
	.item_cnt = (c), \
}

struct mipi_csi_tx_error_item_s {
	uint32_t mask;
	Hobot_EventId event_id;
	const char* name;
};

#define MIPI_CSI_TX_ERR_I(m, e, n) { \
	.mask = (m), \
	.event_id = (e), \
	.name = (n), \
}

#define  stl_priv_to_dev(stl)	container_of(stl, dev_struct, stl)

struct mipi_csi_tx_stl_priv_s {
	uint32_t port;
	void __iomem *iomem;
	struct device *dev;
	uint16_t module_id;
	uint16_t event_cnt;
	uint16_t err_cnt;
	uint32_t csi_dev_version;
	struct completion inject_done;
	uint32_t is_selfcheck;
	struct diag_fusa_register *register_info;
	struct mipi_csi_tx_error_desp_s *err_info;
	osal_mutex_t fusa_lock;
	osal_atomic_t fusa_enable;
	osal_sem_t fusa_sem;
	uint64_t fusa_status;
};

#endif 	//HB_MIPI_CSI_TX_STL_H
