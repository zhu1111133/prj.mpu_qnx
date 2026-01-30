/**
 * @file calib_chardev.h
 *
 * @NO{S10E02C09}
 * @ASIL{B}
 */

#ifndef __CALIB_CHARDEV_H__
#define __CALIB_CHARDEV_H__ /* PRQA S 0603*/ /*macro*/
#ifdef __linux__
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#endif
#include "iq_ctrl.h"
#include "iq_ctrl_ops.h"

#define CALIB_INIT_ERR (5200) /**< init err */
#define CALIB_DESTORY_ERR (5201) /**< deinit err */
#define CALIB_PORT_ERR (5202) /**< pipeline id is err */
#define CALIB_MALLOC_ERR (5203) /**< malloc err */
#define CALIB_COPY_ERR (5204) /**< memcpy err */
#define CALIB_BUSY_ERR (5205) /**< calibration is busy */
#define CALIB_SIZE_ERR (5206) /**< calibration size is err */
#define CALIB_NULL_ERR (5207) /**< calibration data is null */
#define CALIB_EXIST_ERR (5208) /**< calibration data is exist */
#define CALIB_CMD_ERR (5209) /**< ioctl cmd is exist */

#ifdef __QNX__
struct calib_share_buf {
	int shm_fd;
	int32_t mem_size;
	uint8_t* buffer;
	shm_handle_t handle;
};
#endif

struct calib_dev_s {
	struct sensor_version_info_s ver;
	uint8_t dev_inited;
	int dev_minor_id;
	char *dev_name;
	int dev_opened;
#if defined(__linux__)
	struct class *calibclass;
	struct cdev calib_cdev;
	struct device *calib_dev;
	dev_t devno;
#endif
	osal_mutex_t fops_lock;
	int64_t port_file[SENSOR_IQ_MAX_CTX_NUM];
#ifdef __QNX__
	struct miscdevice calib_dev;
	struct calib_share_buf share_buf[SENSOR_IQ_MAX_CTX_NUM];
#endif
};

int32_t sensor_iq_calib_dev_init(void);
void sensor_iq_calib_dev_destroy(void);
#ifdef __QNX__
int sen_get_buffer_handle(calib_buf_t *share_info, int32_t pid);
int sen_put_buffer_handle(calib_buf_t *share_info);
#endif


#endif /* __CALIB_CHARDEV_H__ */
