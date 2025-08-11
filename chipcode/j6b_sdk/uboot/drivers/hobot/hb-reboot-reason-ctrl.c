
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <command.h>
#include <dm/device_compat.h>
#include <dm/device-internal.h>
#include <dm/devres.h>
#include <linux/compat.h>
#include <linux/arm-smccc.h>
#include <asm/io.h>

#include <dt-bindings/hobot/hb_reboot_reason.h>
#include <hobot/hb_reboot_reason_ctrl.h>

struct hb_reboot_reason_data {
	uint32_t fid;
	uint32_t g_cmd;
	uint32_t s_cmd;
	uint32_t v_cmd;
	uint32_t reboot_magic;
	uint32_t panic_magic;
};

static struct hb_reboot_reason_data *hb_rr_data;

int32_t hb_reboot_reason_get(uint32_t *reason, uint64_t *timestamp, uint8_t *reason_name)
{
	struct arm_smccc_res res;
	phys_addr_t addr;

	if (hb_rr_data == NULL) {
		pr_err("please init reboot reason drv\n");
		return -1;
	}

	addr = virt_to_phys(reason_name);

	arm_smccc_smc(hb_rr_data->fid, hb_rr_data->g_cmd,
			addr, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);

	*reason = le32_to_cpu(res.a1);
	*timestamp = le64_to_cpu(res.a2);

	debug("%s get timestamp:%lld reason:0x%x name:%s\n", __func__,
		*timestamp, *reason, reason_name);

	return 0;
}

int32_t hb_reboot_reason_set(enum hb_reboot_reason_setsel reason_id)
{
	struct arm_smccc_res res;
	uint32_t magic;

	debug("%s set reason_id:%d\n", __func__, reason_id);

	if (hb_rr_data == NULL) {
		pr_err("please init reboot reason drv\n");
		return -1;
	}

	switch (reason_id) {
		case HB_REBOOT_REASON_NORMAL:
			magic = hb_rr_data->reboot_magic;
			break;
		case HB_REBOOT_REASON_PANIC:
			magic = hb_rr_data->panic_magic;
			break;
		default:
			pr_err("%s not support %d reason\n", __func__, reason_id);
			return -EINVAL;
	}

	arm_smccc_smc(hb_rr_data->fid, hb_rr_data->s_cmd,
			magic, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n",
			__func__, (int32_t)res.a0);

	return 0;
}

static int32_t hb_reboot_reason_version_get(uint32_t *version)
{
	struct arm_smccc_res res;

	arm_smccc_smc(hb_rr_data->fid, hb_rr_data->v_cmd,
			0, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		panic("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
	*version = le32_to_cpu(res.a1);

	return 0;
}

static int32_t hb_reboot_reason_init_cmd_prop(struct udevice *dev)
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

	GET_OFNODE_U32(node, "fid", 0, &hb_rr_data->fid);
	GET_OFNODE_U32(node, "g_cmd", 0, &hb_rr_data->g_cmd);
	GET_OFNODE_U32(node, "s_cmd", 0, &hb_rr_data->s_cmd);
	GET_OFNODE_U32(node, "v_cmd", 0, &hb_rr_data->v_cmd);
	GET_OFNODE_U32(node, "reboot_magic", 0, &hb_rr_data->reboot_magic);
	GET_OFNODE_U32(node, "panic_magic", 0, &hb_rr_data->panic_magic);

	ret = hb_reboot_reason_version_get(&version);
	if (ret) {
		dev_err(dev, "%s: failed to get version\n", __func__);
		return ret;
	}
	debug("hb-reboot-reason version: 0x%x\n", version);

	if (REBOOT_REASON_VERSION_MATCH(REBOOT_REASON_MAJOR_VERSION(version),
		REBOOT_REASON_MINOR_VERSION(version)) == 0) {
		printf("reboot reason version is not matched, device version:"
			"%d.%d.%d, driver version:%d.%d.%d\n",
			REBOOT_REASON_MAJOR_VERSION(version), REBOOT_REASON_MINOR_VERSION(version),
			REBOOT_REASON_PATCH_VERSION(version),
			REBOOT_REASON_VER_MAJOR, REBOOT_REASON_VER_MINOR,
			REBOOT_REASON_VER_PATCH);
		return -1;
	}

	return 0;
}

static int32_t hb_reboot_reason_bind(struct udevice *dev)
{
	int32_t ret;

	hb_rr_data = devm_kcalloc(dev, 1, sizeof(struct hb_reboot_reason_data), 0);
	if (!hb_rr_data) {
		dev_err(dev, "devm_kcalloc failed\n");
		return -ENOMEM;
	}

	ret = hb_reboot_reason_init_cmd_prop(dev);
	if (ret) {
		dev_err(dev, "%s init cmd prop failed\n", __func__);
		return ret;
	}

	return 0;
}

static int32_t hb_reboot_reason_unbind(struct udevice *dev)
{
	return 0;
}

#if CONFIG_IS_ENABLED(OF_CONTROL)
static const struct udevice_id reboot_reason_ids[] = {
	{ .compatible = "hb,syscon-reboot-reason", 0 },
	{ .compatible = "j6x,syscon-reboot-reason", 0 },
	{ }
};
#endif

U_BOOT_DRIVER(hb_reboot_reason) = {
	.name = "hb-reboot-reason",
	.id = UCLASS_REBOOT_MODE,
	.bind = hb_reboot_reason_bind,
	.unbind = hb_reboot_reason_unbind,
#if CONFIG_IS_ENABLED(OF_CONTROL)
	.of_match = reboot_reason_ids,
#endif
};

static int32_t do_cmd_reboot_reason_set(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	uint32_t reason;

	if (argc < 2)
		return CMD_RET_USAGE;

	reason = simple_strtoul(argv[1], NULL, 10);
	ret = hb_reboot_reason_set(reason);
	if (ret) {
		pr_err("## Error: get reboot reason failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	printf("set reboot reason %d success\n", reason);

	return CMD_RET_SUCCESS;
}

static int32_t do_cmd_reboot_reason_get(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	uint32_t reason;
	int32_t ret;
	uint64_t timestamp;
	uint8_t reason_name[16];

	ret = hb_reboot_reason_get(&reason, &timestamp, reason_name);
	if (ret) {
		pr_err("## Error: get reboot reason failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	printf("get timestamp:%lld reason:0x%x name:%s\n",
		timestamp, reason, reason_name);

	return CMD_RET_SUCCESS;
}

static struct cmd_tbl cmdtbl_reboot_reason_test[] = {
	U_BOOT_CMD_MKENT(get, 1, 1, do_cmd_reboot_reason_get, "", ""),
	U_BOOT_CMD_MKENT(set, 2, 2, do_cmd_reboot_reason_set, "", ""),
};

static int32_t do_cmd_reboot_reason_test(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	struct cmd_tbl *ct;

	if (argc < 2)
		return CMD_RET_USAGE;

	ct = find_cmd_tbl(argv[1], cmdtbl_reboot_reason_test, ARRAY_SIZE(cmdtbl_reboot_reason_test));
	argc --;
	argv ++;

	if (ct == NULL || argc > ct->maxargs)
		return CMD_RET_USAGE;

	return ct->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD(
	reboot_reason_test, 3, 0, do_cmd_reboot_reason_test,
	"reboot_reason utility commands",
	"reboot_reason_test \n"
	" Example usage:\n"
	" reboot_reason_test get - show reboot reason\n"
	" reboot_reason_test set <reason> - set reboot reason\n"
	" <reason> - 0:HB_REBOOT_REASON_NORMAL 1:HB_REBOOT_REASON_PANIC\n"
	);
