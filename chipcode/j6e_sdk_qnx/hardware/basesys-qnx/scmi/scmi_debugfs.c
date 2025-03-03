/**
 * @file scmi_debugfs.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <osal.h>
#include <hb_hwctrl_ioctl.h>

#include "./common/include/hb_scmi.h"
#include "./common/include/scmi_common.h"
#include "./common/include/scmi_protocol.h"
#include "./scmi_inter.h"

struct dentry *scmi_debugfs = NULL;

static int32_t scmi_debugfs_open(struct inode *inodep, struct file *filp)
{
	filp->private_data = inodep->i_private;

	return 0;
}

static ssize_t scmi_clk_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = SCMI_PROTOCOL_CLOCK - SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_drv = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((!scmi_smc_server) || (!scmi_mb_server)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data) {
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_CLOCK);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_CLOCK);

	scmi_drv = scmi_smc_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_clock_dump(scmi_proto, buf + len, name);

	scmi_drv = scmi_mb_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_clock_dump(scmi_proto, buf + len, name);

	if (len > SCMI_DUMP_SIZE_CLOCK) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static ssize_t scmi_power_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = SCMI_PROTOCOL_POWER - SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_drv = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((!scmi_smc_server) || (!scmi_mb_server)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data) {
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_POWER);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_POWER);

	scmi_drv = scmi_smc_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_power_dump(scmi_proto, buf + len, name);

	scmi_drv = scmi_mb_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_power_dump(scmi_proto, buf + len, name);

	if (len > SCMI_DUMP_SIZE_POWER) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static ssize_t scmi_perf_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = SCMI_PROTOCOL_PERF - SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_drv = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((!scmi_smc_server) || (!scmi_mb_server)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data) {
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_PERF);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_PERF);

	scmi_drv = scmi_smc_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_perf_dump(scmi_proto, buf + len, name);

	scmi_drv = scmi_mb_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_perf_dump(scmi_proto, buf + len, name);

	if (len > SCMI_DUMP_SIZE_PERF) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static ssize_t scmi_sensors_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = SCMI_PROTOCOL_SENSOR - SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_drv = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((!scmi_smc_server) || (!scmi_mb_server)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data) {
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_SENSOR);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_SENSOR);

	scmi_drv = scmi_smc_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_sensors_dump(scmi_proto, buf + len, name);

	scmi_drv = scmi_mb_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_sensors_dump(scmi_proto, buf + len, name);

	if (len > SCMI_DUMP_SIZE_SENSOR) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static ssize_t scmi_reset_dump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf = NULL;
	size_t len = 0;
	int32_t proto_id = SCMI_PROTOCOL_RESET - SCMI_PROTOCOL_BASE;
	struct scmi_drv *scmi_drv = NULL;
	struct scmi_protocol *scmi_proto;
	char *name = NULL;

	if ((!scmi_smc_server) || (!scmi_mb_server)) {
		osal_pr_err("%s: SCMI server is not initialized\n", __func__);
		return 0;
	}

	if (filp->private_data) {
		name = filp->private_data;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_malloc(SCMI_DUMP_SIZE_RESET);
	if (buf == NULL) {
		osal_pr_err("%s: No memory left.\n", __func__);
		return 0;
	}
	memset(buf, 0, SCMI_DUMP_SIZE_RESET);

	scmi_drv = scmi_smc_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_reset_dump(scmi_proto, buf + len, name);

	scmi_drv = scmi_mb_server->scmi_drv;
	scmi_proto = &scmi_drv->proto[proto_id];
	len += scmi_proto_reset_dump(scmi_proto, buf + len, name);

	if (len > SCMI_DUMP_SIZE_RESET) {
		osal_pr_err("#### %s: FATAL Error buf is too small\n", __func__);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free(buf);

	return ret;
}

static const struct file_operations scmi_clk_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_clk_dump,
	.write		= NULL,
};

static const struct file_operations scmi_power_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_power_dump,
	.write		= NULL,
};

static const struct file_operations scmi_perf_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_perf_dump,
	.write		= NULL,
};

static const struct file_operations scmi_sensors_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_sensors_dump,
	.write		= NULL,
};

static const struct file_operations scmi_reset_ops = {
	.owner		= THIS_MODULE,
	.open		= scmi_debugfs_open,
	.read		= scmi_reset_dump,
	.write		= NULL,
};

int scmi_debugfs_create(void)
{
	struct dentry *dentry_pointer;
	char name[64] = {0};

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

	return 0;
}
