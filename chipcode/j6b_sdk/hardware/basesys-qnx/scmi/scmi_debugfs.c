/**
 * @file scmi_debugfs.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <osal.h>
#include <hb_hwctrl_ioctl.h>
#include <dlfcn.h>

#include "./common/include/hb_scmi.h"
#include "./common/include/scmi_common.h"
#include "./common/include/scmi_protocol.h"
#include "./scmi_inter.h"

#define SCMI_TEST_SO_NAME "/app/testcase/S15_Power/S15E01/j6x_scmi_test/libj6x_scmi_test.so"
typedef int (*test_init)(struct hb_scmi_server *scmi_server);

static int32_t scmi_debugfs_open(struct inode *inodep, struct file *filp)
{
	filp->private_data = inodep->i_private;

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_clk_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = (int)SCMI_PROTOCOL_CLOCK - (int)SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_driver = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((scmi_smc_server == NULL) && (scmi_mb_server == NULL)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		name = (char *)filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_CLOCK);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_CLOCK);
	if (scmi_smc_server != NULL) {
		scmi_driver = scmi_smc_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_clock_dump(scmi_proto, buf + len, name);
	}
	if (scmi_mb_server != NULL) {
		scmi_driver = scmi_mb_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_clock_dump(scmi_proto, buf + len, name);
	}
	if (len > (size_t)SCMI_DUMP_SIZE_CLOCK) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_power_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = (int)SCMI_PROTOCOL_POWER - (int)SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_driver = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((scmi_smc_server == NULL) && (scmi_mb_server == NULL)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		name = (char *)filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_POWER);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_POWER);

	if (scmi_smc_server != NULL) {
		scmi_driver = scmi_smc_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_power_dump(scmi_proto, buf + len, name);
	}
	if (scmi_mb_server != NULL) {
		scmi_driver = scmi_mb_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_power_dump(scmi_proto, buf + len, name);
	}
	if (len > (size_t)SCMI_DUMP_SIZE_POWER) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_perf_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = (int)SCMI_PROTOCOL_PERF - (int)SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_driver = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((scmi_smc_server == NULL) && (scmi_mb_server == NULL)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		name = (char *)filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_PERF);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_PERF);
	if (scmi_smc_server != NULL) {
		scmi_driver = scmi_smc_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_perf_dump(scmi_proto, buf + len, name);
	}
	if (scmi_mb_server != NULL) {
		scmi_driver = scmi_mb_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_perf_dump(scmi_proto, buf + len, name);
	}
	if (len > (size_t)SCMI_DUMP_SIZE_PERF) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_sensors_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = (int)SCMI_PROTOCOL_SENSOR - (int)SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_driver = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((scmi_smc_server == NULL) && (scmi_mb_server == NULL)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_SENSOR);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_SENSOR);
	if (scmi_smc_server != NULL) {
		scmi_driver = scmi_smc_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_sensors_dump(scmi_proto, buf + len, name);
	}
	if (scmi_mb_server != NULL) {
		scmi_driver = scmi_mb_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_sensors_dump(scmi_proto, buf + len, name);
	}
	if (len > (size_t)SCMI_DUMP_SIZE_SENSOR) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_reset_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = (int)SCMI_PROTOCOL_RESET - (int)SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_driver = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((scmi_smc_server == NULL) && (scmi_mb_server == NULL)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_RESET);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_RESET);
	if (scmi_smc_server != NULL) {
		scmi_driver = scmi_smc_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_reset_dump(scmi_proto, buf + len, name);
	}
	if (scmi_mb_server != NULL) {
		scmi_driver = scmi_mb_server->scmi_driver;
		scmi_proto = &scmi_driver->proto[proto_id];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		len += scmi_proto_reset_dump(scmi_proto, buf + len, name);
	}
	if (len > (size_t)SCMI_DUMP_SIZE_RESET) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static ssize_t scmi_test_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t len = 0;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(user_buf, count, "For scmi self test\n");

	return len;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t scmi_test_store(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	int32_t ret = 0;
	static void *dl_handle = NULL;

	if (scmi_mb_server == NULL && scmi_smc_server == NULL) {
		osal_pr_err("scmi server is not initialized\n");
		return -ENODEV;
	}
	osal_pr_err("%s", buf);

	if (strncmp(buf, "test", strlen("test")) != 0) {
		osal_pr_err("Parameter error!\n");
		return -EINVAL;
	}

	dl_handle = dlopen(SCMI_TEST_SO_NAME, RTLD_LAZY);
	if (dl_handle == NULL) {
		osal_pr_err("dlopen %s error! %s\n", SCMI_TEST_SO_NAME, dlerror());
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	test_init scmi_test = (test_init)dlsym(dl_handle, "j6x_scmi_test_init");
	if (scmi_test == NULL) {
		osal_pr_err("dlsym: Cannot find j6x_scmi_test_init function!\n");
		dlclose(dl_handle);
		return  -ENODEV;
	}
	if (scmi_mb_server != NULL) {
		ret = scmi_test(scmi_mb_server);
	} else {
		ret = scmi_test(scmi_smc_server);
	}
	if (ret != 0) {
		osal_pr_err("j6x_scmi_test_init error! ret:%d\n", ret);
		return  -EFAULT;
	}

	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_clk_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_clk_dump,
	.write		= NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_power_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_power_dump,
	.write		= NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_perf_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_perf_dump,
	.write		= NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_sensors_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_sensors_dump,
	.write		= NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_reset_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_reset_dump,
	.write		= NULL,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct file_operations scmi_test_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_test_dump,
	.write		= scmi_test_store,
};

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int scmi_debugfs_create(void)
{
	struct dentry *dentry_pointer;
	char name[64] = {0};
	static struct dentry *scmi_debugfs = NULL;
	//coverity[cert_err33_c_violation:SUPPRESS]
	snprintf(name, sizeof(name), "scmi");
	scmi_debugfs = debugfs_create_dir(name, NULL);
	if (IS_ERR_OR_NULL((const void *)scmi_debugfs)) {
		osal_pr_err("%s: SCMI create debugfs dir[%s] failed\n", __func__, name);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("clk", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_clk_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "clk");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("power", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_power_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "power");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("perf", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_perf_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "perf");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("sensors", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_sensors_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "sensors");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("reset", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_reset_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "reset");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("perf_bpu0", S_IFREG | S_IRUGO,
			scmi_debugfs, "PERF_IDX_BPU0_D", &scmi_perf_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "perf");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("perf_cpu_clust0", S_IFREG | S_IRUGO,
			scmi_debugfs, "CPU_CLUST0_DFS", &scmi_perf_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "perf");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("test", S_IFREG | S_IRUGO,
			scmi_debugfs, NULL, &scmi_test_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		osal_pr_err("%s: Create file[%s] failed\n", __func__, "test");
		debugfs_remove_recursive(scmi_debugfs);
		scmi_debugfs = NULL;
		return -EFAULT;
	}

	return 0;
}
