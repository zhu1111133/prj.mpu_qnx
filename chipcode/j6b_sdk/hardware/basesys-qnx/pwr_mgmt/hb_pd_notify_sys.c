#include <osal.h>
#include <hb_hwctrl_ioctl.h>
#include <dlfcn.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <debugfs.h>

#include "hb_pd_notify_common.h"
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t pd_gpio_open(struct inode *inodep, struct file *filp)
{
	filp->private_data = inodep->i_private;

	return 0;
}

static int32_t parse_bool_char(char c, bool *res)
{
	switch (c) {
	case '1':
	case 'y': case 'Y':
	case 't': case 'T':
		*res = true;
		return 0;
	case '0':
	case 'n': case 'N':
	case 'f': case 'F':
		*res = false;
		return 0;
	default:
		return -EINVAL;
	}
}

static ssize_t pd_gpio_store(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	bool val;
	int32_t ret;
	char c;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (len < 1)
		return -EINVAL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	if (copy_from_user(&c, buf, 1) != 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_pr_err("%s: Invalid param\n", __func__);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = parse_bool_char(c, &val);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_pr_err("%s: Invalid param, char is [%c]\n", __func__, c);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = hb_gpio_notify(val ? 1 : 0);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret < 0)
		return ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations pd_gpio_notify = {
	.owner		= THIS_MODULE,
	.open		= pd_gpio_open,
	.read		= NULL,
	.write		= pd_gpio_store,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
int pd_debugfs_create(void)
{
	struct dentry *dentry_pointer;
	char name[64] = {0};
	struct dentry *pd_debugfs = NULL;
	//coverity[cert_err33_c_violation:SUPPRESS]
	snprintf(name, sizeof(name), "pd_notify");
	pd_debugfs = debugfs_create_dir(name, NULL);
	if (IS_ERR_OR_NULL((const void*)pd_debugfs)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, name);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("gpio_notify", S_IFREG | S_IRUGO,
			pd_debugfs, NULL, &pd_gpio_notify);
	if (IS_ERR_OR_NULL((const void*)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "gpio_notify");
		debugfs_remove_recursive(pd_debugfs);
		pd_debugfs = NULL;
		return -EFAULT;
	}

	return 0;

}
