#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/string.h>
#include <linux/stat.h>
#include <linux/completion.h>
#include <linux/of_address.h>
#include <linux/kthread.h>
#include <linux/string.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/string.h>

#include "testcase.h"

MODULE_LICENSE("GPL v2");

#define	WT_ENABLE (1)
#define	PERMISS (0600)

static struct kobj_attribute ping_attr;
static struct kobj_attribute param_attr;
static struct kobject *testcase_kobj;

char test_log[MAX_BUF_LEN] = {'\0'};
static int wt_flags = 0;
uint64_t g_RunTime = 5ull;//second
uint64_t g_Period = 10ull;//ms
uint64_t g_Length = 128ull;//bytes

const char usage[] = "echo \"string\" > /sys/kernel/"MODULE_NAME"/ping \
		      cat /sys/kernel/"MODULE_NAME"/ping";
static ssize_t testcase_sysfs_show(struct kobject *kobj, struct kobj_attribute *attr,
				   char *buf)
{
	test_dbg("%s wt_flags:%d\n", __func__, wt_flags);
	if (strcmp(attr->attr.name, ping_attr.attr.name) == 0) {
		memset(buf, '\0', MAX_BUF_LEN);
		if (wt_flags == 0) {
			strcpy(buf, "Please input test case command\n");
		}
		else {
			snprintf(buf, MAX_BUF_LEN, "test case result:\n%s", test_log);
		}
	}

	return strlen(buf) + (ssize_t)1u;
}

static ssize_t testcase_sysfs_store(struct kobject *kobj,
				    struct kobj_attribute *attr, const char *buf,
				    size_t count)
{
	if (buf == NULL) {
		test_err("testcase_sysfs_store buf is NULL\n");

		return -EINVAL;
	}

	if (count <= 0) {
		test_err("testcase_sysfs_store count :%ld\n",count);

		return -EINVAL;
	}
	test_dbg("testcase_sysfs_store input msg is: %s\n",buf);
	if (strcmp(attr->attr.name, ping_attr.attr.name) == 0) {
		memset(test_log, '\0', MAX_BUF_LEN);
		command_handle(buf);
		wt_flags = WT_ENABLE;
	}

	else {
		test_err("%s attr no match\n", __func__);
	}

	return count;
}

static ssize_t testcase_param_show(struct kobject *kobj, struct kobj_attribute *attr,
				   char *buf)
{
	test_dbg("testcase_param_show entry\n");
	if (strcmp(attr->attr.name, param_attr.attr.name) == 0) {
		memset(buf, '\0', MAX_BUF_LEN);
		strcat(buf, "test case param:\n");
		snprintf(buf, MAX_BUF_LEN, "test case param:\n\t--runtime [%llus] --period [%llums] --length [%llubytes]\n",
				g_RunTime, g_Period, g_Length);
	}

	return strlen(buf) + (ssize_t)1u;
}

static ssize_t testcase_param_store(struct kobject *kobj,
				    struct kobj_attribute *attr, const char *buf,
				    size_t count)
{
	char param[MAX_BUF_LEN];
	uint64_t value = 0;

	if (buf == NULL) {
		test_err("testcase_param_store buf is NULL\n");

		return -EINVAL;
	}

	if (count <= 0) {
		test_err("testcase_param_store count :%ld\n",count);

		return -EINVAL;
	}

	test_dbg("testcase_param_store input param is: %s\n",buf);
	if (strcmp(attr->attr.name, param_attr.attr.name) == 0) {
		memset(param, '\0', MAX_BUF_LEN);
		if (sscanf(buf, "%s %llu", param, &value) != 2) {
			test_err("param syntax error\n");
		} else {
			if (!strcmp(param, "--runtime")) {
				g_RunTime = value;
			} else if (!strcmp(param, "--period")) {
				g_Period = value;
			} else if (!strcmp(param, "--length")) {
				g_Length = value;
			} else {
				test_err("unknow param\n");
			}
		}
	} else {
		test_err("%s attr no match\n", __func__);
	}

	return count;
}

static int32_t init_sysfs(void)
{
	int32_t err = 0;
	struct kobj_attribute sping_attr =
		__ATTR(ping, PERMISS, testcase_sysfs_show, testcase_sysfs_store);
	struct kobj_attribute sparam_attr =
		__ATTR(param, PERMISS, testcase_param_show, testcase_param_store);

	ping_attr = sping_attr;
	param_attr = sparam_attr;

	/* create test folder in sys/kernel */
	testcase_kobj = kobject_create_and_add(MODULE_NAME, kernel_kobj);
	if (!testcase_kobj) {
		test_err("test case folder creation failed %d\n", err);

		return -ENOMEM;
	}

	/* create sysfs file for test command */
	err = sysfs_create_file(testcase_kobj, &ping_attr.attr);
	if (err) {
		test_err("sysfs file for ping creation failed %d\n", err);
		kobject_put(testcase_kobj);

		return err;
	}

	/* create sysfs file for test parameter */
	err = sysfs_create_file(testcase_kobj, &param_attr.attr);
	if (err) {
		test_err("sysfs file for param creation failed %d\n", err);
		kobject_put(testcase_kobj);

		return err;
	}

	return 0;
}

static void free_sysfs(void)
{
	kobject_put(testcase_kobj);
}

static int32_t __init testcase_init(void)
{
	int32_t err = 0;

	test_dbg("test case module version "MODULE_VER" init\n");
	err = init_sysfs();
	if (err) {
		test_err("init_sysfs failed: %d\n", err);

		return err;
	}

	return 0;
}

static void __exit testcase_exit(void)
{
	free_sysfs();
	test_dbg("test case module version "MODULE_VER" exit\n");
}

module_init(testcase_init);
module_exit(testcase_exit);
