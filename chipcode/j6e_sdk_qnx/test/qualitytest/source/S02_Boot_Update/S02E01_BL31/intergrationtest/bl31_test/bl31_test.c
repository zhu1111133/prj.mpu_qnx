/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kobject.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/sysfs.h>
#include <linux/arm-smccc.h>
#include <linux/of_address.h>
#include <linux/smp.h>
#include "../include/j6x_ipi.h"

#define HB_SIP_BL31_TEST 0x82000018
#define HB_SIP_BL31_TEST_VERSION 0x00000000
#define HB_SIP_BL31_TEST_CASE_COUNT 0x00000001
#define HB_SIP_BL31_TEST_CASE_GET 0x00000002
#define HB_SIP_BL31_TEST_CASE_INVOKE 0x00000003
#define HB_SIP_BL31_TEST_CURRENT_VERSION (0xdead0000)

#define HB_IPI_MAX_CORES 64
#define HB_IPI_MAX_REGS  128

#define TEST_ON_SPECIFY_CPU 0

static struct kobject *bl31;

struct bl31_test_data {
	uint64_t x2;
	uint64_t x3;
	uint64_t x4;
	uint32_t *ret;
	uint32_t *ret1;
};

struct bl31_test_smp_data {
	uint32_t test_id;
	struct arm_smccc_res *res;
};
/* test case struct: name to id */
struct bl31_test_case {
	char name[256];
	/* unused, just align to data structure in bl31 */
	int (*test_func)(void *btd);
	uint32_t test_case_id;
};

static struct bl31_test_case *bl31_test_cases = NULL;
static uint32_t bl31_test_cases_count;
static uint32_t bl31_test_el1_cases_count = 2;
static uint32_t bl31_test_el3_cases_count;

static int hb_bl31_test_version_check(void)
{
	struct arm_smccc_res res;
	uint32_t bl31_test_version;

	arm_smccc_smc(HB_SIP_BL31_TEST, HB_SIP_BL31_TEST_VERSION, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, &res);

	if (res.a0) {
		pr_err("%s: bl31 test version get failed\n", __func__);
		return -1;
	}

	bl31_test_version = res.a1;

	if (bl31_test_version != HB_SIP_BL31_TEST_CURRENT_VERSION) {
		pr_err("%s: bl31 test version not supported\n", __func__);
		return -1;
	}

	return 0;
}

static uint32_t hb_bl31_test_el3_cases_count(void)
{
	struct arm_smccc_res res;
	uint32_t bl31_test_count;

	arm_smccc_smc(HB_SIP_BL31_TEST, HB_SIP_BL31_TEST_CASE_COUNT, 0x0, 0x0,
		0x0, 0x0, 0x0, 0x0, &res);

	if (res.a0) {
		pr_err("%s: bl31 test count get failed\n", __func__);
		return -1;
	}

	bl31_test_count = res.a1;
	return bl31_test_count;
}

static int hb_bl31_test_el3_case_get(uint32_t idx, struct bl31_test_case *virt_addr)
{
	struct arm_smccc_res res;
	phys_addr_t phys_addr;

	phys_addr = virt_to_phys(virt_addr);
	arm_smccc_smc(HB_SIP_BL31_TEST, HB_SIP_BL31_TEST_CASE_GET, idx, phys_addr,
		0x0, 0x0, 0x0, 0x0, &res);

	if (res.a0) {
		pr_err("%s: bl31 test count get failed\n", __func__);
		return -1;
	}

	return 0;
}

int ramdump_test_handler(void *btdata)
{
	struct arm_smccc_res res;
	arm_smccc_smc(HB_SIP_IPI, HB_SIP_IPI_VERSION, 0x0, 0, 0, 0, 0, 0, &res);
	return 0;
}

static ssize_t bl31_test_show(struct kobject *kobj,
							   struct kobj_attribute *attr, char *buf)
{
	ssize_t count = 0;
	int i = 0;

	for (i = 0; i < bl31_test_cases_count; i++) {
		count += scnprintf(&buf[count], (PAGE_SIZE - count - 2), "%s\n",
				bl31_test_cases[i].name);
		if (count >= PAGE_SIZE)
			break;
	}

