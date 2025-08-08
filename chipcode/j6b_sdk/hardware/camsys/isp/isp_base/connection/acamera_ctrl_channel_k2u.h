/**
 * @file: 
 * @
 * @NO{}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef ACAMERA_CTRL_CHANNEL_K2U_H 
#define ACAMERA_CTRL_CHANNEL_K2U_H 


#define CTRL_CHANNEL_FIFO_INPUT_SIZE (4 * 1024)
#define CTRL_CHANNEL_FIFO_OUTPUT_SIZE (8 * 1024)

struct ctrl_channel_dev_context {
	uint8_t dev_inited;
	int dev_minor_id;
	char dev_name[CTRL_CHANNEL_DEV_NAME_LEN];
	int dev_opened;

#ifdef __linux__
	struct device *dev;
	struct cdev ctrl_dev;
	struct class *class;
#elif defined(__QNX__)
	struct qnx_cdev ctrl_dev;
#endif
	dev_t devno;
	osal_mutex_t fops_lock;

	osal_fifo_t ctrl_kfifo_in;
	osal_fifo_t ctrl_kfifo_out;

	struct ctrl_cmd_item cmd_item;
};

int32_t isp_register_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id);
void isp_unregister_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id);

int ctrl_channel_fops_open_inter(int major, int minor, void **pdata);
int ctrl_channel_fops_release_inter(struct ctrl_channel_dev_context *p_ctx, void **pdata);
ssize_t ctrl_channel_fops_write_inter(struct ctrl_channel_dev_context *p_ctx, const char __user *buf, size_t count, loff_t *ppos);
ssize_t ctrl_channel_fops_read_inter(struct ctrl_channel_dev_context *p_ctx, char __user *buf, size_t count, loff_t *ppos);

#endif
