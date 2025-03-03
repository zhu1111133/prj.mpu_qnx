/**
 * @file: hobot_dev_idu.h
 * @
 * @NO{}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef HOBOT_IDU_VNODE_DEV_OS_H
#define HOBOT_IDU_VNODE_DEV_OS_H

#include <osal.h>
struct hobot_idu_dev_os {
	   /**< Linux platform device data structure pointer
		* range:[0, ); default: 0
	   */
	struct platform_device *pdev;
	struct dentry   *debugfs;
};

struct hobot_idu_dev;
struct vpf_device;
struct device;

uint32_t idu_get_rst_en_os(void);
void idu_init_vps_osdev_os(struct vpf_device *vpf, struct hobot_idu_dev *idu);
int32_t idu_irq_init_os(struct hobot_idu_dev *idu, void *pdata);
void idu_dev_init_os(struct hobot_idu_dev* idu, void *pdata);
int32_t idu_debug_init_os(struct hobot_idu_dev *idu, void *pdata);
struct device *idu_get_dev_os(struct hobot_idu_dev *idu);
int32_t dump_file_func_os(struct frame_info *cap_frame, uint32_t index, uint32_t frame_cnt, 
			  uint32_t port, uint32_t width, uint32_t height);
int32_t hobot_idu_probe(struct platform_device *pdev);
int32_t hobot_idu_remove(struct platform_device *pdev);
#endif
