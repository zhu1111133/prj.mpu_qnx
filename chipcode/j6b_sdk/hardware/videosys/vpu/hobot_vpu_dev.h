/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_VPU_DEV_H
#define HOBOT_VPU_DEV_H

#include "hobot_vpu_ctl.h"
#include "hobot_vpu_debug.h"
#include "hobot_vpu_pm.h"
#include "hobot_vpu_reg.h"
#include "hobot_vpu_utils.h"
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
#include "hobot_vpu_prio.h"
#endif

#define VPU_ION_TYPE 19U
#define VPU_ION_TYPE_BIT_OFFSET 16
#define MAX_RETRY_ALLOC  5

#ifdef __QNX__
int32_t vpu_smmu_client_register(struct device *dev, struct ion_client *client);
void vpu_smmu_client_unregister(struct device *dev, struct ion_client *client);

int32_t vpu_instance_pool_init(hb_vpu_dev_t *dev);
void vpu_instance_pool_deinit(hb_vpu_dev_t *dev);

int32_t vpu_reserved_work_buffer_init(const struct platform_device *pdev, hb_vpu_dev_t *dev);
void vpu_reserved_work_buffer_deinit(hb_vpu_dev_t *dev);

void vpu_deinit_system_mem(hb_vpu_dev_t *dev);
void vpu_deinit_system_device(hb_vpu_dev_t *dev);
#endif

int32_t vpu_check_physical_address(hb_vpu_dev_t *dev,
				phys_addr_t phys_addr, size_t size);
bool test_phys_addr_is_reserved(hb_vpu_dev_t *dev, uint64_t phys_addr);
int32_t vpu_alloc_dma_buffer(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t * vb);
int32_t vpu_free_dma_buffer(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t * vb);
int32_t vpu_alloc_physical_memory(struct file *filp,
				hb_vpu_dev_t *dev, u_long arg);
int32_t vpu_free_physical_memory(
				hb_vpu_dev_t *dev, u_long arg);

uint32_t vpu_poll(struct file *filp, struct poll_table_struct *wait);
int32_t vpu_init_system_mem(struct platform_device *pdev,
						hb_vpu_dev_t *dev);
int32_t vpu_init_system_device(const struct platform_device *pdev,
						hb_vpu_dev_t *dev, struct file_operations *fops);
#if CONFIG_PM_SLEEP
int32_t vpu_suspend(struct device *pdev);
int32_t vpu_resume(struct device *pdev);
#endif


#endif /* HOBOT_VPU_DEV_H */
