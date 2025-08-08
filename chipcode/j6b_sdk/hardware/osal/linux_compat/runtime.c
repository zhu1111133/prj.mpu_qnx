#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "types.h"
#include "pm.h"
#include "pm_runtime.h"
#include "hb_hwctrl_ioctl.h"
#include "osal.h"

int pm_runtime_get_sync(struct device *dev)
{
    int ret = 0;
    struct hb_hwctrl_pd_setting pd_setting;
    struct dev_pm_info *power = &dev->power;

    osal_spin_lock(&power->lock);

    if (!power->pd_available)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;

    osal_atomic_inc(&power->usage_count);

    if (power->runtime_status == RPM_ACTIVE) {
        ret = 1;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;
    }

	pd_setting.id = (uint32_t)power->pd_id;
	pd_setting.cmd = HB_HWCTRL_PD_CMD_ON;

	ret = devctl((int)power->pd_fd, HB_HWCTRL_PD_CFG,
		&pd_setting, sizeof(pd_setting), NULL);
    if (ret == 0)
        power->runtime_status = RPM_ACTIVE;

out:
    osal_spin_unlock(&power->lock);

    return ret;
}

int pm_runtime_put_sync(struct device *dev)
{
    int ret = 0;
    struct hb_hwctrl_pd_setting pd_setting;
    struct dev_pm_info *power = &dev->power;

    osal_spin_lock(&power->lock);

    if (!power->pd_available)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;

    ret = osal_atomic_dec_return(&power->usage_count);
    if (ret > 0)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;
    if (ret < 0) {
        osal_atomic_inc(&power->usage_count);
        osal_pr_warn("runtime pm usage count underflow\n");
        ret = -EINVAL;
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;
    }

    if (power->runtime_status != RPM_ACTIVE) {
        ret = -EAGAIN;
        osal_pr_warn("expect to suspend dev %s, but previous state not active\n",
                dev_name(dev));
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;
    }

	pd_setting.id = (uint32_t)power->pd_id;
	pd_setting.cmd = HB_HWCTRL_PD_CMD_OFF;

	ret = devctl((int)power->pd_fd, HB_HWCTRL_PD_CFG,
		&pd_setting, sizeof(pd_setting), NULL);
    if (ret == 0)
        power->runtime_status = RPM_SUSPENDED;
out:
    osal_spin_unlock(&power->lock);

    return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void pm_runtime_get_noresume(struct device *dev)
{
    osal_atomic_inc(&dev->power.usage_count);
}

void pm_runtime_put_noidle(struct device *dev)
{
    if (osal_atomic_read(&dev->power.usage_count) == 0)
        return;
    osal_atomic_dec(&dev->power.usage_count);
}

void pm_runtime_enable(struct device *dev)
{
    struct dev_pm_info *power = &dev->power;

    osal_spin_lock(&power->lock);

    if (!power->pd_available)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;

    if (power->disable_depth == 0U) {
        osal_pr_warn("Unbalanced %s!\n", __func__);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;
    }

    if (--power->disable_depth > 0U)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;

    /* do nothing now! */

out:
    osal_spin_unlock(&power->lock);
}

void pm_runtime_disable(struct device *dev)
{
    struct dev_pm_info *power = &dev->power;

    osal_spin_lock(&power->lock);

    if (!power->pd_available)
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto out;

    power->disable_depth++;
out:
    osal_spin_unlock(&power->lock);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
bool pm_runtime_enabled(struct device *dev)
{
    return (dev->power.disable_depth == 0U);
}