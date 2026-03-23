/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VIN_COMMON_CIM_H
#define HOBOT_VIN_COMMON_CIM_H

#include "vio_framemgr.h"
#include "vio_node_api.h"
#include "vio_mem.h"
#include "osal.h"

#ifndef HOBOT_MCU_CAMSYS
typedef osal_raw_spinlock_t cim_spinlock_t;
#define cim_spin_init(lock)				osal_raw_spin_init(lock)
#define cim_spin_lock_irqsave(lock, flag)		osal_raw_spin_lock_irqsave(lock, &flag)
#define cim_spin_unlock_irqrestore(lock, flag)		osal_raw_spin_unlock_irqrestore(lock, &flag)
#else
typedef osal_spinlock_t cim_spinlock_t;
#define cim_spin_init(lock)				osal_spin_init(lock)
#define cim_spin_lock_irqsave(lock, flag)		osal_spin_lock(lock, &flag)
#define cim_spin_unlock_irqrestore(lock, flag)		osal_spin_unlock(lock, &flag)
#endif  // HOBOT_MCU_CAMSYS

/**
 * @def VIN_NODE_MAX_DEVICE
 * The maximum number of devices supported by the node driver
 * @NO{S10E01C01}
 */
#define VIN_NODE_MAX_DEVICE  6u
/**
 * @def MAX_CHN_DEVICE
 * The maximum number of channels supported by the node driver
 * @NO{S10E01C01}
 */
#define MAX_CHN_DEVICE  4u

#define MAX_VIN_HW_ID	6u

#define MAX_LPWM_CHNS	12u

/**
 * @enum vin_type_e
 * @brief Module types supported by vin
 * @NO{S10E01C01}
 */
typedef enum _vin_type_e {
	VIN_CIM,
	VIN_MIPI,
	VIN_VCON,
	VIN_LPWM,
	VIN_MAX_DEVICES,
} vin_type_e;

#if 0
static const char * const vin_type_name[VIN_MAX_DEVICES] = {
	"VIN_CIM",
	"VIN_MIPI",
	"VIN_VCON",
	"VIN_LPWM"
};
#endif

enum vin_ichn_type_e {
	VIN_DDRIN = 5,
};

enum vin_node_state_e {
	CIM_INIT,
	CIM_OPEN,
	CIM_START,
	CIM_PRE_STOP,
	CIM_PAUSE,
	CIM_DROP_BEGIN,
	CIM_DROP,
	CIM_SYNC,

	MIPI_OPEN,
	MIPI_INIT,
	MIPI_START,

	VCON_OPEN,
	VCON_INIT,
	VCON_START,

	LPWM_INIT,
	LPWM_START,

	LPWM_CHN0_OPEN,
	LPWM_CHN1_OPEN,
	LPWM_CHN2_OPEN,
	LPWM_CHN3_OPEN,
	LPWM_CHN0_INIT,
	LPWM_CHN1_INIT,
	LPWM_CHN2_INIT,
	LPWM_CHN3_INIT,
	LPWM_CHN0_START,
	LPWM_CHN1_START,
	LPWM_CHN2_START,
	LPWM_CHN3_START,
	CIM_STOP,
};

/**
 * @struct vin_common_ops
 * @brief Registration functions for other modules
 * @NO{S10E01C01}
 */
struct vin_common_ops {
	s32 (*open)(struct vio_video_ctx *vctx);
	s32 (*close)(struct vio_video_ctx *vctx);
	s32 (*video_start)(struct vio_video_ctx *vctx);
	s32 (*video_stop)(struct vio_video_ctx *vctx);
	s32 (*video_pre_stop)(struct vio_video_ctx *vctx);
	s32 (*video_set_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_get_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_set_attr_ex)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_get_attr_ex)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_set_internal_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_set_ichn_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_set_ochn_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_get_ichn_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_get_ochn_attr)(struct vio_video_ctx *vctx, void *attr);
	s32 (*video_error_callback)(struct vio_video_ctx *vctx, void *error_info);
	s32 (*video_reset)(struct vio_video_ctx *vctx);
	s32 (*video_s_ctrl)(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg);
	s32 (*video_g_ctrl)(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg);
};

#endif/*__HOBOT_VIN_COMMON_CIM_H__*/
