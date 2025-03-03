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
        goto out;

    osal_atomic_inc(&power->usage_count);

    if (power->runtime_status == RPM_ACTIVE) {
        ret = 1;
        goto out;
    }

	pd_setting.id = power->pd_id;
	pd_setting.cmd = HB_HWCTRL_PD_CMD_ON;

	ret = devctl(power->pd_fd, HB_HWCTRL_PD_CFG,
		&pd_setting, sizeof(pd_setting), NULL);
    if (!ret)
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
        goto out;

    ret = osal_atomic_dec_return(&power->usage_count);
    if (ret > 0)
        goto out;
    else if (ret < 0) {
        osal_atomic_inc(&power->usage_count);
        osal_pr_warn("runtime pm usage count underflow\n");
        ret = -EINVAL;
        goto out;
    }

    if (power->runtime_status != RPM_ACTIVE) {
        ret = -EAGAIN;
        osal_pr_warn("expect to suspend dev %s, but previous state not active\n",
                dev_name(dev));
        goto out;
    }

	pd_setting.id = power->pd_id;
	pd_setting.cmd = HB_HWCTRL_PD_CMD_OFF;

	ret = devctl(power->pd_fd, HB_HWCTRL_PD_CFG,
		&pd_setting, sizeof(pd_setting), NULL);
    if (!ret)
        power->runtime_status = RPM_SUSPENDED;
out:
    osal_spin_unlock(&power->lock);

    return ret;
}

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
        goto out;

    if (!power->disable_depth) {
        osal_pr_warn("Unbalanced %s!\n", __func__);
        goto out;
    }

    if (--power->disable_depth > 0)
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
        goto out;

    power->disable_depth++;
out:
    osal_spin_unlock(&power->lock);
}

bool pm_runtime_enabled(struct device *dev)
{
    return !dev->power.disable_depth;
}