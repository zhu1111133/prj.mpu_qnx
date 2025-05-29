// SPDX-License-Identifier: GPL-2.0+
/*
 * Support for dynamic clock devices
 *
 * Copyright (C) 2010 OMICRON electronics GmbH
 */
#include "posix-clock.h"
#include "ptp_clock.h"

#define no_llseek NULL

/*
 * Returns NULL if the posix_clock instance attached to 'fp' is old and stale.
 */
static struct posix_clock *get_posix_clock(struct file *fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct posix_clock *ptp_clk = fp->private_data;

	//osal_sema_down_interruptible(&clk->sem);

	if (!ptp_clk->zombie)
		return ptp_clk;

	//osal_sema_up(&ptp_clk->sem);

	return NULL;
}

static void put_posix_clock(struct posix_clock *ptp_clk)
{
	//osal_sema_up(&ptp_clk->sem);
}

static ssize_t posix_clock_read(struct file *fp, char __user *buf,
				size_t count, loff_t *ppos)
{
	struct posix_clock *ptp_clk = get_posix_clock(fp);
	int err = -EINVAL;

	if (NULL == ptp_clk)
		return -ENODEV;

	if (ptp_clk->ops.read != NULL)
		err = (int)ptp_clk->ops.read(ptp_clk, fp->f_flags, buf, count);

	put_posix_clock(ptp_clk);

	return (ssize_t)err;
}

static __poll_t posix_clock_poll(struct file *fp, struct poll_table_struct *wait)
{
	struct posix_clock *ptp_clk = get_posix_clock(fp);
	__poll_t result = 0;

	if (NULL == ptp_clk)
		return POLLERR;

	if (ptp_clk->ops.poll != NULL)
		result = ptp_clk->ops.poll(ptp_clk, fp, wait);

	put_posix_clock(ptp_clk);

	return result;
}

static long posix_clock_ioctl(struct file *fp,
			      unsigned int cmd, unsigned long arg)
{
	struct posix_clock *ptp_clk = get_posix_clock(fp);
	int err = -ENOTTY;
	struct timespec ts;
	struct __kernel_timex tx;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	void __user *uarg = (void __user *) arg;

	if (NULL == ptp_clk)
		return -ENODEV;

	switch (cmd) {
	case PTP_CLOCK_GETTIME:
        if (ptp_clk->ops.clock_gettime != NULL) {
            err = ptp_clk->ops.clock_gettime(ptp_clk, &ts);
            if (copy_to_user(uarg, (void *)&ts, sizeof(struct timespec)) != 0) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_SETTIME:
        if (copy_from_user((void *)&ts, uarg, sizeof(struct timespec)) != 0) {
            err = -EFAULT;
			return err;
        }
        if (ptp_clk->ops.clock_settime != NULL) {
            err = ptp_clk->ops.clock_settime(ptp_clk, &ts);
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_ADJTIME:
        if (copy_from_user((void *)&tx, uarg, sizeof(struct __kernel_timex)) != 0) {
            err = -EFAULT;
			return err;
        }
        if (ptp_clk->ops.clock_adjtime != NULL) {
            err = ptp_clk->ops.clock_adjtime(ptp_clk, &tx);
            if (copy_to_user(uarg, (void *)&tx, sizeof(struct __kernel_timex)) != 0) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	default:
		//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
        break;
	}

	if (ptp_clk->ops.ioctl != NULL)
		err = (int)ptp_clk->ops.ioctl(ptp_clk, cmd, arg);

	put_posix_clock(ptp_clk);

	return err;
}

static long posix_clock_compat_ioctl(struct file *fp,
				     unsigned int cmd, unsigned long arg)
{
	struct posix_clock *ptp_clk = get_posix_clock(fp);
	int err = -ENOTTY;
	struct timespec ts;
	struct __kernel_timex tx;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	void __user *uarg = (void __user *) arg;

	if (NULL == ptp_clk)
		return -ENODEV;

	switch (cmd) {
	case PTP_CLOCK_GETTIME:
        if (ptp_clk->ops.clock_gettime != NULL) {
            err = ptp_clk->ops.clock_gettime(ptp_clk, &ts);
            if (copy_to_user(uarg, (void *)&ts, sizeof(struct timespec)) != 0) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_SETTIME:
        if (copy_from_user((void *)&ts, uarg, sizeof(struct timespec)) != 0) {
            err = -EFAULT;
			return err;
        }
        if (ptp_clk->ops.clock_settime != NULL) {
            err = ptp_clk->ops.clock_settime(ptp_clk, &ts);
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_ADJTIME:
        if (copy_from_user((void *)&tx, uarg, sizeof(struct __kernel_timex)) != 0) {
            err = -EFAULT;
			return err;
        }
        if (ptp_clk->ops.clock_adjtime != NULL) {
            err = ptp_clk->ops.clock_adjtime(ptp_clk, &tx);
            if (copy_to_user(uarg, (void *)&tx, sizeof(struct __kernel_timex)) != 0) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	default:
		//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
        break;
	}

	if (ptp_clk->ops.ioctl != NULL)
		err = (int)ptp_clk->ops.ioctl(ptp_clk, cmd, arg);

	put_posix_clock(ptp_clk);

	return err;
}

static int posix_clock_open(struct inode *ptp_inode, struct file *fp)
{
	int err;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct posix_clock *ptp_clk = container_of(ptp_inode->i_cdev, struct posix_clock, cdev);

	//osal_sema_down_interruptible(&ptp_clk->sem);

	if (ptp_clk->zombie) {
		err = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	if (ptp_clk->ops.open != NULL)
		err = ptp_clk->ops.open(ptp_clk, fp->f_mode);
	else
		err = 0;

	if (0 == err) {
		fp->private_data = ptp_clk;
	}
out:
	//osal_sema_up(&ptp_clk->sem);
	return err;
}

static int posix_clock_release(struct inode *ptp_inode, struct file *fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct posix_clock *ptp_clk = fp->private_data;
	int err = 0;

	if (ptp_clk->ops.release != NULL)
		err = ptp_clk->ops.release(ptp_clk);

	fp->private_data = NULL;

	return err;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations posix_clock_file_operations = {
	.owner		= THIS_MODULE,
	.llseek		= no_llseek,
	.read		= posix_clock_read,
	.poll		= posix_clock_poll,
	.unlocked_ioctl	= posix_clock_ioctl,
	.open		= posix_clock_open,
	.release	= posix_clock_release,
	.compat_ioctl	= posix_clock_compat_ioctl,
};

int posix_clock_register(struct posix_clock *ptp_clk, struct device *dev)
{
	int err;

	//osal_sema_init(&ptp_clk->sem, 1);

	err = qnx_drv_register_ops(&ptp_clk->cdev, dev->name, 0, &posix_clock_file_operations);
	if (err != 0) {
		osal_pr_err("Failed register char device %s\n", dev->name);
		return err;
	}
	ptp_clk->dev = dev;

	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(posix_clock_register);
#endif

void posix_clock_unregister(struct posix_clock *ptp_clk)
{
	qnx_drv_unregister(&ptp_clk->cdev);

	//osal_sema_down_interruptible(&ptp_clk->sem);
	ptp_clk->zombie = true;
	//osal_sema_up(&ptp_clk->sem);
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(posix_clock_unregister);
#endif

