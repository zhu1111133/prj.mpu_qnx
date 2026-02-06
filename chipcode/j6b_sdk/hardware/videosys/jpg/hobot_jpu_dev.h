/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_JPU_DEV_H
#define HOBOT_JPU_DEV_H

#include "hobot_jpu_ctl.h"
#include "hobot_jpu_debug.h"
#include "hobot_jpu_pm.h"
#include "hobot_jpu_reg.h"
#include "hobot_jpu_utils.h"

#ifdef __linux__
#define osal_jpu_get_pid() (current->pid)
#define osal_jpu_get_tgid() (current->tgid)
#else
#define osal_jpu_get_pid()	pthread_self()
#define osal_jpu_get_tgid()	(filp == NULL? 0:filp->peer_pid)
#endif

#ifdef __QNX__

int32_t jpu_smmu_client_register(struct device *dev, struct ion_client *client);
void jpu_smmu_client_unregister(struct device *dev, struct ion_client *client);

int32_t jpu_instance_pool_init(hb_jpu_dev_t *dev);
void jpu_instance_pool_deinit(hb_jpu_dev_t *dev);

int32_t jpu_user_handle_test_add(hb_jpu_dev_t *dev, struct file *filp);
int32_t jpu_user_handle_test_del(hb_jpu_dev_t *dev, const struct file *filp);

void jpu_deinit_system_mem(hb_jpu_dev_t *dev);
void jpu_deinit_system_device(hb_jpu_dev_t *dev);

int jpu_unblock(struct inode *pinode, struct file *filp);
#endif

unsigned int jpu_poll(struct file *filp, struct poll_table_struct *wait);
int32_t jpu_init_system_mem(struct platform_device *pdev,
					hb_jpu_dev_t *dev);
int32_t jpu_init_system_device(const struct platform_device *pdev,
					hb_jpu_dev_t *dev, struct file_operations *fops);
void jpu_free_lock(const struct file *filp, hb_jpu_dev_t *dev,
					hb_jpu_drv_instance_pool_t *jip, uint32_t inst_idx);
#if CONFIG_PM_SLEEP
int32_t jpu_suspend(struct device *pdev);
int32_t jpu_resume(struct device *pdev);
#endif

#endif /* HOBOT_JPU_DEV_H */
