#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/poll.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <of_fdt.h>
#include "osal.h"
#include "qnx_cdev.h"
#include "boardinfo.h"

#include "sysfs.h"

#define BUF_LEN			128
#define SOCINFO_NAME		"hobot-boardinfo"

static const char* adc_boardid;
static const char* soc_gen;
static const char* hw_name;  // need transfer
static const char* soc_name; // need transfer
static const char* chip_id;
static const char* bootdevice_name;
static const char* soc_uid;
static const char* ddr_type; // need transfer
static const char* ddr_size;
static const char* pcie_mode; // need transfer
static const char* version;
static const char* cmdline;

struct hobot_board_info {
	char* code;
	char* soc_name;
	char* hw_name;
	char* pcie_mode;
	char* version;
};

struct hobot_ddr_info {
	char* code;
	char* ddr_type;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_board_info board_of_id[] = {
        /* J6E Midtrim */
        {"0x42", "J6E", "Midtrim", "rc", "A"},
        {"0x44", "J6E", "Midtrim", "rc", "A"},
        {"0x45", "J6E", "Midtrim", "rc", "A"},
        {"0x46", "J6E", "Midtrim", "rc", "A"},
        {"0x47", "J6E", "Midtrim", "rc", "A"},
        {"0x4C", "J6E", "Midtrim", "rc", "B"},
        {"0x4D", "J6E", "Midtrim", "rc", "B"},
        /* J6M Midtrim */
        {"0x4E", "J6M", "Midtrim", "rc", "A"},
        {"0x4F", "J6M", "Midtrim", "rc", "B"},
        {"0x52", "J6M", "Zeekr", "rc", "A"},
        {"0x53", "J6M", "Midtrim", "rc", "B"},
        {"0x54", "J6M", "Zeekr", "rc", "B"},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_ddr_info ddr_info[] = {
	{"0", "LPDDR4"},
	{"1", "LPDDR5"},
	{"4", "LPDDR4x"},
	{"5", "LPDDR5x"}
};

static void boardinfo_parse(void)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	for (index = 0; index < ARRAY_SIZE(board_of_id); index++) {
		if (strcmp(board_of_id[index].code, adc_boardid) == 0) {
			soc_name = board_of_id[index].soc_name;
			hw_name = board_of_id[index].hw_name;
			pcie_mode = board_of_id[index].pcie_mode;
			version = board_of_id[index].version;
			break;
		}
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	for (index = 0; index < ARRAY_SIZE(ddr_info); index++) {
		if (strcmp(ddr_info[index].code, ddr_type) == 0) {
			ddr_type = ddr_info[index].ddr_type;
			break;
		}
	}


}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_gen_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", soc_gen);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t hw_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", hw_name);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", soc_name);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t chip_id_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", chip_id);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t bootdevice_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", bootdevice_name);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_uid_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", soc_uid);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t ddr_type_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", ddr_type);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t ddr_size_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", ddr_size);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t pcie_mode_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", pcie_mode);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t board_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s_%s_%s\n", soc_name, hw_name, version);
	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t adc_boardid_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", adc_boardid);

	return (ssize_t)strlen(buf);
}


//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t version_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, BUF_LEN, "%s\n", version);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t cmdline_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	snprintf(buf, 4096, "%s\n", cmdline);

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_store(struct device *dev, struct device_attribute *attr,
				const char *buf, size_t count)
{
	return (ssize_t)count;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(soc_gen, 0660, soc_gen_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(hw_name, 0660, hw_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(soc_name, 0660, soc_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(chip_id, 0660, chip_id_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(bootdevice, 0660, bootdevice_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(soc_uid, 0660, soc_uid_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(ddr_type, 0660, ddr_type_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(ddr_size, 0660, ddr_size_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(pcie_mode, 0660, pcie_mode_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(board_name, 0660, board_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(adc_boardid, 0660, adc_boardid_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(version, 0660, version_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(cmdline, 0660, cmdline_show, soc_store);

static struct attribute *boardinfo_attributes[] = {
	&dev_attr_soc_gen.attr,
	&dev_attr_hw_name.attr,
	&dev_attr_soc_name.attr,
	&dev_attr_chip_id.attr,
	&dev_attr_bootdevice.attr,
	&dev_attr_soc_uid.attr,
	&dev_attr_ddr_type.attr,
	&dev_attr_ddr_size.attr,
	&dev_attr_pcie_mode.attr,
	&dev_attr_board_name.attr,
	&dev_attr_adc_boardid.attr,
	&dev_attr_version.attr,
	&dev_attr_cmdline.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct attribute_group boardinfo_group = {
	.attrs = boardinfo_attributes,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int boardinfo_probe(struct platform_device *pdev)
{
	int ret = 0;
	struct device *dev = &pdev->dev;

	ret = of_property_read_string(pdev->dev.of_node, "soc_gen",
		&soc_gen);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	ret = of_property_read_string(pdev->dev.of_node, "adc_boardid",
		&adc_boardid);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	ret = of_property_read_string(pdev->dev.of_node, "chip_id",
		&chip_id);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}
	pr_info("chip_id = %s\n", chip_id);

	ret = of_property_read_string(pdev->dev.of_node, "bootdevice_name",
		&bootdevice_name);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	ret = of_property_read_string(pdev->dev.of_node, "soc_uid",
		&soc_uid);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	ret = of_property_read_string(pdev->dev.of_node, "ddr_type",
		&ddr_type);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	ret = of_property_read_string(pdev->dev.of_node, "ddr_size",
		&ddr_size);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	cmdline = of_get_cmdline();
	if (cmdline == NULL) {
		pr_err("get cmdline from dtb failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}


	boardinfo_parse();

	ret = sysfs_create_group(&dev->kobj, &boardinfo_group);
	if (ret < 0) {
		pr_err("Create boardinfo_group failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

exit:
	return ret;
}

int main(int argc, char **argv)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device_sysfs("boardinfo", NULL, boardinfo_probe, "/sys/class/boardinfo");
	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (pdev) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("Can not find boardinfo device\n");
	}

	while (1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1.01
	return 0;
}
