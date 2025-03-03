
/*
 * Hobot pin controller test
 *
 *      Copyright (C) 2024 Hobot
 * *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#include "osal.h"
#include "qnx_cdev.h"
#include "consumer.h"
#include "libpinctrl.h"
#include "pinctrl-osdep.h"
#include "kref.h"
#include "core.h"

struct pinctrl_cdev {
	struct qnx_cdev cdev;
    struct device *dev;
    struct pinctrl *pinctrl;
	char name[32];
	int shm_fd;
	pid_t pid;
	char* buffer;
	iofunc_notify_t 		notify[3];
    struct pinctrl_state *state;
};

static int pinctrl_fops_open(struct inode *inode, struct file *file)
{
    struct pinctrl_cdev *pinctrl_cdev = container_of(inode->i_cdev, struct pinctrl_cdev, cdev);
	file->private_data = pinctrl_cdev;

    return 0;
}

static int pinctrl_fops_release(struct inode *inode, struct file *file)
{
    file->private_data = NULL;

    return 0;
}

static long pinctrl_fops_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	long ret = 0;
    void __user *user_ptr = (void __user *)arg;
    struct pinctrl      *pinctrl_p = NULL;
    struct pinctrl_state *state_p;
    pinctrl_packet_t pinctrl_packet_p;
    struct device *dev;
    dev = (struct device *)osal_malloc(sizeof(struct device));
    if (!dev) {
        return -ENOMEM;
    }
    memset(dev, 0, sizeof(struct device));
	switch (cmd) {
		case DCMD_PINCTRL_SET:
            ret = osal_copy_from_app(&pinctrl_packet_p, user_ptr, sizeof(pinctrl_packet_t));
            if (ret) {
                ret = -EFAULT;
                goto err_dev;
            }
            osal_pr_debug("index %d, name %s\n", pinctrl_packet_p.index, pinctrl_packet_p.state);
            dev->of_node = of_find_node_by_index(NULL, pinctrl_packet_p.index);
            if (IS_ERR(dev->of_node)) {
                osal_pr_err("Can not find dev node, index:%d\n", pinctrl_packet_p.index);
                ret = -EFAULT;
                goto err_dev;
            }
            dev->init_name = (char *)dev->of_node->full_name;
            osal_pr_debug("full->name %s dev %p\n", dev->init_name, dev);
            pinctrl_p = devm_pinctrl_get(dev);
            if (!pinctrl_p) {
                osal_pr_err("pinctrl get fail\n");
                ret = -EFAULT;
                goto err_dev;
            }
            if(kref_read(&pinctrl_p->users) > 1) {
                osal_pr_info("full->name %s have pinctrl\n", dev->init_name);
                free(dev);
                dev = NULL;
            }
            state_p = pinctrl_lookup_state(pinctrl_p, pinctrl_packet_p.state);
            if (!state_p) {
                osal_pr_err("Failed to lookup state %s\n", pinctrl_packet_p.state);
                ret = -EFAULT;
                goto err_pin;
            }

            ret = pinctrl_select_state(pinctrl_p, state_p);
            if (ret) {
                osal_pr_err("Failed to select pinctrl state\n");
                ret = -EFAULT;
                goto err_pin;
            }
            osal_pr_info("Successfully selected pinctrl state\n");
	        break;
	default:
		osal_pr_err("cmd[%d] is err.", cmd);
        free(dev);
        dev = NULL;
		break;
	}
    return 0;

err_pin:
    pinctrl_put(pinctrl_p);
err_dev:
    if(dev) {
        free(dev);
        dev = NULL;
    }
    return ret;
}

static struct file_operations f_fops = {
	.owner = THIS_MODULE,
	.open = pinctrl_fops_open,
	.release = pinctrl_fops_release,
	.compat_ioctl = pinctrl_fops_ioctl,
    .unlocked_ioctl = pinctrl_fops_ioctl,
};

int pinctrl_cdev_create(void)
{
    struct pinctrl_cdev *pinctrl_cdev_p = NULL;
    int ret = 0;
    pinctrl_cdev_p = osal_kmalloc(sizeof(struct pinctrl_cdev), 0);
    if (NULL == pinctrl_cdev_p) {
		osal_pr_err("%s: malloc lpwm_cdev fail\n", __func__);
		return -ENOMEM;
	}
    memset(pinctrl_cdev_p, 0, sizeof(struct pinctrl_cdev));
	ret = qnx_drv_register_ops(&pinctrl_cdev_p->cdev, "pinctrl", 0, &f_fops);
    if (ret < 0) {
        osal_pr_err("%s: register drv ops failed \n", __func__);
        goto err;
    }
    return ret;
err:
    osal_kfree(pinctrl_cdev_p);
    return ret;
}
