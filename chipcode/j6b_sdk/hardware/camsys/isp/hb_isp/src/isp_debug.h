/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef _ISP_DEBUG_H_
#define _ISP_DEBUG_H_

#define ISP_PROC_NAME_MAX_LEN 16u

extern osal_timer_fn_ret_t timer_handler_frame_rate_stat(void *arg);

extern ssize_t isp_show_blanking(struct device *dev, struct device_attribute *attr, char *buf);
extern ssize_t isp_set_blanking(struct device *dev, struct device_attribute *attr, const char *buf, size_t size);

extern ssize_t isp_v3a_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t len);
extern ssize_t isp_v3a_show(struct device *dev, struct device_attribute *attr, char *buf);

extern ssize_t isp_set_cim_crc(struct device *dev, struct device_attribute *attr, const char *buf, size_t len);


#endif
