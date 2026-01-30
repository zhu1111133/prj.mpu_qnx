
// #define DEBUG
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

#include <dt-bindings/hobot/hb_scmi_control.h>

struct hb_scmi_vairable_data {
	uint32_t fid;
	uint32_t g_cmd;
	uint32_t s_cmd;
	uint32_t v_cmd;
};

static int32_t hb_scmi_vairable_version_get(
	struct hb_scmi_vairable_data *plat, uint32_t *version)
{
	struct arm_smccc_res res;

	arm_smccc_smc(plat->fid, plat->v_cmd,
			0, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0)
		printf("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
	*version = le32_to_cpu(res.a1);

	return (int32_t) res.a0;
}

static int hb_scmi_control_probe(struct udevice *dev)
{
	uint32_t version;
	int32_t ret;
	struct hb_scmi_vairable_data *plat = dev_get_plat(dev);

	ret = hb_scmi_vairable_version_get(plat, &version);
	if (ret) {
		dev_err(dev, "%s: failed to get version\n", __func__);
		return ret;
	}
	debug("hb-scmi-control version: 0x%x\n", version);

	if (SCMI_CONTROL_VERSION_MATCH(SCMI_CONTROL_MAJOR_VERSION(version),
					SCMI_CONTROL_MINOR_VERSION(version)) == 0) {
		printf("scmi control version is not matched, device version:"
			"%d.%d.%d, driver version:%d.%d.%d\n",
			SCMI_CONTROL_MAJOR_VERSION(version), SCMI_CONTROL_MINOR_VERSION(version),
			SCMI_CONTROL_PATCH_VERSION(version),
			SCMI_CONTROL_VER_MAJOR, SCMI_CONTROL_VER_MINOR,
			SCMI_CONTROL_VER_PATCH);
		return -1;
	}

	return 0;
}

static int32_t hb_scmi_control_of_to_plat(struct udevice *dev)
{
	struct hb_scmi_vairable_data *plat = dev_get_plat(dev);
	int32_t ret;

#define GET_OFNODE_U32(_name, dst)					\
	do {								\
		ret = dev_read_u32(dev, _name, dst);			\
		if (ret) {						\
			dev_err(dev, "%s: failed to get prop: %s\n",	\
				__func__, _name);			\
			return ret;					\
		}							\
	} while(0)

	GET_OFNODE_U32("fid", &plat->fid);
	GET_OFNODE_U32("g_cmd", &plat->g_cmd);
	GET_OFNODE_U32("s_cmd", &plat->s_cmd);
	GET_OFNODE_U32("v_cmd", &plat->v_cmd);

	return 0;
}

static const struct udevice_id scmi_control_ids[] = {
	{ .compatible = "hb,scmi-control", 0 },
	{ .compatible = "j6x,scmi-control", 0 },
	{ }
};

U_BOOT_DRIVER(hb_scmi_control) = {
	.name = "hb-scmi-control",
	.id = UCLASS_MISC,
	.of_match = scmi_control_ids,
	.of_to_plat = hb_scmi_control_of_to_plat,
	.plat_auto	= sizeof(struct hb_scmi_vairable_data),
	.probe = hb_scmi_control_probe,
};

static int32_t hb_scmi_vairable_get(char *variable, uint32_t *value)
{
	struct arm_smccc_res res;
	phys_addr_t addr;
	struct udevice *dev;
	struct hb_scmi_vairable_data *plat;
	int ret;

	ret = uclass_get_device_by_driver(UCLASS_MISC,
				DM_DRIVER_GET(hb_scmi_control), &dev);
	if (ret) {
		printf("%s: no scmi control device found\n", __func__);
		return -ENODEV;
	}

	plat = dev_get_plat(dev);
	if (!plat)
		return -ENODEV;

	debug("%s read %s\n", __func__, variable);
	addr = virt_to_phys(variable);

	arm_smccc_smc(plat->fid, plat->g_cmd,
			addr, 0, 0, 0, 0, 0, &res);

	if (res.a0 != 0) {
		printf("%s: return failed with status: %d\n",
			__func__, (int32_t)res.a0);
		return (int32_t) res.a0;
	}

	*value = le32_to_cpu(res.a1);

	debug("%s read %s got %d\n", __func__, variable, *value);

	return 0;
}

static int32_t hb_scmi_vairable_set(char *variable, uint32_t value)
{
	struct arm_smccc_res res;
	phys_addr_t addr;
	struct udevice *dev;
	struct hb_scmi_vairable_data *plat;
	int ret;

	ret = uclass_get_device_by_driver(UCLASS_MISC,
					DM_DRIVER_GET(hb_scmi_control), &dev);
	if (ret) {
		printf("%s: no scmi control device found\n", __func__);
		return -ENODEV;
	}

	plat = dev_get_plat(dev);
	if (!plat)
		return -ENODEV;

	debug("%s set %s to %d\n", __func__, variable, value);

        addr = virt_to_phys(variable);


	arm_smccc_smc(plat->fid, plat->s_cmd,
			addr, value, 0, 0, 0, 0, &res);

	if (res.a0 != 0) {
		printf("%s: return failed with status: %d\n",
			__func__, (int32_t)res.a0);
		return (int32_t) res.a0;
	}

	return 0;
}

static int32_t do_cmd_scmi_vairable_set(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	uint32_t value;

	if (argc < 3)
		return CMD_RET_USAGE;

	value = simple_strtoul(argv[2], NULL, 16);
	ret = hb_scmi_vairable_set(argv[1], value);
	if (ret) {
		pr_err("## Error: set scmi variable %s failed with %d\n",
			argv[1], ret);
		return CMD_RET_FAILURE;
	}

	printf("set %s to %d (0x%08x) success\n", argv[1], value, value);

	return CMD_RET_SUCCESS;
}

static int32_t do_cmd_scmi_vairable_get(
	struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	uint32_t value;
	int32_t ret;

        if (argc < 2)
		return CMD_RET_USAGE;

	ret = hb_scmi_vairable_get(argv[1], &value);
	if (ret) {
		pr_err("## Error: get scmi variable failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	printf("%s: %d (0x%08x)\n", argv[1], value, value);

	return CMD_RET_SUCCESS;
}

static struct cmd_tbl cmdtbl_hb_scmi_control[] = {
	U_BOOT_CMD_MKENT(get, 2, 1, do_cmd_scmi_vairable_get, "", ""),
	U_BOOT_CMD_MKENT(set, 3, 1, do_cmd_scmi_vairable_set, "", ""),
};

static int32_t do_cmd_hb_scmi_control(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	struct cmd_tbl *ct;

	ct = find_cmd_tbl(argv[1], cmdtbl_hb_scmi_control, ARRAY_SIZE(cmdtbl_hb_scmi_control));
	argc --;
	argv ++;

	if (ct == NULL || argc > ct->maxargs)
		return CMD_RET_USAGE;

	return ct->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD(hb_scmi_control, 4, 1, do_cmd_hb_scmi_control,
	"hobot scmi utility commands",
	"hb_scmi_control \n"
	" Example usage:\n"
	" hb_scmi_control set <variable> <value>\n"
	" hb_scmi_control get <variable>\n"
	"   variable:\n"
	"     gate_en"
	);
