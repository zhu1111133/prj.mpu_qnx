#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <regmap.h>

#include "osal.h"
#include "osal_time.h"
#include "reset_driver.h"
#include "hb_pd_reset_notify.h"

#define MAX_ERRNO	4095
#define IS_ERR(x) ((unsigned long)(void *)(x) >= (unsigned long)-MAX_ERRNO)

#define RST_ASSERT_EVENT 1
#define RST_DEASSERT_EVENT 0

#define J6X_IDLE_TIMEOUT (1000)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
static int32_t j6x_update_reg(struct regmap *map, uint32_t reg, uint32_t mask,
			      uint32_t val)
{
	/* pr_debug("%s reg:0x%x, mask:0x%x, val:0x%x\n", __func__, reg, mask,
		 val); */

	return regmap_update_bits(map, reg, mask, val);
}

static int32_t j6x_wait_reg(struct regmap *map, uint32_t reg, uint32_t mask,
			    uint32_t val)
{
	int32_t ret;
	uint32_t read_val;
	int32_t timeout = J6X_IDLE_TIMEOUT;

	while (timeout > 0) {
		ret = regmap_read(map, reg, &read_val);
		if (ret != 0) {
			osal_pr_err("regmap_read failed, reg:0x%x, ret:%d\n", reg,
			       ret);
			return ret;
		}
		if ((read_val & mask) == val)
			break;
		osal_udelay(10);
		timeout--;
	}
	if (timeout == 0) {
		osal_pr_err("wait reg timeout, reg:0x%x, mask:0x%x, val:0x%x, read_val:0x%x\n",
		       reg, mask, val, read_val);
		return -ETIMEDOUT;
	}

	return 0;
}

static int32_t j6x_lpc_idle_enter(j6x_reset_dev *rs_dev, uint32_t index)
{
	int32_t ret;
	uint32_t read_val;
	j6x_reset_idle *idle = &rs_dev->idle[index];
	struct regmap *map = idle->map;
	uint32_t req_value = 0;
	uint32_t status_value = 0;

	if ((idle->flags & IDLE_FLAGS_REQ_REVERT) != 0U) {
		req_value = 0;
		status_value = 0;
	} else {
		req_value = idle->idle_req_bit;
		status_value = idle->idle_status_bit;
	}

	j6x_update_reg(map, idle->idle_req_off, idle->idle_req_bit,
		       req_value);
	ret = j6x_wait_reg(map, idle->idle_status_off, idle->idle_status_bit,
			   status_value);
	if (ret != 0) {
		regmap_read(map, idle->idle_status_off, &read_val);
		osal_pr_err("dev %s enter idle failed, off:0x%x, val:0x%x\n",
		       idle->name, idle->idle_status_off, read_val);
	}

	return ret;
}

static int32_t j6x_lpc_idle_exit(j6x_reset_dev *rs_dev, uint32_t index)
{
	int32_t ret;
	uint32_t read_val;
	j6x_reset_idle *idle = &rs_dev->idle[index];
	struct regmap *map = idle->map;
	uint32_t req_value = 0;
	uint32_t status_value = 0;

	if ((idle->flags & IDLE_FLAGS_REQ_REVERT) != 0U) {
		req_value = idle->idle_req_bit;
		status_value = idle->idle_status_bit;
	} else {
		req_value = 0;
		status_value = 0;
	}

	j6x_update_reg(map, idle->idle_req_off, idle->idle_req_bit, req_value);
	ret = j6x_wait_reg(map, idle->idle_status_off, idle->idle_status_bit,
			   status_value);
	if (ret != 0) {
		regmap_read(map, idle->idle_status_off, &read_val);
		osal_pr_err("dev %s exit idle failed, off:0x%x, val:0x%x\n",
		       idle->name, idle->idle_status_off, read_val);
	}

	return ret;
}

static int32_t j6x_idle_enter(j6x_reset_dev *rs_dev)
{
	int32_t ret, err, index;

	for (index = 0; index < (int32_t)rs_dev->idle_num; index++) {
		ret = j6x_lpc_idle_enter(rs_dev, (uint32_t)index);
		if (ret != 0)
			/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
			goto exit_idle;
	}

	return ret;

exit_idle:
	for (; index >= 0; index--) {
		err = j6x_lpc_idle_exit(rs_dev, (uint32_t)index);
		if (err != 0) {
			osal_pr_err("dev %s exit idle failed %d\n",
			       rs_dev->idle[index].name, err);
		}
	}

	return ret;
}

