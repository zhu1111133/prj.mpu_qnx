/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_IOMMU_H
#define HOBOT_IOMMU_H

#ifndef __QNX__
#include "hobot_iovmm.h"
#endif
#include "iommu.h"
#include "osal.h"
#include "hb_powman.h"

#define HOBOT_MAX_CFG_REG_NUM  (16U)
#define HOBOT_CFG_REG_SIZE     (4U)

#define HOBOT_LITEMMU_RPM_ON (1U)
#define HOBOT_LITEMMU_RPM_OFF (0U)

#define LITEMMU_MAX_HW_ID				(0x3U)

/**
 * @struct vio_stl_ops
 * @brief Define the descriptor of vio stl ops.
 * @NO{S09E05C01}
 */
struct hobot_iommu_stl_ops {
	void (*stl_enable)(void *dev);
	void (*stl_disable)(void *dev);
	void (*stl_enable_with_index)(void *dev, u32 index);
	void (*stl_disable_with_index)(void *dev, u32 index);
};

/**
 * @struct vio_stl_ops
 * @brief Define the descriptor of vio stl.
 * @NO{S09E05C01}
 */
struct hobot_iommu_stl {
	osal_atomic_t stl_enable;
	u32 polling_value;
	u16 self_err_code;
	struct hobot_iommu_stl_ops stl_ops;
	osal_complete_t selfcheck_comp;
};

struct hobot_iommu {
	struct device *dev;
	struct device *master;	/* master device (owner) */
	void __iomem *reg;
	struct regmap *map;
	resource_size_t reg_size;
	void __iomem *reg_cfg[HOBOT_MAX_CFG_REG_NUM];
	void __iomem *reg_en;
	uint32_t reg_num;
	struct iommu_device iommu;
	struct list_head node; /* entry in hobot_iommu_domain.iommus */
	struct iommu_domain *domain; /* domain to which iommu is attached */
	osal_spinlock_t lock;
	int32_t dataline_prop;
	uint32_t default_dataline;
	uint32_t rpm_on;
	int64_t ref_cnt[HOBOT_MAX_CFG_REG_NUM];
	uint32_t reg_val[HOBOT_MAX_CFG_REG_NUM];

	struct dentry *mmu_dbg_fs;
	uint32_t module_id;

	struct hobot_iommu_stl *hb_iommu_stl;
	uint32_t hw_id;
	struct hb_powman *powman;
};

struct hobot_iommu_domain {
	struct list_head iommus;
	osal_spinlock_t iommus_lock; /* lock for iommus list */
	osal_spinlock_t page_lock; /* lock for modifying page directory table */
	struct hobot_iommu *hobot_iommu;
	struct iommu_domain domain;
};

void hobot_iommu_dump_reg(struct seq_file *s, struct hobot_iommu *iommu);
struct hobot_iommu_domain *hobot_iommu_to_hobot_domain(const struct iommu_domain *dom);
int32_t hobot_iommu_reset_mapping(const struct iommu_domain *domain);
int32_t hobot_iommu_save_mapping(const struct iommu_domain *domain);
int32_t hobot_iommu_restore_mapping(const struct iommu_domain *domain);

struct hobot_iommu *hobot_iommu_get_drvdata(uint32_t hw_id);
uint32_t hobot_iommu_stl_get_module_id(uint32_t hw_id);
void hobot_iommu_set_clk_enable(struct hobot_iommu *iommu, uint32_t enable);

#ifdef __QNX__
static inline bool of_property_read_bool(const struct device_node *np,
					 const char *propname)
{
	struct property *prop = of_find_property(np, propname, NULL);

	return (prop != NULL) ? true : false;
}
#endif

#endif /* HOBOT_IOMMU_H */
