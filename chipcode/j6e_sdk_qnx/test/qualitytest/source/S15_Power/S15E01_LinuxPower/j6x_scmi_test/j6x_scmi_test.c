/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: j6x_scmi_test.c
 * @NO{S15E03C01}
 * @ASIL{B}
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <linux/of_platform.h>
#include <linux/kallsyms.h>

#include "j6x_scmi_test.h"
#include "common.h"
#define J6X_SCMI_TEST_NAME "j6x_scmi_test"

typedef struct _scmi_test_dev {
	struct device *dev;
	struct mutex pm_lock;
	scmi_test_pro_info *pro_info;
	uint32_t fake_power_id;
	uint32_t fake_syspower_id;
	uint32_t fake_perf_id;
	uint32_t fake_clock_id;
	uint32_t fake_sensor_id;
	uint32_t fake_reset_id;
	uint32_t fake_volt_id;
} scmi_test_dev;

static scmi_test_dev *g_scmi_test_dev;

static scmi_test_pro_info *j6x_scmi_test_get_pro_info(uint32_t pro_id)
{
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(pro_info); i++) {
		if (pro_info[i].pro_id == pro_id)
			return &pro_info[i];
	}

	pr_err("failed to find pro_id:0x%x support\n", pro_id);

	return NULL;
}

static int32_t j6x_scmi_test_open(struct inode *inodeptr, struct file *fileptr)
{
	fileptr->private_data = g_scmi_test_dev;

	return 0;
}

static ssize_t j6x_scmi_test_read(struct file *fileptr, char __user *user_buf,
				  size_t count, loff_t *ppos)
{
	ssize_t ret;
	char *buf;
	uint32_t i, j;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	ret = scnprintf(buf, PAGE_SIZE, "J6X SCMI test case:\n");
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret,
			 "%8s%30s%8s%40s\n", "pro_id", "pro_name", "cmd_id",
			 "cmd_name");

	for (i = 0; i < ARRAY_SIZE(pro_info); i++) {
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret,
				 "%4s0x%02x%30s\n", "", pro_info[i].pro_id,
				 pro_info[i].pro_name);
		for (j = 0; j < pro_info[i].cmd_num; j++) {
			/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
			ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret,
					 "%42s0x%02x%40s\n", "",
					 pro_info[i].cmd_info[j].cmd_id,
					 pro_info[i].cmd_info[j].cmd_name);
		}
	}

	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(
		buf + ret, PAGE_SIZE - (uint32_t)ret,
		"usage: echo 0x<dev_id<xx>>[pro_id<xx>][cmd_id<xx>] > /dev/%s\n",
		J6X_SCMI_TEST_NAME);
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(
		buf + ret, PAGE_SIZE - (uint32_t)ret,
		"ex: echo 0x1406 > /dev/%s "
		"# test SCMI_PROTOCOL_CLOCK CLOCK_RATE_GET for default device\n",
		J6X_SCMI_TEST_NAME);
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(
		buf + ret, PAGE_SIZE - (uint32_t)ret,
		"ex: echo 0x011406 > /dev/%s "
		"# test SCMI_PROTOCOL_CLOCK CLOCK_RATE_GET for device 1\n",
		J6X_SCMI_TEST_NAME);

	ret = simple_read_from_buffer(user_buf, count, ppos, buf, (size_t)ret);

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_func(scmi_test_pro_info *info, uint32_t cmd_id,
				  void *tx_buf, size_t tx_size, void *rx_buf,
				  size_t rx_size)
{
	int32_t ret;
	struct scmi_xfer *t;

	if (info->ph == NULL) {
		pr_err("%s ph is not initialized\n", info->pro_name);
		return -EINVAL;
	}

	ret = info->ph->xops->xfer_get_init(info->ph, cmd_id, tx_size, 0, &t);
	if (ret) {
		pr_err("failed to init xfer for cmd_id:0x%x\n", cmd_id);
		return ret;
	}
	if (tx_buf != NULL) {
		t->tx.buf = tx_buf;
	}
	ret = info->ph->xops->do_xfer(info->ph, t);
	info->ph->xops->xfer_put(info->ph, t);
	if (rx_buf != NULL) {
		memcpy(rx_buf, t->rx.buf, rx_size);
	}

	return ret;
}

