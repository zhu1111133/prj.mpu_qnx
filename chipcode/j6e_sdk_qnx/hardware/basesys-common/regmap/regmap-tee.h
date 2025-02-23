#ifndef REGMAP_TEE_H
#define REGMAP_TEE_H

#if defined(REGMAP_QNX)
#include <regmap/regmap.h>
#else
#include <linux/regmap.h>
#endif


// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
struct regmap *__regmap_init_tee(struct device *dev, struct device_node *np,
				 void __iomem *regs,
				 const struct regmap_config *config,
				 struct lock_class_key *lock_key,
				 const char *lock_name);

struct regmap *
// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
__devm_regmap_init_tee(struct device *dev, struct device_node *np,
		       void __iomem *regs, const struct regmap_config *config,
		       struct lock_class_key *lock_key, const char *lock_name);

/**
 * regmap_init_tee() - Initialise register map with register clock
 *
 * @dev: Device that will be interacted with
 * @np: Device Tree Node that will be interacted with
 * @regs: Pointer to memory-mapped IO region
 */
// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define regmap_init_tee(dev, np, regs, config)                              \
	__regmap_lockdep_wrapper(__regmap_init_tee, #config, dev, np, regs, \
				 config)

// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define devm_regmap_init_tee(dev, np, regs, config)                        \
	__regmap_lockdep_wrapper(__devm_regmap_init_tee, #config, dev, np, \
				 regs, config)
#endif
