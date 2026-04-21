#ifndef _LINUX_COMPAT_PM_RUNTIME_H
#define _LINUX_COMPAT_PM_RUNTIME_H

#include <stdbool.h>

struct device;

int pm_runtime_get_sync(struct device *dev);
int pm_runtime_put_sync(struct device *dev);
void pm_runtime_enable(struct device *dev);
void pm_runtime_disable(struct device *dev);
void pm_runtime_get_noresume(struct device *dev);
void pm_runtime_put_noidle(struct device *dev);
bool pm_runtime_enabled(struct device *dev);

static inline void pm_runtime_use_autosuspend(struct device *dev) {}
static inline void pm_runtime_set_autosuspend_delay(struct device *dev,
                        int delay) {}
static inline void pm_runtime_mark_last_busy(struct device *dev) {}

static inline int pm_runtime_get(struct device *dev)
{
    return pm_runtime_get_sync(dev);
}

static inline int pm_runtime_put(struct device *dev)
{
    return pm_runtime_put_sync(dev);
}

static inline int pm_runtime_set_active(struct device *dev)
{
    return pm_runtime_get_sync(dev);
}

static inline int pm_runtime_set_suspended(struct device *dev)
{
    return pm_runtime_put_sync(dev);
}

static inline int pm_runtime_put_autosuspend(struct device *dev)
{
    return pm_runtime_put_sync(dev);
}

#endif
