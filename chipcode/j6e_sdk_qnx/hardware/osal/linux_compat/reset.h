#ifndef _LINUX_COMPAT_RESET_H
#define _LINUX_COMPAT_RESET_H
#define __must_check

#include "of_fdt.h"
#include "osal.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

struct reset_control;

int reset_control_reset(struct reset_control *rstc);
int reset_control_assert(struct reset_control *rstc);
int reset_control_deassert(struct reset_control *rstc);
void reset_control_put(struct device *dev, struct reset_control *rstc);

struct reset_control *
__devm_reset_control_get(struct device *dev, const char *id, int index,
                        bool shared, bool optional, bool acquired);

static inline struct reset_control *
__must_check devm_reset_control_get_exclusive(struct device *dev,
                            const char *id)
{
    return __devm_reset_control_get(dev, id, 0,
        false, false, true);
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline struct reset_control *devm_reset_control_get(
                struct device *dev, const char *id)
{
    return devm_reset_control_get_exclusive(dev, id);
}

static inline void devm_reset_control_release(
                struct device *dev, void *res)
{
    return reset_control_put(dev, *(struct reset_control **)res);
}
#endif