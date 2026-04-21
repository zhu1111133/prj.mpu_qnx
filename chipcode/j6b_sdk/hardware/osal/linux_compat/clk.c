#include <stdlib.h>
#include <string.h>

#include "clk.h"
#include "hb_hwctrl_ioctl.h"
#include "osal_debug.h"
#include "types.h"
#include "osal.h"
#include "types.h"

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct clk {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd;
	int32_t clk_id;
	int32_t enable_count;
};

struct clk *of_clk_get(struct device_node *device_node,const char *id)
{
	int ret;
	int32_t fd, index = 0;
	struct of_phandle_args args;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct clk *clk;
	const char *name;

	if (device_node == NULL || id == NULL) {
		osal_pr_err("%s, device_node or clk_name is NULL %s\n", __func__, SCMI_MB_DEV);
		return  NULL;
	}

	index = of_property_match_string(device_node, "clock-names", id);
	if (index == -EILSEQ)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(index);
	if (index < 0)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOENT);

	ret = of_parse_phandle_with_args(device_node, "clocks", "#clock-cells", index, &args);
	if (ret)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(ret);

	name = of_node_full_name(args.np);
	/* similar to reset, we simply compare clk node's name */
	if (strncmp(name, "scmi_clk", strlen("scmi_clk")) == 0) {
		fd = open(SCMI_MB_DEV, O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, SCMI_MB_DEV);
			return NULL;
		}
	} else if (strncmp(name, "protocol@14", strlen("protocol@14")) == 0) {
		fd = open(SCMI_SMC_DEV, O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, SCMI_SMC_DEV);
			return NULL;
		}
	} else {
		osal_pr_err("%s, invalid node name %s\n", __func__, name);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	clk = osal_calloc(1, sizeof(struct clk));
	if (clk == NULL) {
		close(fd);
		osal_pr_err("%s, failed to alloc mem\n", __func__);
		return NULL;
	}

	clk->fd = fd;
	clk->clk_id = (int32_t)args.args[0];
	clk->enable_count = 0;
	osal_pr_debug("%s, clk fd %d, clk_id %d, clk name %s\n",
	__func__, clk->fd, clk->clk_id, (id != NULL) ? id : "no-name");

	return clk;
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
struct clk *devm_clk_get(struct device *dev, const char *id)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	struct device_node *node = NULL;

	if (dev == NULL) {
		osal_pr_err("%s, dev is NULL\n", __func__);
		return NULL;
	}

	node = dev->of_node;
	if (node == NULL) {
		osal_pr_err("%s, node is NULL\n", __func__);
		return NULL;
	}

	return of_clk_get(node,id);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct clk *devm_clk_get_optional(struct device *dev, const char *id)
{
	return devm_clk_get(dev, id);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void devm_clk_release(struct device *dev, void *res)
{
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(res);
	res = NULL;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int clk_prepare_enable(struct clk *clk)
{
	int ret = 0;
	struct hb_hwctrl_clk_setting clk_setting;

	if (clk == NULL)
		return 0;

	if (IS_ERR(clk))
		return -EINVAL;

	if (clk->enable_count == 0) {
		clk_setting.id = (uint32_t)clk->clk_id;
		clk_setting.cmd = HB_HWCTRL_CLK_CMD_ENABLE;

		ret =  devctl(clk->fd, HB_HWCTRL_CLOCK_CFG,
				&clk_setting, sizeof(clk_setting), NULL);
		if (ret) {
			osal_pr_err("%s ioctrl failed, ret %d\n", __func__, ret);
			return ret;
		}
	}

	clk->enable_count++;
	return ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int clk_disable_unprepare(struct clk *clk)
{
	struct hb_hwctrl_clk_setting clk_setting;

	if (clk == NULL)
		return 0;

	if (IS_ERR(clk))
		return -EINVAL;

	if (clk->enable_count == 0) {
		osal_pr_warn("clk %d already disabled\n", clk->clk_id);
		return 0;
	}

	if (--clk->enable_count > 0)
		return 0;

	clk_setting.id = (uint32_t)clk->clk_id;
	clk_setting.cmd = HB_HWCTRL_CLK_CMD_DISABLE;

	return devctl(clk->fd, HB_HWCTRL_CLOCK_CFG,
			&clk_setting, sizeof(clk_setting), NULL);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void clk_unprepare(struct clk *clk)
{
	clk_disable_unprepare(clk);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
unsigned long clk_get_rate(struct clk *clk)
{
	int ret;
	struct hb_hwctrl_clk_setting clk_setting;

	if (clk == NULL)
		return 0;

	clk_setting.id = (uint32_t)clk->clk_id;
	clk_setting.cmd = HB_HWCTRL_CLK_CMD_GET_RATE;
	ret = devctl(clk->fd, HB_HWCTRL_CLOCK_CFG,
		&clk_setting, sizeof(clk_setting), NULL);
	if (ret) {
		printf("%s, fail to devctl, ret %d\n", __func__, ret);
		return 0;
	}

	return clk_setting.rate;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int clk_set_rate(struct clk *clk, unsigned long rate)
{
	struct hb_hwctrl_clk_setting clk_setting;

	if (clk == NULL)
		return 0;

	clk_setting.id = (uint32_t)clk->clk_id;
	clk_setting.rate = rate;
	clk_setting.cmd = HB_HWCTRL_CLK_CMD_SET_RATE;
	return devctl(clk->fd, HB_HWCTRL_CLOCK_CFG,
		&clk_setting, sizeof(clk_setting), NULL);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
long clk_round_rate(struct clk *clk, unsigned long rate)
{
	int ret;
	struct hb_hwctrl_clk_setting clk_setting;

	if (clk == NULL)
		return 0;

	clk_setting.id = (uint32_t)clk->clk_id;
	clk_setting.rate = rate;
	clk_setting.cmd = HB_HWCTRL_CLK_CMD_ROUND_RATE;
	ret = devctl(clk->fd, HB_HWCTRL_CLOCK_CFG,
		&clk_setting, sizeof(clk_setting), NULL);
	if (ret) {
		printf("%s, fail to devctl, ret %d\n", __func__, ret);
		return 0;
	}

	return (long)clk_setting.rate;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
bool __clk_is_enabled(struct clk *clk)
{
	if (clk == NULL)
		return false;

	return ((clk->enable_count != 0) ? true : false);
}