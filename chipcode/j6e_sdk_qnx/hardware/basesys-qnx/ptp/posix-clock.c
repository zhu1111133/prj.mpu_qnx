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
	struct posix_clock *clk = fp->private_data;

	//osal_sema_down_interruptible(&clk->sem);

	if (!clk->zombie)
		return clk;

	//osal_sema_up(&clk->sem);

	return NULL;
}

static void put_posix_clock(struct posix_clock *clk)
{
	//osal_sema_up(&clk->sem);
}

static ssize_t posix_clock_read(struct file *fp, char __user *buf,
				size_t count, loff_t *ppos)
{
	struct posix_clock *clk = get_posix_clock(fp);
	int err = -EINVAL;

	if (!clk)
		return -ENODEV;

	if (clk->ops.read)
		err = clk->ops.read(clk, fp->f_flags, buf, count);

	put_posix_clock(clk);

	return err;
}

static __poll_t posix_clock_poll(struct file *fp, struct poll_table_struct *wait)
{
	struct posix_clock *clk = get_posix_clock(fp);
	__poll_t result = 0;

	if (!clk)
		return POLLERR;

	if (clk->ops.poll)
		result = clk->ops.poll(clk, fp, wait);

	put_posix_clock(clk);

	return result;
}

static long posix_clock_ioctl(struct file *fp,
			      unsigned int cmd, unsigned long arg)
{
	struct posix_clock *clk = get_posix_clock(fp);
	int err = -ENOTTY;
	struct timespec ts;
	struct __kernel_timex tx;
	void __user *uarg = (void __user *) arg;

	if (!clk)
		return -ENODEV;

	switch (cmd) {
	case PTP_CLOCK_GETTIME:
        if (clk->ops.clock_gettime) {
            err = clk->ops.clock_gettime(clk, &ts);
            if (copy_to_user(uarg, &ts, sizeof(struct timespec))) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_SETTIME:
        if (copy_from_user(&ts, uarg, sizeof(struct timespec))) {
            err = -EFAULT;
        }
        if (clk->ops.clock_settime) {
            err = clk->ops.clock_settime(clk, &ts);
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_ADJTIME:
        if (copy_from_user(&tx, uarg, sizeof(struct __kernel_timex))) {
            err = -EFAULT;
        }
        if (clk->ops.clock_adjtime) {
            err = clk->ops.clock_adjtime(clk, &tx);
            if (copy_to_user(uarg, &tx, sizeof(struct __kernel_timex))) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	default:
        break;
	}

	if (clk->ops.ioctl)
		err = clk->ops.ioctl(clk, cmd, arg);

	put_posix_clock(clk);

	return err;
}

static long posix_clock_compat_ioctl(struct file *fp,
				     unsigned int cmd, unsigned long arg)
{
	struct posix_clock *clk = get_posix_clock(fp);
	int err = -ENOTTY;
	struct timespec ts;
	struct __kernel_timex tx;
	void __user *uarg = (void __user *) arg;

	if (!clk)
		return -ENODEV;

	switch (cmd) {
	case PTP_CLOCK_GETTIME:
        if (clk->ops.clock_gettime) {
            err = clk->ops.clock_gettime(clk, &ts);
            if (copy_to_user(uarg, &ts, sizeof(struct timespec))) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_SETTIME:
        if (copy_from_user(&ts, uarg, sizeof(struct timespec))) {
            err = -EFAULT;
        }
        if (clk->ops.clock_settime) {
            err = clk->ops.clock_settime(clk, &ts);
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	case PTP_CLOCK_ADJTIME:
        if (copy_from_user(&tx, uarg, sizeof(struct __kernel_timex))) {
            err = -EFAULT;
        }
        if (clk->ops.clock_adjtime) {
            err = clk->ops.clock_adjtime(clk, &tx);
            if (copy_to_user(uarg, &tx, sizeof(struct __kernel_timex))) {
                err = -EFAULT;
            }
        } else {
            err = -EOPNOTSUPP;
        }
        return err;
	default:
        break;
	}

	if (clk->ops.ioctl)
		err = clk->ops.ioctl(clk, cmd, arg);

	put_posix_clock(clk);

	return err;
}

static int posix_clock_open(struct inode *inode, struct file *fp)
{
	int err;
	struct posix_clock *clk =
		container_of(inode->i_cdev, struct posix_clock, cdev);

	//osal_sema_down_interruptible(&clk->sem);

	if (clk->zombie) {
		err = -ENODEV;
		goto out;
	}
	if (clk->ops.open)
		err = clk->ops.open(clk, fp->f_mode);
	else
		err = 0;

	if (!err) {
		fp->private_data = clk;
	}
out:
	//osal_sema_up(&clk->sem);
	return err;
}

static int posix_clock_release(struct inode *inode, struct file *fp)
{
	struct posix_clock *clk = fp->private_data;
	int err = 0;

	if (clk->ops.release)
		err = clk->ops.release(clk);

	fp->private_data = NULL;

	return err;
}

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

int posix_clock_register(struct posix_clock *clk, struct device *dev)
{
	int err;

	//osal_sema_init(&clk->sem, 1);

	err = qnx_drv_register_ops(&clk->cdev, dev->name, 0, &posix_clock_file_operations);
	if (err) {
		osal_pr_err("Failed register char device %s\n", dev->name);
		return err;
	}
	clk->dev = dev;

	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(posix_clock_register);
#endif

void posix_clock_unregister(struct posix_clock *clk)
{
	qnx_drv_unregister(&clk->cdev);

	//osal_sema_down_interruptible(&clk->sem);
	clk->zombie = true;
	//osal_sema_up(&clk->sem);
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(posix_clock_unregister);
#endif

