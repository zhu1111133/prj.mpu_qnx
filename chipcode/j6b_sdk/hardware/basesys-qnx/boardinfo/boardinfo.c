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
#include "osal_log_ctx.h"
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
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2.01
static const char* pcie_mode; // need transfer
#endif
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

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_board_info board_of_id[] = {
	/* J6E CVB */
	{"0x22", "J6E", "CVB", "rc", "V1.0"},
	{"0x23", "J6E", "CVB", "ep", "V1.0"},
	/* J6M EVM */
	{"0x30", "J6M", "EVM", "ep", "V1.0"},
	{"0x39", "J6M", "EVM", "rc", "V1.0"},
	/* J6E EVM */
	{"0x3A", "J6E", "EVM", "rc", "V1.0"},
	{"0x3B", "J6E", "EVM", "ep", "V1.0"},
	/* J6E Matrix */
	{"0x40", "J6E", "Matrix", "rc", "V1.0"},
	{"0x41", "J6E", "Matrix", "ep", "V1.0"},
	{"0x42", "J6E", "Matrix", "rc", "V1.1"},
	{"0x43", "J6E", "Matrix", "ep", "V1.1"},
	/* J6E Matrix B*/
	{"0x44", "J6E", "Matrix", "rc", "V2.0"},
	{"0x45", "J6E", "Matrix", "ep", "V2.0"},
	/* J6M Matrix */
	{"0x48", "J6M", "Matrix", "rc", "V1.0"},
	{"0x49", "J6M", "Matrix", "ep", "V1.0"},
	{"0x4A", "J6M", "Matrix", "rc", "V1.1"},
	{"0x4B", "J6M", "Matrix", "ep", "V1.1"},
	/* J6M Matrix B*/
	{"0x4C", "J6M", "Matrix", "rc", "V2.0"},
	{"0x4D", "J6M", "Matrix", "ep", "V2.0"},
	/* J6E/M EMC */
	{"0x50", "J6E", "EMC", "", "V1.0"},
	{"0x51", "J6M", "EMC", "", "V1.0"},
	/* J6M SIP Matrix */
	{"0x60", "J6M", "SIP_Matrix", "rc", "V1.0"},
	{"0x61", "J6M", "SIP_Matrix", "ep", "V1.0"},
	{"0x62", "J6M", "SIP_Matrix", "rc", "V1.1"},
	{"0x63", "J6M", "SIP_Matrix", "ep", "V1.1"},
	{"0x64", "J6M", "SIP_Matrix", "rc", "V2.0"},
	{"0x65", "J6M", "SIP_Matrix", "ep", "V2.0"},
	/* J6E SIP Matrix */
	{"0x68", "J6E", "SIP_Matrix", "rc", "V1.1"},
	{"0x69", "J6E", "SIP_Matrix", "ep", "V1.1"},
	{"0x6A", "J6E", "SIP_Matrix", "rc", "V2.0"},
	{"0x6B", "J6E", "SIP_Matrix", "ep", "V2.0"},
	/* J6E SIP CVB */
	{"0x70", "J6E", "SIP_CVB", "rc", "V1.0"},
	{"0x71", "J6E", "SIP_CVB", "ep", "V1.0"},
	/* J6M PAC */
	{"0x80", "J6M", "PAC", "", "V1.0"},
	{"0x81", "J6M", "PAC", "", "V1.0"},
	/* J6E SLT */
	{"0x90", "J6E", "SLT", "", "V1.0"},
	/* J6E SIP EMC */
	{"0xA0", "J6E", "SIP_EMC", "", "V1.0"},
	/* Other */
	{"0xC0", "J6E", "Matrix_GALAXY", "rc", "V1.1"},
	{"0xC1", "J6E", "Matrix_GALAXY", "ep", "V1.1"},
	{"0xC2", "J6M", "Matrix_GALAXY", "rc", "V1.1"},
	{"0xC3", "J6M", "Matrix_GALAXY", "ep", "V1.1"},
	{"0xD8", "J6M", "Brandy", "", "V1.0"},
	{"0xDA", "J6M", "Brandy", "", "V2.0"},
	{"0xE8", "J6E", "SIP_Starfish", "", "V1.0"},
	{"0xE9", "J6E", "SIP_Starfish", "", "V2.0"},
	{"0xEA", "J6M", "SIP_Starfish", "", "V2.0"},
	{"0xF0", "J6E", "Galaxy", "", "V1.0"},
	{"0xF1", "J6E", "Galaxy", "", "V1.0"},
	{"0xF2", "J6E", "Galaxy", "", "V1.0"},
	{"0xF3", "J6E", "Galaxy", "", "V1.0"}
};
#endif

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

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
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
#endif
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
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", soc_gen);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t hw_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", hw_name);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", soc_name);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t chip_id_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", chip_id);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t bootdevice_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", bootdevice_name);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t soc_uid_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", soc_uid);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t ddr_type_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", ddr_type);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t ddr_size_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", ddr_size);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t pcie_mode_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", pcie_mode);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}
#endif

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t board_name_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s_%s_%s\n", soc_name, hw_name, version);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t adc_boardid_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", adc_boardid);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}


//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t version_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%s\n", version);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

	return (ssize_t)strlen(buf);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t cmdline_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, 4096, "%s\n", cmdline);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return -1;
	}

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
static DEVICE_ATTR(bootdevice_name, 0660, bootdevice_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(soc_uid, 0660, soc_uid_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(ddr_type, 0660, ddr_type_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(ddr_size, 0660, ddr_size_show, soc_store);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(pcie_mode, 0660, pcie_mode_show, soc_store);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(board_name, 0660, board_name_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(adc_boardid, 0660, adc_boardid_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(hw_version, 0660, version_show, soc_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(cmdline, 0660, cmdline_show, soc_store);

static struct attribute *boardinfo_attributes[] = {
	&dev_attr_soc_gen.attr,
	&dev_attr_hw_name.attr,
	&dev_attr_soc_name.attr,
	&dev_attr_chip_id.attr,
	&dev_attr_bootdevice_name.attr,
	&dev_attr_soc_uid.attr,
	&dev_attr_ddr_type.attr,
	&dev_attr_ddr_size.attr,
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	&dev_attr_pcie_mode.attr,
#endif
	&dev_attr_board_name.attr,
	&dev_attr_adc_boardid.attr,
	&dev_attr_hw_version.attr,
	&dev_attr_cmdline.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct attribute_group boardinfo_group = {
	.attrs = boardinfo_attributes,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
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

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = of_property_read_string(pdev->dev.of_node, "version",
		&version);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}
	ret = of_property_read_string(pdev->dev.of_node, "hw_name",
		&hw_name);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}
	ret = of_property_read_string(pdev->dev.of_node, "soc_name",
		&soc_name);
	if (ret != 0) {
		pr_err("of_property_read_string error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}
#endif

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