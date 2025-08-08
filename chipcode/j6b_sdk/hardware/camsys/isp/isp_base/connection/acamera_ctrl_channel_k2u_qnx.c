#include "osal.h"
#include "system_stdlib.h"
#include "acamera_command_api.h"
#include "acamera_ctrl_channel.h"
#include "acamera_logger.h"
#include "system_types.h"

#include "acamera_ctrl_channel_k2u.h"

static struct class *g_ctrl_channel_class;
static int g_ctrl_channel_major = 0;
extern uint32_t g_ctrl_channel_num;

static int ctrl_channel_fops_open(struct inode *inode, struct file *f)
{
	int minor = iminor(inode);
	return ctrl_channel_fops_open_inter(g_ctrl_channel_major, minor, &f->private_data);
}

static int ctrl_channel_fops_release(struct inode *inode, struct file *f)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)f->private_data;
	return ctrl_channel_fops_release_inter(p_ctx, &f->private_data);
}

static ssize_t ctrl_channel_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;
	return ctrl_channel_fops_write_inter(p_ctx, buf, count, ppos);
}

static ssize_t ctrl_channel_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct ctrl_channel_dev_context *p_ctx = (struct ctrl_channel_dev_context *)file->private_data;
	return ctrl_channel_fops_read_inter(p_ctx, buf, count, ppos);
}

static struct file_operations isp_ctrl_fops = {
	.owner = THIS_MODULE,
	.open = ctrl_channel_fops_open,
	.release = ctrl_channel_fops_release,
	.read = ctrl_channel_fops_read,
	.write = ctrl_channel_fops_write,
	.llseek = noop_llseek,
};


int32_t isp_register_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id)
{
	dev_t devno;
	int32_t rc = 0;

	devno = MKDEV(g_ctrl_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));
	ctx->devno = devno;
	ctx->ctrl_dev.pool_attr.hi_water = 2U;
	rc = qnx_drv_register_ops_unlocked(&ctx->ctrl_dev, ctx->dev_name, devno, &isp_ctrl_fops);
	if (rc) {
		LOG(LOG_ERR, "Error: [hw%d][slot%d] register ISP ctrl channel device failed, ret: %d.", hw_id, slot_id, rc);
	}
	return rc;
}


void isp_unregister_contrl_channel_device_os(struct ctrl_channel_dev_context *ctx, uint32_t hw_id, uint32_t slot_id)
{
	g_ctrl_channel_num--;
	ctx->dev_inited = 0;
	qnx_drv_unregister(&ctx->ctrl_dev);
	LOG(LOG_INFO, "[hw%d][slot%d] misc_deregister dev: %s.", hw_id, slot_id,
		    ctx->dev_name);
}