static int32_t j6x_idle_exit(j6x_reset_dev *rs_dev)
{
	int32_t ret;
	int32_t err = 0;
	int32_t index = (int32_t)rs_dev->idle_num - 1;

	do {
		ret = j6x_lpc_idle_exit(rs_dev, (uint32_t)index);
		if (ret != 0)
			err = ret;
		index--;
	} while (index >= 0);

	return err;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t j6x_rsdev_assert(struct j6x_reset_data *data, uint32_t id)
{
	j6x_reset_dev *rs_dev;
	int32_t ret;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = hb_reset_notify(id, RST_ASSERT_EVENT);
	if (ret)
		osal_pr_err("failed to notify reset %d\n", id);
#endif
	rs_dev = j6x_rsdev_lookup(data->rs_tree_ptr, id);
	if (rs_dev == NULL) {
		osal_pr_err("failed to find reset id %d\n", id);
		return -ENXIO;
	}
	if (rs_dev->need_idle != 0U) {
		ret = j6x_idle_enter(rs_dev);
		if (ret != 0) {
			osal_pr_err("dev %s enter idle failed\n", rs_dev->name);
			return ret;
		}
	}

	j6x_update_reg(rs_dev->map, rs_dev->reset_off, rs_dev->reset_bit,
		       rs_dev->reset_bit);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t j6x_rsdev_deassert(struct j6x_reset_data *data, uint32_t id)
{
	j6x_reset_dev *rs_dev;
	int32_t ret = 0;

	rs_dev = j6x_rsdev_lookup(data->rs_tree_ptr, id);
	if (rs_dev == NULL) {
		osal_pr_err("failed to find reset id %d\n", id);
		return -ENXIO;
	}

	j6x_update_reg(rs_dev->map, rs_dev->reset_off, rs_dev->reset_bit, 0);

	if (rs_dev->need_idle != 0U) {
		ret = j6x_idle_exit(rs_dev);
		if (ret != 0)
			osal_pr_err("dev %s exit idle failed\n", rs_dev->name);
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = hb_reset_notify(id, RST_DEASSERT_EVENT);
	if (ret)
		osal_pr_err("failed to notify reset %d\n", id);
#endif
	return ret;
}
/* coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02 */
static const struct regmap_config reset_j6x_regmap_config = {
	.reg_bits = 32,
	.val_bits = 32,
	.reg_stride = 4,
	.use_raw_spinlock = (bool)true,
};
static int32_t j6x_rsdev_init_newidle(j6x_reset_idle *idle, struct device_node *np)
{
	int32_t ret = 0;

	idle->repeat_reg = 0;
	idle->base = osal_iomap(idle->regbase, idle->regsize);
	if (idle->base == NULL) {
		osal_pr_err(" %s iomap failed\n", idle->name);
		return -ENOMEM;
	}

	if (np == NULL) {
		idle->map = regmap_init_mmio(NULL, idle->base,
					     &reset_j6x_regmap_config);
	} else {
		idle->map = syscon_tee_node_to_regmap(np);
	}
	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
	if (IS_ERR(idle->map)) {
		osal_pr_err("failed to init regmap for %s\n", idle->name);
		ret = -EINVAL;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t j6x_rsdev_init_idleinfo(j6x_reset_dev *rsdev)
{
	int32_t ret = -1;
	j6x_reset_dev *tmp;
	struct device_node *node, *np;
	uint32_t index;

	for (index = 0; index < rsdev->idle_num; index++) {
		tmp = j6x_rsdev_searchmap(rs_reg_tree.rb_node,
					  rsdev->idle[index].regbase);
		if (tmp != NULL) {
			rsdev->idle[index].repeat_reg = 1;
			rsdev->idle[index].base = tmp->base;
			rsdev->idle[index].map = tmp->map;
		} else {
			if (rsdev->method == J6X_RESET_METHOD_MMIO) {
				ret = j6x_rsdev_init_newidle(&rsdev->idle[index], NULL);
			} else {
				node = of_find_node_by_name(NULL, "j6x_reset_f");
				if (node == NULL) {
					osal_pr_debug("skip reset controller's idle %s add\n",
						rsdev->idle[index].name);
					return -ENODEV;
				}
				/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
				for_each_available_child_of_node(node, np) {
					if (!of_node_name_eq(np, rsdev->idle[index].node_name))
						continue;
				}
				ret = j6x_rsdev_init_newidle(
					&rsdev->idle[index], np);
				break;
			}
			if (ret != 0) {
				osal_pr_err("failed to init idle %s\n",
				       rsdev->idle[index].name);
				return ret;
			}
		}
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t j6x_rsdev_init_newdev(j6x_reset_dev *rsdev)
{
	struct device_node *np;
	int32_t ret = 0;

	rsdev->repeat_reg = 0;
	rsdev->base = osal_iomap(rsdev->regbase, rsdev->regsize);
	if (rsdev->base == NULL) {
		osal_pr_err(" %s iomap failed\n", rsdev->name);
		return -ENOMEM;
	}
	/* pr_debug("%s: ioremap 0x%x -> %pK\n", __func__, rsdev->regbase,
		rsdev->base); */

	if (rsdev->method == J6X_RESET_METHOD_MMIO) {
		rsdev->map = regmap_init_mmio(NULL, rsdev->base,
					      &reset_j6x_regmap_config);
	} else {
		np = of_find_node_by_name(NULL, "j6x_reset_f");
		if (np == NULL) {
			osal_pr_debug("skip reset controller %s add\n", rsdev->name);
			return -ENODEV;
		}
		rsdev->map = syscon_tee_node_to_regmap(np);
	}
	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
	if (IS_ERR(rsdev->map)) {
		osal_pr_err("failed to init regmap for %s\n", rsdev->name);
		ret = -EINVAL;
	}

	return ret;
}

int32_t j6x_rsdev_init(j6x_reset_dev *rsdev)
{
	int32_t ret;
	j6x_reset_dev *tmp;

	tmp = j6x_rsdev_searchmap(rs_reg_tree.rb_node, rsdev->regbase);
	if (tmp != NULL) {
		rsdev->repeat_reg = 1;
		rsdev->base = tmp->base;
		rsdev->map = tmp->map;
	} else {
		ret = j6x_rsdev_init_newdev(rsdev);
		if (ret != 0)
			return ret;

		j6x_reset_reg_add(&rs_reg_tree, rsdev, rsdev->regbase);
	}

	ret = j6x_reset_add(&rs_tree, rsdev);
	if (ret != 0) {
		osal_pr_err("Add reset node %s failed\n", rsdev->name);
	}

	j6x_rsdev_init_idleinfo(rsdev);

	return ret;
}

void j6x_rsdev_deinit(j6x_reset_dev *rsdev)
{
	if(rsdev->base != NULL && rsdev->repeat_reg == 0U)
		osal_iounmap(rsdev->base);
	rsdev->base = NULL;
}
