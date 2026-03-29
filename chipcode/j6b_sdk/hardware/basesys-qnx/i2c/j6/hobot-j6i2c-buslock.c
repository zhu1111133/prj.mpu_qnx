#include "hobot-j6i2c.h"
#include "hobot-j6i2c-buslock.h"

static int32_t i2clock_open(struct inode *pinode, struct file *pfile)
{

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev;
	hobot_j6i2c_t *dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	i2clock_cdev = (struct i2clock_cdev *)container_of(pinode->i_cdev, struct i2clock_cdev, lock_cdev);
	pfile->private_data = i2clock_cdev;
	dev = i2clock_cdev->dev;
	dev_dbg(dev, "open %s", i2clock_cdev->name);
	return 0;
}

static int i2clock_close(struct inode *pinode, struct file *pfile)
{

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev;
	hobot_j6i2c_t *dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	i2clock_cdev = (struct i2clock_cdev *)pfile->private_data;
	dev = i2clock_cdev->dev;
	if (pfile->peer_pid == i2clock_cdev->client_pid) {
		i2clock_cdev->client_pid = 0;
		i2clock_cdev->client_tid = 0;
	}
	dev_dbg(dev, "close %s", i2clock_cdev->name);
	return 0;
}

static long i2clock_ioctl(struct file *pfile, unsigned int cmd, unsigned long args)
{
	int ret = 0;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev;
	hobot_j6i2c_t *dev;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2c_client_info i2c_client_info = { .pid = 0, .tid = 0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	i2clock_cdev = (struct i2clock_cdev *)pfile->private_data;
	dev = i2clock_cdev->dev;
	switch (cmd) {
	case I2C_BUSLOCK_LOCK:
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
		(void)osal_copy_from_app(&i2c_client_info,(void __user *) args, sizeof(struct i2c_client_info));
		if (i2clock_cdev->client_pid == 0 && i2clock_cdev->client_tid == 0) {
			i2clock_cdev->client_pid = i2c_client_info.pid;
			i2clock_cdev->client_tid = i2c_client_info.tid;
		} else {
			dev_dbg(dev, "%s has been locked by pid %d, tid %d", __func__, i2clock_cdev->client_pid, i2clock_cdev->client_tid);
			ret = -EINVAL;
		}
		break;
	case I2C_BUSLOCK_UNLOCK:
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
		(void)osal_copy_from_app(&i2c_client_info,(void __user *) args, sizeof(struct i2c_client_info));
		if (i2clock_cdev->client_pid == i2c_client_info.pid &&
				i2clock_cdev->client_tid == i2c_client_info.tid)
		{
			i2clock_cdev->client_pid = 0;
			i2clock_cdev->client_tid = 0;
		} else if (i2clock_cdev->client_pid == 0 && i2clock_cdev->client_tid == 0) {
			ret = -EINVAL;
		} else {
			dev_warn(dev, "Can't unlock, i2clock not belong to you!");
		}
		break;
	case I2C_BUSLOCK_GET:
		i2c_client_info.pid = i2clock_cdev->client_pid;
		i2c_client_info.tid = i2clock_cdev->client_tid;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
		(void)osal_copy_to_app((void __user *) args, &i2c_client_info, sizeof(struct i2c_client_info));
		break;
	default:
		dev_warn(dev, "%s can't match cmd %x", __func__, cmd);
		break;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct file_operations i2clock_fops = {
	.open = i2clock_open,
	.release = i2clock_close,
	.unlocked_ioctl = i2clock_ioctl,
	.compat_ioctl = i2clock_ioctl,
};

int32_t hobot_j6i2c_create_buslock(hobot_j6i2c_t *dev)
{
	int ret = 0;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	i2clock_cdev = (struct i2clock_cdev *)osal_calloc(1, sizeof(struct i2clock_cdev));
	if(i2clock_cdev == NULL) {
		dev_err(dev, "%s malloc i2clock fail", __func__);
		return -ENOMEM;
	}
	memset(i2clock_cdev, 0, sizeof(struct i2clock_cdev));
	(void)snprintf(i2clock_cdev->name, sizeof(i2clock_cdev->name), BUSLOCK_NAME, dev->bus_num);
	ret = qnx_drv_register_ops_locked(&i2clock_cdev->lock_cdev, i2clock_cdev->name, 0, &i2clock_fops);
	if (ret < 0) {
		osal_free(i2clock_cdev);
		dev_err(dev, "create hobot i2c buslock fail");
		return ret;
	}
	dev->lock_cdev = i2clock_cdev;
	i2clock_cdev->dev = dev;
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_j6i2c_destory_buslock(hobot_j6i2c_t *dev)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev;
	i2clock_cdev = dev->lock_cdev;
	memset(i2clock_cdev, 0, sizeof(struct i2clock_cdev));
	if(i2clock_cdev != NULL) {
		osal_free(i2clock_cdev);
		dev->lock_cdev = NULL;
	}
}

int32_t hobot_j6i2c_check_buslock(hobot_j6i2c_t *dev, struct i2c_client_info *client_info)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_03
	struct i2clock_cdev * i2clock_cdev = dev->lock_cdev;
	if((i2clock_cdev->client_pid == client_info->pid && i2clock_cdev->client_tid == client_info->tid) ||
	  (i2clock_cdev->client_pid == 0 && i2clock_cdev->client_tid == 0)) {
		return 0;
	} else {
		dev_dbg(dev, "%s has been locked by pid %d, tid %d", __func__,
				i2clock_cdev->client_pid, i2clock_cdev->client_tid);
		return -EAGAIN;
	}
}
