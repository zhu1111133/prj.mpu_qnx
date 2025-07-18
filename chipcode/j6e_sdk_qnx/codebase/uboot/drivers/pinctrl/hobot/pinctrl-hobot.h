
#ifndef DRIVERS_PINCTRL_HOBOT_PINCTRL_HOBOT_H_
#define DRIVERS_PINCTRL_HOBOT_PINCTRL_HOBOT_H_

#include <linux/io.h>



#define PIN_MUX_MASK 0x3u
#define PIN_MUX_NUM 0x4u
// the gpio func num of a pin is always 3
#define GPIO_OF_FUNC 3u

#define REG_OF_PINMUX 0
#define REG_OF_PINCFG 1

#define PIN_MUX_OFFSET 0x60
#define PIN_CFG_OFFSET 0x10
#define PIN_PWR_OFFSET 0x40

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

#define PINCFG(_en, _mask)                        \
	{                                                 \
		.en = _en, .mask = _mask, \
	}
struct pinctrl_pin_desc {
    unsigned number;
    const char *name;
    void *drv_data;
};

struct pinctrl_desc {
    const char *name;
    const struct pinctrl_pin_desc *pins;
    unsigned int npins;
    const struct pinctrl_ops *pctlops;
};

/* Convenience macro to define a single named or anonymous pin descriptor */
#define PINCTRL_PIN(a, b) { .number = a, .name = b }
#define PINCTRL_PIN_ANON(a) { .number = a }



struct hobot_function {
	const char *name;
	const char * const *groups;
	unsigned int ngroups;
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

struct hobot_pinctrl_soc_data {
	const struct pinctrl_pin_desc *pins;
	unsigned int npins;
	const struct hobot_function *functions;
	unsigned int nfunctions;
	const struct hobot_pingroup *groups;
	unsigned int ngroups;
	unsigned int ngpios;
	char *name;
};

struct hobot_pinctrl {
	struct udevice *dev;
	struct pinctrl_dev *pctrl;
	const struct hobot_pinctrl_soc_data *soc;
	void __iomem *mux_regs;
	void __iomem *conf_regs;
};


#define FUNCTION(fname)                                          \
	[func_##fname] = {                                       \
		.name = #fname,                                  \
		.groups = fname##_groups,                        \
		.ngroups = (uint32_t)ARRAY_SIZE(fname##_groups), \
	}

#define DECLARE_PINS(pg, id) static const uint32_t pg##_pins[] = { id }

#define HOBOT_PINCORE_MUX_OFFSET 0x60
#define PWR_REG_CTRL_OFFSET 0x40


/* The pingroup here is not means group but pin name
** And f0 f1 f2 f3 means func group name but not pin's func name
*/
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



extern const struct pinctrl_ops hobot_pinctrl_ops;
int hobot_pinctrl_init(struct udevice *dev, const struct hobot_pinctrl_soc_data *data, uint32_t num);
#endif
