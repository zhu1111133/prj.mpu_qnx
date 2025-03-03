#include<stdint.h>
#include "osal.h"

#define PERI_REG_BASE   (0x39ff5000)
#define VIDEO_REG_BASE  (0x36090000)
#define CAM_REG_BASE    (0x370f3000)

#define PIN_MUX_MASK 	(0x3u)
#define PIN_MUX_NUM 	(0x4u)
// the gpio func num of a pin is always 3
#define GPIO_OF_FUNC 	(3u)

#define REG_OF_PINMUX 	(0u)
#define REG_OF_PINCFG 	(1u)

#define PIN_MUX_OFFSET 	(0x60u)
#define PIN_CFG_OFFSET 	(0x10)
#define PIN_PWR_OFFSET 	(0x40)

enum {
	PINCONF_TYPE0,
	PINCONF_TYPE1,
	PINCONF_TYPE2,
	PINCONF_TYPE3,
	PINCONF_TYPE4,
	PINCONF_TYPE_MAX,
};

enum {
	PINCFG_DS, /** drive strength*/
	PINCFG_IE, /** input enable*/
	PINCFG_PD, /** pull down*/
	PINCFG_PU, /** pull up*/
	PINCFG_ST, /** schmitt trigger*/
	PINCFG_SL, /** slew rate*/
	PINCFG_MAX,
};

struct hobot_pincfg_type {
	uint32_t en;
	uint32_t mask;
};

#ifdef PINCFG
#undef PINCFG
#endif
#define PINCFG(_en, _mask)                \
	{                                 \
		.en = (_en), .mask = (_mask), \
	}


/* define for MISRA-C correction */
#ifdef PINCTRL_PINGROUP
#undef PINCTRL_PINGROUP
#endif
/* Convenience macro to define a single named or anonymous pingroup */
#define PINCTRL_PINGROUP(_name, _pins, _npins)	\
(struct pingroup){				\
	.name = (_name),				\
	.pins = (_pins),				\
	.npins = (_npins),			\
}

#ifdef PINCTRL_PIN
#undef PINCTRL_PIN
#endif
#define PINCTRL_PIN(a, b) { .number = (a), .name = (b) }
#ifdef PINCTRL_PIN_ANON
#undef PINCTRL_PIN_ANON
#endif
#define PINCTRL_PIN_ANON(a) { .number = (a) }

struct hobot_function {
	const char *name;
	const char *const *groups;
	uint32_t ngroups;
};

struct hobot_pingroup {
	const char *name;
	const uint32_t *pins;
	uint32_t npins;
	uint32_t *funcs;
	uint32_t pmux_offset;
	uint32_t pconf_idx;
	uint32_t pconf_offset;
	uint32_t pconf_type;
	uint32_t pwr_fun;
	uint32_t pwr_reg_offset;
	uint32_t pwr_bit_offset;
};

struct hobot_reg_field {
	unsigned int field_mask;
	char field_name[32];
	/* RW */
	char attr[8];
	/* default value */
	unsigned int field_value;
};
struct hobot_pin_reg {
	unsigned int offset;
	/* TODO: checking the name length in the script */
	char reg_name[32];
	struct hobot_reg_field hobot_reg_field[16];
};

struct pinctrl_pin_desc {
    unsigned number;
    const char *name;
};

struct hobot_pinctrl_soc_data {
	const struct pinctrl_pin_desc *pins;
	uint32_t npins;
	const struct hobot_function *functions;
	uint32_t nfunctions;
	const struct hobot_pingroup *groups;
	uint32_t ngroups;
	uint32_t ngpios;
	const struct hobot_pin_reg *pinmux_core;
	uint32_t nmux;
	char *name;
    uint32_t base;
    uint32_t conf_offset;
};
/*
struct hobot_pinctrl {
	struct device *dev;
	struct pinctrl_dev *pctrl;
	struct platform_device *pdev;
//	spinlock_t lock;
	const struct hobot_pinctrl_soc_data *soc;
	void __iomem *mux_reg;
	void __iomem *conf_reg;
	struct resource *mux_res;
	struct resource *conf_res;
	struct pinctrl_desc desc;
};*/

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define FUNCTION(fname)                                          \
	[func_##fname] = {                                       \
		.name = #fname,                                  \
		.groups = fname##_groups,                        \
		.ngroups = (uint32_t)ARRAY_SIZE(fname##_groups), \
	}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DECLARE_PINS(pg, id) static const uint32_t pg##_pins[] = { id }

/* The pingroup here is not means group but pin name
** And f0 f1 f2 f3 means func group name but not pin's func name
*/
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define PINGROUP(subsys, id, pingroup, f0, f1, f2, f3, pg_idx, type, _pwr_fun, \
		 pwr_reg, pwr_bit)                                             \
	{                                                                      \
		.name = #subsys "_" #pingroup,                                 \
		.pins = subsys##_##pingroup##_pins,                            \
		.npins = (uint32_t)ARRAY_SIZE(subsys##_##pingroup##_pins),     \
		.funcs =                                                       \
			(uint32_t[]){                                          \
				(uint32_t)func_##subsys##_##f0,                \
				(uint32_t)func_##subsys##_##f1,                \
				(uint32_t)func_##subsys##_##f2,                \
				(uint32_t)func_##subsys##_##f3,                \
			},                                                     \
		.pmux_offset = (PIN_MUX_OFFSET + (id * 4)),                    \
		.pconf_offset = (PIN_CFG_OFFSET + (pg_idx * 4)),               \
		.pconf_type = (type), .pwr_fun = (_pwr_fun),                   \
		.pwr_reg_offset = (PIN_PWR_OFFSET + (pwr_reg * 4)),            \
		.pwr_bit_offset = (pwr_bit),                                   \
	}