#include "reset.h"
#include "hb_hwctrl_ioctl.h"
#include "osal_debug.h"
#include "types.h"

struct reset_control {
	int32_t id;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd;
};

struct reset_control *
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
__must_check __devm_reset_control_get(struct device *dev, const char *id, int index,
                        bool shared, bool optional, bool acquired)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd;
	const char *name;
	struct of_phandle_args args;
	struct reset_control *rstc;
	struct device_node *node;
	int ret;

	if (dev == NULL) {
		osal_pr_err("%s, dev is NULL\n", __func__);
		return NULL;
	}

	node = dev->of_node;
	if (node == NULL) {
		osal_pr_err("%s, node is NULL\n", __func__);
		return NULL;
	}

	if (id != NULL) {
		index = of_property_match_string(node,
		"reset-names", id);
		if (index == -EILSEQ)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return ERR_PTR(index);
		if (index < 0)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return optional ? NULL : ERR_PTR(-ENOENT);
	}

	ret = of_parse_phandle_with_args(node, "resets", "#reset-cells",
	index, &args);
	if (ret == -EINVAL)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(ret);
	if (ret)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return optional ? NULL : ERR_PTR(ret);

	name = of_node_full_name(args.np);
	/* On linux, compare args.np with reset_controller_list's of_node,
	* but on QNX, we simply compare these names */
	if (strncmp(name, "scmi_reset", strlen("scmi_reset")) == 0) {
		fd = open(SCMI_MB_DEV, O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, SCMI_MB_DEV);
			return NULL;
		}
	} else if (strncmp(name, "protocol@16", strlen("protocol@16")) == 0) {
		fd = open(SCMI_SMC_DEV, O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, SCMI_SMC_DEV);
			return NULL;
		}
	} else if (strncmp(name, "j6x_reset_f", strlen("j6x_reset_f")) == 0) {
		fd = open(RESET_DEV, O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, RESET_DEV);
			return NULL;
		}
	} else {
		osal_pr_err("%s, invalid node name %s\n", __func__, name);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	rstc = osal_calloc(1, sizeof(struct reset_control));
	if (rstc == NULL) {
		close(fd);
		osal_pr_err("%s, failed to alloc mem\n", __func__);
		return NULL;
	}

	rstc->fd = fd;
	rstc->id = (int32_t)args.args[0];
	osal_pr_debug("%s, reset fd %d, reset_id %d, reset name %s\n",
				__func__, rstc->fd, rstc->id, (id != NULL) ? id : "no-name");

	return rstc;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int reset_control_reset(struct reset_control *rstc)
{
	struct hb_hwctrl_reset_setting rst_setting;

	if (rstc == NULL)
		return 0;

	if (IS_ERR(rstc))
		return -EINVAL;

	rst_setting.id = (uint32_t)rstc->id;
	rst_setting.cmd = HB_HWCTRL_RESET_CMD_RESET;

	return devctl(rstc->fd, HB_HWCTRL_RESET_CFG,
			&rst_setting, sizeof(rst_setting), NULL);
}

int reset_control_assert(struct reset_control *rstc)
{
	struct hb_hwctrl_reset_setting rst_setting;

	if (rstc == NULL)
		return 0;

	if (IS_ERR(rstc))
		return -EINVAL;

	rst_setting.id = (uint32_t)rstc->id;
	rst_setting.cmd = HB_HWCTRL_RESET_CMD_ASSERT;

	return devctl(rstc->fd, HB_HWCTRL_RESET_CFG,
		&rst_setting, sizeof(rst_setting), NULL);
}

int reset_control_deassert(struct reset_control *rstc)
{
	struct hb_hwctrl_reset_setting rst_setting;

	if (rstc == NULL)
		return 0;

	if (IS_ERR(rstc))
		return -EINVAL;

	rst_setting.id = (uint32_t)rstc->id;
	rst_setting.cmd = HB_HWCTRL_RESET_CMD_DEASSERT;

	return devctl(rstc->fd, HB_HWCTRL_RESET_CFG,
			&rst_setting, sizeof(rst_setting), NULL);
}

void reset_control_put(struct device *dev, struct reset_control *rstc)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(rstc);
}