static int32_t j6x_scmi_test_power(scmi_test_pro_info *info,
				   uint32_t fake_power_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case POWER_DOMAIN_ATTRIBUTES:
		put_unaligned_le32(fake_power_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case POWER_STATE_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_power_set_state *txbuf =
			(struct scmi_power_set_state *)buf;
		uint32_t status;
		put_unaligned_le32(fake_power_id, buf);
		ret = j6x_scmi_test_func(info, POWER_STATE_GET, buf,
					 sizeof(uint32_t), &status,
					 sizeof(status));
		if (ret) {
			pr_err("POWER_STATE_GET failed\n");
			break;
		}
		txbuf->flags = cpu_to_le32(1);
		txbuf->domain = cpu_to_le32(fake_power_id);
		txbuf->state = cpu_to_le32(status);
		ret = j6x_scmi_test_func(info, cmd_id, txbuf,
					 sizeof(struct scmi_power_set_state),
					 NULL, 0);
		break;
	}
	case POWER_STATE_GET:
		put_unaligned_le32(fake_power_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_syspower(scmi_test_pro_info *info,
				      uint32_t fake_syspower_id,
				      uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case SYS_POWER_STATE_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_syspower_set_state *txbuf =
			(struct scmi_syspower_set_state *)buf;
		uint32_t status;
		ret = j6x_scmi_test_func(info, SYS_POWER_STATE_GET, NULL, 0,
					 &status, sizeof(status));
		if (ret) {
			pr_err("SYS_POWER_STATE_GET failed\n");
			break;
		}
		txbuf->flags = cpu_to_le32(1);
		txbuf->state = cpu_to_le32(status);
		ret = j6x_scmi_test_func(info, cmd_id, txbuf,
					 sizeof(struct scmi_syspower_set_state),
					 NULL, 0);
		break;
	}
	case SYS_POWER_STATE_GET:
		ret = j6x_scmi_test_func(info, cmd_id, NULL, 0, NULL, 0);
		break;
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_perf(scmi_test_pro_info *info,
				  uint32_t fake_perf_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case PERF_DOMAIN_ATTRIBUTES:
		put_unaligned_le32(fake_perf_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case PERF_DESCRIBE_LEVELS: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_perf_describe_levels *txbuf =
			(struct scmi_msg_perf_describe_levels *)buf;
		txbuf->domain = cpu_to_le32(0);
		txbuf->level_index = cpu_to_le32(fake_perf_id);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_perf_describe_levels), NULL, 0);
		break;
	}
	case PERF_LIMITS_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_perf_set_limits *txbuf =
			(struct scmi_perf_set_limits *)buf;
		/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
		struct scmi_perf_get_limits *rxbuf = kmalloc(
			sizeof(struct scmi_power_set_state), GFP_KERNEL);
		if (rxbuf == NULL) {
			kfree(buf);
			pr_err("kmalloc failed\n");
			return -ENOMEM;
		}
		put_unaligned_le32(fake_perf_id, buf);
		ret = j6x_scmi_test_func(info, PERF_LIMITS_GET, buf,
					 sizeof(uint32_t), rxbuf,
					 sizeof(*rxbuf));
		if (ret) {
			pr_err("PERF_LIMITS_GET failed\n");
			kfree(rxbuf);
			break;
		}
		txbuf->domain = cpu_to_le32(fake_perf_id);
		txbuf->max_level = cpu_to_le32(rxbuf->max_level);
		txbuf->min_level = cpu_to_le32(rxbuf->min_level);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_perf_set_limits),
					 NULL, 0);
		kfree(rxbuf);
		break;
	}
	case PERF_LIMITS_GET:
		put_unaligned_le32(fake_perf_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case PERF_LEVEL_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_perf_set_level *txbuf =
			(struct scmi_perf_set_level *)buf;
		uint32_t level;
		put_unaligned_le32(fake_perf_id, buf);
		ret = j6x_scmi_test_func(info, PERF_LEVEL_GET, buf,
					 sizeof(uint32_t), &level,
					 sizeof(level));
		if (ret) {
			pr_err("PERF_LEVEL_GET failed\n");
			break;
		}
		txbuf->domain = cpu_to_le32(fake_perf_id);
		txbuf->level = cpu_to_le32(level);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_perf_set_level),
					 NULL, 0);
		break;
	}
	case PERF_LEVEL_GET:
		put_unaligned_le32(fake_perf_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_clock(scmi_test_pro_info *info,
				   uint32_t fake_clock_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case CLOCK_ATTRIBUTES:
		put_unaligned_le32(fake_clock_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case CLOCK_DESCRIBE_RATES: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_clock_describe_rates *txbuf =
			(struct scmi_msg_clock_describe_rates *)buf;
		txbuf->id = cpu_to_le32(fake_clock_id);
		txbuf->rate_index = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_clock_describe_rates), NULL, 0);
		break;
	}
	case CLOCK_RATE_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_clock_set_rate *txbuf =
			(struct scmi_clock_set_rate *)buf;
		uint64_t rate;
		put_unaligned_le32(fake_clock_id, buf);
		ret = j6x_scmi_test_func(info, CLOCK_RATE_GET, buf,
					 sizeof(uint32_t), &rate, sizeof(rate));
		if (ret) {
			pr_err("CLOCK_RATE_GET failed\n");
			break;
		}
		txbuf->flags = cpu_to_le32(0);
		txbuf->id = cpu_to_le32(fake_clock_id);
		txbuf->value_low = cpu_to_le32(rate & 0xffffffff);
		txbuf->value_high = cpu_to_le32(rate >> 32);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_clock_set_rate),
					 NULL, 0);
		break;
	}
	case CLOCK_RATE_GET:
		put_unaligned_le32(fake_clock_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case CLOCK_CONFIG_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_clock_set_config *txbuf =
			(struct scmi_clock_set_config *)buf;
		txbuf->id = cpu_to_le32(fake_clock_id);
		txbuf->attributes = cpu_to_le32(1);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_clock_set_config),
					 NULL, 0);
		break;
	}
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_sensor(scmi_test_pro_info *info,
				    uint32_t fake_sensor_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case SENSOR_DESCRIPTION_GET:
		put_unaligned_le32(fake_sensor_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case SENSOR_TRIP_POINT_NOTIFY: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_sensor_request_notify *txbuf =
			(struct scmi_msg_sensor_request_notify *)buf;
		txbuf->id = cpu_to_le32(fake_sensor_id);
		txbuf->event_control = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_sensor_request_notify), NULL, 0);
		break;
	}
	case SENSOR_TRIP_POINT_CONFIG: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_set_sensor_trip_point *txbuf =
			(struct scmi_msg_set_sensor_trip_point *)buf;
		txbuf->id = cpu_to_le32(fake_sensor_id);
		txbuf->event_control = cpu_to_le32(0);
		txbuf->value_low = cpu_to_le32(0);
		txbuf->value_high = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_set_sensor_trip_point), NULL, 0);
		break;
	}
	case SENSOR_READING_GET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_sensor_reading_get *txbuf =
			(struct scmi_msg_sensor_reading_get *)buf;
		txbuf->id = cpu_to_le32(fake_sensor_id);
		txbuf->flags = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_sensor_reading_get), NULL, 0);
		break;
	}
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_reset(scmi_test_pro_info *info,
				   uint32_t fake_reset_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case RESET_DOMAIN_ATTRIBUTES:
		put_unaligned_le32(fake_reset_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case RESET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_reset_domain_reset *txbuf =
			(struct scmi_msg_reset_domain_reset *)buf;
		txbuf->domain_id = cpu_to_le32(fake_reset_id);
		txbuf->flags = cpu_to_le32(BIT(0));
		txbuf->reset_state = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_reset_domain_reset), NULL, 0);
		break;
	}
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_volt(scmi_test_pro_info *info,
				  uint32_t fake_volt_id, uint32_t cmd_id)
{
	int32_t ret;
	void *buf;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	switch (cmd_id) {
	case VOLTAGE_DOMAIN_ATTRIBUTES:
		put_unaligned_le32(fake_volt_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case VOLTAGE_DESCRIBE_LEVELS: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_cmd_describe_levels *txbuf =
			(struct scmi_msg_cmd_describe_levels *)buf;
		txbuf->domain_id = cpu_to_le32(fake_volt_id);
		txbuf->level_index = cpu_to_le32(0);
		ret = j6x_scmi_test_func(
			info, cmd_id, buf,
			sizeof(struct scmi_msg_cmd_describe_levels), NULL, 0);
		break;
	}
	case VOLTAGE_CONFIG_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_cmd_config_set *txbuf =
			(struct scmi_msg_cmd_config_set *)buf;
		uint32_t config;
		put_unaligned_le32(fake_volt_id, buf);
		ret = j6x_scmi_test_func(info, VOLTAGE_CONFIG_GET, buf,
					 sizeof(uint32_t), &config,
					 sizeof(config));
		if (ret) {
			pr_err("VOLTAGE_CONFIG_GET failed\n");
			break;
		}
		txbuf->domain_id = cpu_to_le32(fake_volt_id);
		txbuf->config = cpu_to_le32(config);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_msg_cmd_config_set),
					 NULL, 0);
		break;
	}
	case VOLTAGE_CONFIG_GET:
		put_unaligned_le32(fake_volt_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	case VOLTAGE_LEVEL_SET: {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		struct scmi_msg_cmd_level_set *txbuf =
			(struct scmi_msg_cmd_level_set *)buf;
		uint32_t level;
		put_unaligned_le32(fake_volt_id, buf);
		ret = j6x_scmi_test_func(info, VOLTAGE_LEVEL_GET, buf,
					 sizeof(uint32_t), &level,
					 sizeof(level));
		if (ret) {
			pr_err("VOLTAGE_LEVEL_GET failed\n");
			break;
		}
		txbuf->domain_id = cpu_to_le32(fake_volt_id);
		txbuf->voltage_level = cpu_to_le32(level);
		txbuf->flags = cpu_to_le32(0);
		ret = j6x_scmi_test_func(info, cmd_id, buf,
					 sizeof(struct scmi_msg_cmd_level_set),
					 NULL, 0);
		break;
	}
	case VOLTAGE_LEVEL_GET:
		put_unaligned_le32(fake_volt_id, buf);
		ret = j6x_scmi_test_func(info, cmd_id, buf, sizeof(uint32_t),
					 NULL, 0);
		break;
	default:
		pr_err("%s not support cmd_id:0x%x\n", info->pro_name, cmd_id);
		ret = -EINVAL;
		break;
	}

	kfree(buf);

	return ret;
}

