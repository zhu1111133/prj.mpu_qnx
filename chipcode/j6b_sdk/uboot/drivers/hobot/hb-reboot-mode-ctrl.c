
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <command.h>
#include <dm/device_compat.h>
#include <dm/device-internal.h>
#include <dm/devres.h>
#include <linux/compat.h>
#include <linux/arm-smccc.h>

#include <dt-bindings/hobot/hb_reboot_mode.h>
#include <hobot/hb_reboot_mode_ctrl.h>


struct reboot_mode_info {
	const char *mode_name;
	uint32_t mode_id;
};

struct hb_reboot_mode_data {
	uint8_t count;
	uint32_t fid;
	uint32_t g_cmd;
	uint32_t s_cmd;
	uint32_t v_cmd;
	struct reboot_mode_info *modes;
};

static struct hb_reboot_mode_data *hb_rm_data;

static int32_t hb_reboot_mode_name2id(char *mode_name, uint32_t *mode_id)
{
	int32_t idx;

	for(idx = 0; idx < hb_rm_data->count; idx ++) {
		if (!strcmp(hb_rm_data->modes[idx].mode_name,
			mode_name)) {
				*mode_id = hb_rm_data->modes[idx].mode_id;
				return 0;
		}
	}

	return -ENXIO;
}

static int32_t hb_reboot_mode_id2name(char *mode_name, uint32_t mode_id)
{
	int32_t idx;

	for(idx = 0; idx < hb_rm_data->count; idx ++) {
		if (hb_rm_data->modes[idx].mode_id == mode_id) {
				strlcpy(mode_name, hb_rm_data->modes[idx].mode_name,
					strlen(hb_rm_data->modes[idx].mode_name) + 1);
				return 0;
		}
	}

	return -ENXIO;
}

int32_t hb_reboot_mode_get(char *mode_name)
{
	struct arm_smccc_res res;
	int32_t ret;
	uint32_t mode_id;

	if (hb_rm_data == NULL) {
		pr_err("please init reboot mode drv\n");
		return -1;
	}

	arm_smccc_smc(hb_rm_data->fid, hb_rm_data->g_cmd,
			0, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);

	mode_id = le32_to_cpu(res.a1);

	ret = hb_reboot_mode_id2name(mode_name, mode_id);
	if (ret) {
		pr_err("%d not match any reboot name\n", mode_id);
		return ret;
	}

	debug("%s get mode_id:%d mode_name:%s\n", __func__, mode_id, mode_name);

	return 0;
}

int32_t hb_reboot_mode_set(char *mode_name)
{
	struct arm_smccc_res res;
	int32_t ret;
	uint32_t mode_id;

	if (hb_rm_data == NULL) {
		pr_err("please init reboot mode drv\n");
		return -1;
	}

	if (mode_name) {
		ret = hb_reboot_mode_name2id(mode_name, &mode_id);
		if (ret) {
			pr_err("%s not match any reboot mode, use normal mode\n",
				mode_name);
			mode_id = BOOT_NORMAL;
		}
	} else {
		mode_id = BOOT_NORMAL;
	}

	debug("%s set mode_id:%d mode_name:%s\n", __func__, mode_id,
		mode_name ? mode_name : "normal");

	arm_smccc_smc(hb_rm_data->fid, hb_rm_data->s_cmd,
			mode_id, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);

	return 0;
}

