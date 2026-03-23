/**
 * @file: hobot_dev_gdc.h
 * @
 * @NO{S09E03C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef HOBOT_GDC_DEV_H
#define HOBOT_GDC_DEV_H

#include "hb_gdc_cfg.h"
#include "vio_node_api.h"
#include "hobot_dev_gdc_os.h"

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "GDC"
#endif

#define GDC_MAX_DEVICE  1

#define GDC0_HW_ID  0u
#define GDC1_HW_ID  1u
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define GDC_MAX_HW_ID  1u
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define GDC_MAX_HW_ID  2u
#else
#error "Unknown board type!"
#endif

#define GDC_CTX_MAXIMUM 24u
/**
 * @enum gdc_dev_status
 * Describe gdc working mode
 * @NO{S09E03C01}
 */
enum gdc_dev_state {
	GDC_DEV_NONE, /**< NONE status */
	GDC_DEV_PROCESS, /**< PROCESS status */
	GDC_DEV_FREE, /**< FREE status */
};

/**
 * @struct gdc_iommu_addr
 * @brief gdc iommu virsual address.
 * @NO{S09E03C01}
 */
struct gdc_iommu_addr {
	/**
	 * @var gdc_iommu_addr::bin_iommu_addr
	 * Vio sub-device abstraction.
	 * range:N/A; default: N/A
	 */
     u32 bin_iommu_addr;
	/**
	 * @var gdc_iommu_addr::in_iommu_addr
	 * input iommu virsual address array
	 * range:N/A; default: N/A
	 */
     u32 in_iommu_addr[VIO_BUFFER_MAX_PLANES];
	/**
	 * @var gdc_subdev::vdev
	 * output iommu virsual address array
	 * range:N/A; default: N/A
	 */
     u32 out_iommu_addr[VIO_BUFFER_MAX_PLANES];
};
/**
 * @struct gdc_subdev
 * @brief gdc sub-device definition.
 * @NO{S09E03C01}
 */
struct gdc_subdev {
	/**
	 * @var gdc_subdev::vdev
	 * Vio sub-device abstraction.
	 * range:N/A; default: N/A
	 */
	struct vio_subdev vdev;
	/**
	 * @var gdc_subdev::*gdc
	 * gdc device pointer.
	 * range:N/A; default: N/A
	 */
	struct hobot_gdc_dev *gdc;
	/**
	 * @var gdc_subdev::gdc_cfg
	 * gdc cfg parameters.
	 * range:N/A; default: N/A
	 */
	gdc_settings_t gdc_setting;
	/**
	 * @var gdc_subdev::bin_frame
	 * binary address stored.
	 * range:N/A; default: N/A
	 */
	struct vio_frame bin_frame;
	/**
	 * @var gdc_subdev::map_addr
	 * iommu virsual address.
	 * range:N/A; default: N/A
	 */
	struct gdc_iommu_addr map_addr;
};

/**
 * @struct hobot_gdc_dev
 * @brief gdc device definition.
 * @NO{S09E03C01}
 */
struct hobot_gdc_dev {
	/**
	 * @var hobot_gdc_dev::*vstl
	 * struct vio_stl pointer.
	 * range:N/A; default: N/A
	 */
	struct vio_stl *vstl; //STL use, don't change offset

	/**
	 * @var hobot_gdc_dev::*base_reg
	 * gdc register base address.
	 * range:N/A; default: N/A
	 */
	void __iomem *base_reg; //STL use, don't change offset

	/**
	 * @var hobot_gdc_dev::hw_id
	 * hardware id.
	 * range:N/A; default: N/A
	 */
	u32 hw_id; //STL use, don't change offset
	/**
	 * @var hobot_gdc_dev::mlock
	 * mutex lock.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock; //STL use, don't change offset
	/**
	 * @var hobot_gdc_dev::open_cnt
	 * The number of times gdc was opened.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t open_cnt;//STL use, don't change offset
	u32 stl_drop_flag;

	/**
	 * @var hobot_gdc_dev::osdev
	 * os device abstraction.
	 * range:N/A; default: N/A
	 */
	struct hobot_gdc_dev_os osdev;
	/**
	 * @var hobot_gdc_dev::irq
	 * The interrupt number of the gdc.
	 * range:N/A; default: N/A
	 */
	s32 irq;
	/**
	 * @var hobot_gdc_dev::ctx_id
	 * current working context id.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t ctx_id;
	/**
	 * @var hobot_gdc_dev::state
	 * gdc working status.
	 * range:N/A; default: N/A
	 */
	u32 state;
	/**
	 * @var hobot_gdc_dev::gtask
	 * gdc work schedule.
	 * range:N/A; default: N/A
	 */
	struct vio_group_task gtask;
	/**
	 * @var hobot_gdc_dev::vps_device
	 * VPF device node.
	 * range:N/A; default: N/A
	 */
	struct vpf_device vps_device[2];
	/**
	 * @var hobot_gdc_dev::subdev
	 * gdc sub-device.
	 * range:N/A; default: N/A
	 */
	struct gdc_subdev subdev[GDC_CTX_MAXIMUM][2];
	/**
	 * @var hobot_gdc_dev::vnode
	 * gdc abstract virtual node.
	 * range:N/A; default: N/A
	 */
	struct vio_node vnode[GDC_CTX_MAXIMUM];
	/**
	 * @var hobot_gdc_dev::vnode
	 * gdc hardware loading description.
	 * range:N/A; default: N/A
	 */
	struct vio_hw_loading loading;
};

struct hobot_gdc_dev *gdc_get_drvdata(u32 hw_id);
void gdc_set_drvdata(struct hobot_gdc_dev *gdc);
void gdc_set_clk_enable(struct hobot_gdc_dev *gdc, u32 enable);
s32 hobot_gdc_device_node_init(struct hobot_gdc_dev *gdc);

#endif
