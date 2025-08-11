#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <osal.h>
#include <device.h>

#include "reset_driver.h"
#include "hb_reset.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include <reset-j6b-camsys-region.h>
#include <reset-j6b-videosys-region.h>
#include <reset-j6b-vdspsys-region.h>
#include <reset-j6b-cpusys-region.h>
#else
#include <reset-j6x-bpusys-region.h>
#include <reset-j6x-camsys-region.h>
#include <reset-j6x-cpusys-region.h>
#include <reset-j6x-hsisys-region.h>
#include <reset-j6x-perisys-region.h>
#include <reset-j6x-vdspsys-region.h>
#endif

#define HB_MAX_NR_RESETS (256u)
#define RESET_N_CELLS (1)
struct rb_root rs_tree = RB_ROOT;
struct rb_root rs_reg_tree = RB_ROOT;

#define to_j6x_reset_data(p) container_of((p), struct j6x_reset_data, rcdev)


#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct j6x_reset_init_desc init_desc[] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(camsys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(videosys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(vdspsys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(cpusys_region_devs)
};
#else
static struct j6x_reset_init_desc init_desc[] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(bpusys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(camsys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(cpusys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(hsisys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(perisys_region_devs)
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_INIT_DESC(vdspsys_region_devs)
};
#endif

/**
 * j6x_reset_assert() - assert device reset
 * @rcdev: reset controller entity
 * @id: ID of the reset to be asserted
 *
 * This function implements the reset driver op to assert a device's reset
 * using the hobot protocol.
 *
 * Return: 0 for successful request, else a corresponding error value
 */
int32_t j6x_reset_assert(struct j6x_reset_data *data,
				uint32_t id)
{
	int32_t ret;

	if (data == NULL) {
		osal_pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	osal_spin_lock(&data->lock);
	ret = j6x_rsdev_assert(data, id);
	osal_spin_unlock(&data->lock);

	return ret;
}

/**
 * j6x_reset_deassert() - deassert device reset
 * @rcdev: reset controller entity
 * @id: ID of the reset to be deasserted
 *
 * This function implements the reset driver op to deassert a device's reset
 * using the hobot protocol.
 *
 * Return: 0 for successful request, else a corresponding error value
 */
int32_t j6x_reset_deassert(struct j6x_reset_data *data,
				  uint32_t id)
{
	int32_t ret;

	if (data == NULL) {
		osal_pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	osal_spin_lock(&data->lock);
	ret = j6x_rsdev_deassert(data, id);
	osal_spin_unlock(&data->lock);

	return ret;
}

int32_t j6x_reset_reset(struct j6x_reset_data *data,
			       uint32_t id)
{
	int32_t ret;

	if (data == NULL) {
		osal_pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	osal_spin_lock(&data->lock);
	ret = j6x_rsdev_assert(data, id);
	if (ret != 0) {
		osal_spin_unlock(&data->lock);
		return ret;
	}
	ret = j6x_rsdev_deassert(data, id);
	osal_spin_unlock(&data->lock);

	return ret;
}

static int32_t j6x_reset_remove(struct j6x_reset_data *data)
{
	uint32_t i, j;

	if (data == NULL)
		return -EINVAL;

	j6x_rsdev_exit(data);

	for (i = 0; i < ARRAY_SIZE(init_desc); i++)
	{
		j6x_reset_dev *dev = init_desc[i].dev_array;

		for (j = 0; j < init_desc[i].dev_num; j++)
			/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01 */
			j6x_rsdev_deinit(dev + j);
	}
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(data);

	return 0;
}

int j6x_reset_probe(struct platform_device *pdev)
{
	uint32_t i, j;
	struct j6x_reset_data *data;
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	/*coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_03 */
	data = calloc(1, sizeof(*data));
	if (data == NULL) {
		osal_pr_err("%s fail to alloc reset data\n", __func__);
		return -ENOMEM;
	}

	data->rs_tree_ptr = &rs_tree;
	data->rs_reg_tree_ptr = &rs_reg_tree;

	osal_spin_init(&data->lock);

	for (i = 0; i < ARRAY_SIZE(init_desc); i++)
	{
		j6x_reset_dev *dev = init_desc[i].dev_array;

		for (j = 0; j < init_desc[i].dev_num; j++) {
			/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01 */
			if (j6x_rsdev_init(dev + j)) {
				osal_pr_err("init rsdev id %d fail\n", i);
				j6x_reset_remove(data);
				return -EINVAL;
			}
		}
	}
	platform_set_drvdata(pdev, data);

	return 0;
}