static int32_t hb_reboot_mode_version_get(uint32_t *version)
{
	struct arm_smccc_res res;

	arm_smccc_smc(hb_rm_data->fid, hb_rm_data->v_cmd,
			0, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
	*version = le32_to_cpu(res.a1);

	return 0;
}

static int32_t hb_reboot_mode_init_cmd_prop(struct udevice *dev)
{
	int32_t ret;
	uint32_t version;
	ofnode node = dev->node_;

#define GET_OFNODE_U32(node, name, index, dst)					\
	do {								\
		ret = ofnode_read_u32_index(node, name, index, dst);			\
		if (ret) {						\
			pr_err("%s: failed to get " name "\n", __func__); \
			return ret;					\
		}							\
	} while(0)

	GET_OFNODE_U32(node, "fid", 0, &hb_rm_data->fid);
	GET_OFNODE_U32(node, "g_cmd", 0, &hb_rm_data->g_cmd);
	GET_OFNODE_U32(node, "s_cmd", 0, &hb_rm_data->s_cmd);
	GET_OFNODE_U32(node, "v_cmd", 0, &hb_rm_data->v_cmd);

	ret = hb_reboot_mode_version_get(&version);
	if (ret) {
		dev_err(dev, "%s: failed to get version\n", __func__);
		return ret;
	}
	debug("hb-reboot-mode version: 0x%x\n", version);

	if (REBOOT_MODE_VERSION_MATCH(REBOOT_MODE_MAJOR_VERSION(version),
		REBOOT_MODE_MINOR_VERSION(version)) == 0) {
		printf("reboot mode version is not matched, device version:"
			"%d.%d.%d, driver version:%d.%d.%d\n",
			REBOOT_MODE_MAJOR_VERSION(version), REBOOT_MODE_MINOR_VERSION(version),
			REBOOT_MODE_PATCH_VERSION(version),
			REBOOT_MODE_VER_MAJOR, REBOOT_MODE_VER_MINOR,
			REBOOT_MODE_VER_PATCH);
		return -1;
	}

	return 0;
}

static int32_t hb_reboot_mode_init_mode_prop(struct udevice *dev)
{
	const char *mode_prefix = "mode-";
	const int32_t mode_prefix_len = strlen(mode_prefix);
	struct ofprop property;
	const uint32_t *propvalue;
	const char *propname;
	struct reboot_mode_info *next;

	dev_for_each_property(property, dev) {
		propvalue = dev_read_prop_by_prop(&property, &propname, NULL);
		if (!propvalue) {
			dev_err(dev, "Could not get the value for property %s\n",
				propname);
			return -EINVAL;
		}

		if (!strncmp(propname, mode_prefix, mode_prefix_len))
			hb_rm_data->count++;
	}

	hb_rm_data->modes = devm_kcalloc(dev, hb_rm_data->count,
					sizeof(struct reboot_mode_info), 0);
	if (!hb_rm_data->modes) {
		dev_err(dev, "devm_kcalloc failed\n");
		return -ENOMEM;
	}

	next = hb_rm_data->modes;

	dev_for_each_property(property, dev) {
		propvalue = dev_read_prop_by_prop(&property, &propname, NULL);
		if (!propvalue) {
			dev_err(dev, "Could not get the value for property %s\n",
				propname);
			return -EINVAL;
		}

		if (!strncmp(propname, mode_prefix, mode_prefix_len)) {
			next->mode_name = propname + mode_prefix_len;
			next->mode_id = fdt32_to_cpu(*propvalue);
			debug("%s modename:%s modeid:0x%x\n", __func__,
				next->mode_name, next->mode_id);

			next++;
		}
	}

	return 0;
}

static int32_t hb_reboot_mode_bind(struct udevice *dev)
{
	int32_t ret;

	hb_rm_data = devm_kcalloc(dev, 1, sizeof(struct hb_reboot_mode_data), 0);
	if (!hb_rm_data) {
		dev_err(dev, "devm_kcalloc failed\n");
		return -ENOMEM;
	}

	ret = hb_reboot_mode_init_mode_prop(dev);
	if (ret) {
		dev_err(dev, "%s get mode prop failed\n", __func__);
		return ret;
	}

	ret = hb_reboot_mode_init_cmd_prop(dev);
	if (ret) {
		dev_err(dev, "%s init cmd prop failed\n", __func__);
		return ret;
	}

	return 0;
}

static int32_t hb_reboot_mode_unbind(struct udevice *dev)
{
	return 0;
}

#if CONFIG_IS_ENABLED(OF_CONTROL)
static const struct udevice_id reboot_mode_ids[] = {
	{ .compatible = "hb,syscon-reboot-mode", 0 },
	{ .compatible = "j6x,syscon-reboot-mode", 0 },
	{ }
};
#endif

U_BOOT_DRIVER(hb_reboot_mode) = {
	.name = "hb-reboot-mode",
	.id = UCLASS_REBOOT_MODE,
	.bind = hb_reboot_mode_bind,
	.unbind = hb_reboot_mode_unbind,
#if CONFIG_IS_ENABLED(OF_CONTROL)
	.of_match = reboot_mode_ids,
#endif
};

static int32_t do_cmd_reboot_mode_set(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	char *mode_name;

	mode_name = argv[1];
	ret = hb_reboot_mode_set(mode_name);
	if (ret) {
		pr_err("## Error: get reboot mode failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	printf("set reboot mode %s success\n", mode_name);

	return CMD_RET_SUCCESS;
}

static int32_t do_cmd_reboot_mode_get(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	char mode_name[20];
	int32_t ret;

	ret = hb_reboot_mode_get(mode_name);
	if (ret) {
		pr_err("## Error: get reboot mode failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	printf("get reboot mode:%s\n", mode_name);

	return CMD_RET_SUCCESS;
}

static struct cmd_tbl cmdtbl_reboot_mode_test[] = {
	U_BOOT_CMD_MKENT(get, 1, 1, do_cmd_reboot_mode_get, "", ""),
	U_BOOT_CMD_MKENT(set, 2, 2, do_cmd_reboot_mode_set, "", ""),
};

static int32_t do_cmd_reboot_mode_test(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	struct cmd_tbl *ct;

	if (argc < 2)
		return CMD_RET_USAGE;

	ct = find_cmd_tbl(argv[1], cmdtbl_reboot_mode_test, ARRAY_SIZE(cmdtbl_reboot_mode_test));
	argc --;
	argv ++;

	if (ct == NULL || argc > ct->maxargs)
		return CMD_RET_USAGE;

	return ct->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD(
	reboot_mode_test, 3, 0, do_cmd_reboot_mode_test,
	"reboot_mode utility commands",
	"reboot_mode_test \n"
	" Example usage:\n"
	" reboot_mode_test get - show reboot mode\n"
	" reboot_mode_test set <mode> - set reboot mode\n"
	);
