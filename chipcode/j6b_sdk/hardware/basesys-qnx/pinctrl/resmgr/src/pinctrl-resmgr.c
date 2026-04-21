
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
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;
    struct device *dev;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    struct pinctrl *pinctrl;
	char name[32];
	int shm_fd;
	pid_t pid;
	char* buffer;
	iofunc_notify_t 		notify[3];
    struct pinctrl_state *state;
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int pinctrl_fops_open(struct inode *inode, struct file *file)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    struct pinctrl_cdev *pinctrl_cdev = container_of(inode->i_cdev, struct pinctrl_cdev, cdev);
	file->private_data = pinctrl_cdev;

    return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int pinctrl_fops_release(struct inode *inode, struct file *file)
{
    file->private_data = NULL;

    return 0;
}

/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]##violation reason SYSSW_V_8.4_02 */
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]##violation reason SYSSW_V_8.7_04 */
static bool atomic_dec_if_gt_one(_Atomic int *v)
{
    int val = atomic_load(v);  // Load the current value

    do {
        if (val <= 1) {
            return false;      // Condition not met; do not decrement
        }

        int new_val = val - 1;
        // Attempt CAS: if *v == val, set it to new_val
        // Note: atomic_compare_exchange_weak updates 'val' to the actual current value on failure
        if (atomic_compare_exchange_weak(v, &val, new_val)) {
            return true;       // Success
        }
        // If CAS fails, 'val' has already been updated to the current value of *v; retry the loop
    } while (true);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long pinctrl_fops_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	long ret = 0;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	void __user *user_ptr = (void __user *)arg;
	struct pinctrl      *pinctrl_p = NULL;
	struct pinctrl_state *state_p = NULL;
	pinctrl_packet_t pinctrl_packet_p;
	struct device *dev = NULL;
	uint32_t gpio = 0;
	switch ((int)cmd) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_PINCTRL_SET:
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
            dev = (struct device *)osal_malloc(sizeof(struct device));
            if (dev == NULL) {
                return -ENOMEM;
            }
            memset(dev, 0, sizeof(struct device));
            ret = (long)osal_copy_from_app(&pinctrl_packet_p, user_ptr, sizeof(pinctrl_packet_t));
            if (ret) {
                ret = -EFAULT;
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto err_dev;
            }
            osal_pr_debug("index %d, name %s\n", pinctrl_packet_p.index, pinctrl_packet_p.state);
            dev->of_node = of_find_node_by_index(NULL, pinctrl_packet_p.index);
            if (IS_ERR(dev->of_node)) {
                osal_pr_err("Can not find dev node, index:%d\n", pinctrl_packet_p.index);
                ret = -EFAULT;
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto err_dev;
            }
            //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
            dev->init_name = (char *)dev->of_node->full_name;
            osal_pr_info("full->name %s set pinctrl\n", dev->init_name);
            pinctrl_p = devm_pinctrl_get(dev);
            if (pinctrl_p == NULL) {
                osal_pr_warn("dev %s no pinctrl\n", dev->init_name);
                ret = -ENOENT;
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto err_dev;
            }
            //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
			if(atomic_dec_if_gt_one((_Atomic int *)&pinctrl_p->users.refcount.refs)) {
                osal_pr_info("full->name %s have pinctrl\n", dev->init_name);
                //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
                free(dev);
                dev = NULL;
            }
            state_p = pinctrl_lookup_state(pinctrl_p, pinctrl_packet_p.state);
            if (state_p == NULL) {
                osal_pr_warn("Failed to lookup state %s\n",  pinctrl_packet_p.state);
                ret = -ENOENT;
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto err_pin;
            }

            ret = pinctrl_select_state(pinctrl_p, state_p);
            if (ret) {
                osal_pr_err("Failed to select pinctrl state\n");
                ret = -EFAULT;
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto err_pin;
            }
            osal_pr_info("Successfully selected pinctrl state %s\n", pinctrl_packet_p.state);
	        break;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_PINCTRL_REQ:
			ret = (long)osal_copy_from_app(&gpio, user_ptr, sizeof(uint32_t));
			if (ret) {
				ret = -EFAULT;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_dev;
			}
			ret = pinctrl_gpio_request(gpio);
			if (ret) {
				ret = -EFAULT;
				osal_pr_err("Failed to request gpio pinctrl\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_dev;
			}
			break;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_PINCTRL_FREE:
			ret = (long)osal_copy_from_app(&gpio, user_ptr, sizeof(uint32_t));
			if (ret) {
				ret = -EFAULT;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_dev;
			}
			pinctrl_gpio_free(gpio);
			break;
		default:
			osal_pr_err("cmd[%d] is err.", cmd);
			break;
	}
    return 0;

err_pin:
    pinctrl_put(pinctrl_p);
err_dev:
    if(dev != NULL) {
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
        free(dev);
        dev = NULL;
    }
    return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct file_operations f_fops = {
	.owner = THIS_MODULE,
	.open = pinctrl_fops_open,
	.release = pinctrl_fops_release,
	.compat_ioctl = pinctrl_fops_ioctl,
    .unlocked_ioctl = pinctrl_fops_ioctl,
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int pinctrl_cdev_create(void)
{
    struct pinctrl_cdev *pinctrl_cdev_p = NULL;
    int ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    pinctrl_cdev_p = osal_kmalloc(sizeof(struct pinctrl_cdev), 0);
    if (NULL == pinctrl_cdev_p) {
		osal_pr_err("%s: malloc lpwm_cdev fail\n", __func__);
		return -ENOMEM;
	}
    memset(pinctrl_cdev_p, 0, sizeof(struct pinctrl_cdev));
	ret = qnx_drv_register_ops(&pinctrl_cdev_p->cdev, "pinctrl", 0, &f_fops);
    if (ret < 0) {
        osal_pr_err("%s: register drv ops failed \n", __func__);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err;
    }
    return ret;
err:
    osal_kfree(pinctrl_cdev_p);
    return ret;
}