	/* Truncate the trailing space */
	if (count)
		count--;

	return count;
}

struct bl31_test_case bl31_test_el1_cases[] = {
	{ "bl31_ramdump_test",               ramdump_test_handler,                   13},
};

#if TEST_ON_SPECIFY_CPU
static int bl31_test_func(void *data) {
	struct bl31_test_smp_data *test_case_smp_data = (struct bl31_test_smp_data*)data;

	arm_smccc_smc(HB_SIP_BL31_TEST, HB_SIP_BL31_TEST_CASE_INVOKE,
						  test_case_smp_data->test_id, 0, 0, 0, 0, 0, test_case_smp_data->res);
	return 0;
}
#endif

static ssize_t bl31_test_store(struct kobject *kobj, struct kobj_attribute *attr,
							   char *buf, size_t count)
{
	struct arm_smccc_res res;
	struct bl31_test_data test_case_data;
#if TEST_ON_SPECIFY_CPU
	struct bl31_test_smp_data test_case_smp_data;
	int cpu = 5;
#endif
	int i = 0;
	int ret0, ret1 = -1;

	for (i = 0; i < bl31_test_cases_count; i++) {
		if (strncasecmp(buf, bl31_test_cases[i].name, count - 1))
			continue;

		pr_info("TEST: %s\n", bl31_test_cases[i].name);

		if (i < bl31_test_el3_cases_count) {
#if TEST_ON_SPECIFY_CPU
				test_case_smp_data.test_id = bl31_test_cases[i].test_case_id;
				test_case_smp_data.res = &res;
				smp_call_on_cpu(cpu, bl31_test_func, (void *)&test_case_smp_data, true);
				ret0 = test_case_smp_data.res->a0;
				ret1 = test_case_smp_data.res->a1;
#else
				arm_smccc_smc(HB_SIP_BL31_TEST, HB_SIP_BL31_TEST_CASE_INVOKE,
						  bl31_test_cases[i].test_case_id, 0, 0, 0, 0, 0, &res);
				ret0 = res.a0;
				ret1 = res.a1;
#endif
		} else {
			ret0 = bl31_test_cases[i].test_func(&test_case_data);
			ret1 = 0;
		}
		pr_info("TEST: %s %s with status %d, ret %d\n",
			bl31_test_cases[i].name, ret0 ? "failed": "success", ret0, ret1);
	}

	return count;
}

static struct kobj_attribute bl31_test_attribute =
	__ATTR(bl31_test, 0660, bl31_test_show, (void *)bl31_test_store);

static int __init bl31_init(void)
{
	int error = 0;
	int ret;
	uint32_t idx;

	pr_info("bl31: initialised\n");

	ret = hb_bl31_test_version_check();

	if (ret)
		return ret;

	bl31_test_el3_cases_count = hb_bl31_test_el3_cases_count();
	bl31_test_cases_count = bl31_test_el3_cases_count + bl31_test_el1_cases_count;
	bl31_test_cases = kzalloc(bl31_test_cases_count * sizeof(bl31_test_cases[0]), GFP_KERNEL);

	for (idx = 0; idx < bl31_test_el3_cases_count; ++idx) {
		ret = hb_bl31_test_el3_case_get(idx, bl31_test_cases + idx);
		if (ret) {
			pr_err("%s: bl31 test case %u get failed\n", __func__, idx);
			return ret;
		}
	}

	memcpy(bl31_test_cases + bl31_test_el3_cases_count,
		   bl31_test_el1_cases, sizeof(bl31_test_el1_cases));

	bl31 = kobject_create_and_add("bl31", kernel_kobj);
	if (!bl31)
		return -ENOMEM;

	error = sysfs_create_file(bl31, &bl31_test_attribute.attr);
	if (error) {
		pr_info("failed to create the bl31_test file "
				"in /sys/kernel/bl31\n");
	}

	return error;
}

static void __exit bl31_exit(void)
{
	pr_info("bl31: Exit success\n");
	kobject_put(bl31);
}

module_init(bl31_init);
module_exit(bl31_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Lianghong Liu <lianghong01.liu@horizon.cc>");