static int32_t j6x_scmi_test_protocol(scmi_test_pro_info *info,
				      scmi_test_dev *stdev, uint32_t pro_id,
				      uint32_t cmd_id)
{
	int32_t ret;

	switch (pro_id) {
	case (uint32_t)SCMI_PROTOCOL_POWER:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_power_id;
		ret = j6x_scmi_test_power(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_SYSTEM:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_syspower_id;
		ret = j6x_scmi_test_syspower(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_PERF:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_perf_id;
		ret = j6x_scmi_test_perf(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_CLOCK:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_clock_id;
		ret = j6x_scmi_test_clock(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_SENSOR:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_sensor_id;
		ret = j6x_scmi_test_sensor(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_RESET:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_reset_id;
		ret = j6x_scmi_test_reset(info, info->test_dev_id, cmd_id);
		break;
	case (uint32_t)SCMI_PROTOCOL_VOLTAGE:
		if (info->test_dev_id == 0U)
			info->test_dev_id = stdev->fake_volt_id;
		ret = j6x_scmi_test_volt(info, info->test_dev_id, cmd_id);
		break;
	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

static ssize_t j6x_scmi_test_write(struct file *fileptr, const char *data,
				   size_t len, loff_t *ppos)
{
	scmi_test_dev *stdev;
	char userbuf[512];
	ssize_t ret;
	int32_t err;
	uint32_t cmd;
	uint32_t dev_id, pro_id, cmd_id;
	scmi_test_pro_info *info;

	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	stdev = fileptr->private_data;

	memset(userbuf, 0x00, sizeof(userbuf));
	if (copy_from_user(userbuf, data, len) != 0U)
		return -EFAULT;
	err = kstrtou32(userbuf, 16, &cmd);
	dev_id = DEVID(cmd);
	pro_id = PROID(cmd);
	cmd_id = CMDID(cmd);
	pr_debug("%s: test target: 0x%02x 0x%02x\n", __func__, pro_id, cmd_id);

	info = j6x_scmi_test_get_pro_info(pro_id);
	if (info == NULL) {
		pr_err("invalid pro_id:0x%x\n", pro_id);
		return -EINVAL;
	}
	info->test_dev_id = dev_id;

	switch (cmd_id) {
	case (uint32_t)PROTOCOL_VERSION:
		err = j6x_scmi_test_func(info, cmd_id, NULL, 0, NULL, 0);
		pr_info("test for pro:0x%x cmd:0x%x %s\n", pro_id, cmd_id,
			(err != 0) ? "failed" : "success");
		goto exit_write;
	case (uint32_t)PROTOCOL_ATTRIBUTES:
		err = j6x_scmi_test_func(info, cmd_id, NULL, 0, NULL, 0);
		pr_info("test for pro:0x%x cmd:0x%x %s\n", pro_id, cmd_id,
			(err != 0) ? "failed" : "success");
		goto exit_write;
	default:
		/* no need */
		break;
	}

	err = j6x_scmi_test_protocol(info, stdev, pro_id, cmd_id);

	pr_info("test for dev:0x%x pro:0x%x cmd:0x%x %s\n", info->test_dev_id, pro_id, cmd_id,
		(err != 0) ? "failed" : "success");

exit_write:
	if (err == 0)
		ret = (ssize_t)len;
	else
		ret = (ssize_t)err;

	return ret;
}

static const struct file_operations j6x_scmi_test_fops = {
	.owner = THIS_MODULE,
	.open = j6x_scmi_test_open,
	.write = j6x_scmi_test_write,
	.read = j6x_scmi_test_read,
};

static struct miscdevice j6x_scmi_test_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = J6X_SCMI_TEST_NAME,
	.fops = &j6x_scmi_test_fops,
};

static int32_t j6x_scmi_test_info_init(scmi_test_dev *stdev)
{
	struct device_node *np;
	int32_t ret;

	np = of_find_node_by_name(NULL, "j6x_scmi_test");
	if (np == NULL) {
		dev_err(stdev->dev, "No scmi_test description\n");
		return -ENODEV;
	}

	ret = of_property_read_u32(np, "fake_power_id", &stdev->fake_power_id);
	if (ret) {
		dev_err(stdev->dev,
			"j6x_scmi_test get fake_power_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_syspower_id",
				   &stdev->fake_syspower_id);
	if (ret) {
		dev_err(stdev->dev,
			"j6x_scmi_test get fake_syspower_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_perf_id", &stdev->fake_perf_id);
	if (ret) {
		dev_err(stdev->dev, "j6x_scmi_test get fake_perf_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_clock_id", &stdev->fake_clock_id);
	if (ret) {
		dev_err(stdev->dev,
			"j6x_scmi_test get fake_clock_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_sensor_id",
				   &stdev->fake_sensor_id);
	if (ret) {
		dev_err(stdev->dev,
			"j6x_scmi_test get fake_sensor_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_reset_id", &stdev->fake_reset_id);
	if (ret) {
		dev_err(stdev->dev,
			"j6x_scmi_test get fake_reset_id failed!\n");
	}

	ret = of_property_read_u32(np, "fake_volt_id", &stdev->fake_volt_id);
	if (ret) {
		dev_err(stdev->dev, "j6x_scmi_test get fake_volt_id failed!\n");
	}

	return 0;
}

static int32_t scmi_test_init_sdev_ph(struct scmi_device *sdev,
				      scmi_test_pro_info *info)
{
	int32_t ret;
	struct scmi_protocol_handle *ph;
	struct scmi_handle *handle = sdev->handle;

	ret = handle->devm_protocol_acquire(sdev, sdev->protocol_id);
	if (ret) {
		dev_err(&sdev->dev, "protocol%d acquire failed!\n",
			sdev->protocol_id);
		return ret;
	}

	info->ops = handle->devm_protocol_get(sdev, sdev->protocol_id, &ph);
	if (IS_ERR(info->ops)) {
		dev_err(&sdev->dev, "get protocol %d failed\n",
			sdev->protocol_id);
		return (int32_t)PTR_ERR(info->ops);
	}

	info->ph = ph;

	return 0;
}

static int32_t scmi_test_init_sdev_func(struct device *dev, void *data)
{
	int32_t ret;
	uint32_t i;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	struct scmi_device *sdev = container_of(dev, struct scmi_device, dev);

	for (i = 0; i < ARRAY_SIZE(pro_info); i++) {
		if (sdev->protocol_id == pro_info[i].pro_id) {
			pro_info[i].sdev = sdev;
			ret = scmi_test_init_sdev_ph(sdev, &pro_info[i]);
			if (ret) {
				dev_err(dev, "init sdev ph failed:%d\n", ret);
				return ret;
			}
			dev_dbg(dev, "get %d sdev\n", pro_info[i].pro_id);
			return 0;
		}
	}
	dev_info(dev, "%s %d is no need to test\n", sdev->name,
		 sdev->protocol_id);

	return 0;
}

static int32_t j6x_scmi_test_init_sdev(scmi_test_dev *stdev)
{
	struct device_node *scmi_node;
	struct platform_device *pdev;

	scmi_node = of_find_node_by_name(NULL, "scmi");
	if (scmi_node == NULL) {
		dev_err(stdev->dev, "No scmi description\n");
		return -ENODEV;
	}

	pdev = of_find_device_by_node(scmi_node);
	if (pdev == NULL) {
		dev_err(stdev->dev, "failed to find %s pdev\n",
			scmi_node->name);
		return -ENODEV;
	}

	return device_for_each_child(&pdev->dev, stdev,
				     scmi_test_init_sdev_func);
}

static int32_t j6x_scmi_test_probe(struct platform_device *pdev)
{
	int32_t ret;
	scmi_test_dev *stdev;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	stdev = devm_kzalloc(&pdev->dev, sizeof(scmi_test_dev), GFP_KERNEL);
	if (stdev == NULL) {
		dev_err(&pdev->dev, "failed to alloc scmi structure\n");
		return -ENOMEM;
	}
	dev_set_drvdata(&pdev->dev, stdev);

	stdev->dev = &pdev->dev;
	stdev->pro_info = pro_info;
	ret = j6x_scmi_test_info_init(stdev);
	if (ret) {
		dev_err(&pdev->dev, "failed to init scmi test info\n");
		return ret;
	}

	ret = j6x_scmi_test_init_sdev(stdev);
	if (ret) {
		dev_err(&pdev->dev, "failed to init scmi dev info\n");
		return ret;
	}

	mutex_init(&stdev->pm_lock);
	g_scmi_test_dev = stdev;

	ret = misc_register(&j6x_scmi_test_miscdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "%s: failed to register scmi_test device\n",
			__func__);
		return -1;
	}

	return 0;
}

static int32_t j6x_scmi_test_remove(struct platform_device *pdev)
{
	misc_deregister(&j6x_scmi_test_miscdev);
	return 0;
}

static const struct of_device_id j6x_scmi_test_dt_ids[] = {
	{
		.compatible = "hobot,j6x-scmi-test",
	},
	{},
};
/* coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01 */
MODULE_DEVICE_TABLE(of, j6x_scmi_test_dt_ids);

static struct platform_driver j6x_scmi_test_driver = {
	.probe	= j6x_scmi_test_probe,
	.remove = j6x_scmi_test_remove,
	.driver = {
		.name  = "scmi_test",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(j6x_scmi_test_dt_ids),
	},
};

module_platform_driver(j6x_scmi_test_driver);

MODULE_AUTHOR("XIN ZHU <xin01.zhu@horizon.cc>");
MODULE_DESCRIPTION("Horizon SCMI test driver");
MODULE_LICENSE("GPL");
