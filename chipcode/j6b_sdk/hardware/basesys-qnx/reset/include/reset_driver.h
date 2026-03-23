#ifndef _RESET_DRV_H
#define _RESET_DRV_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <sys/types.h>
#include <osal.h>

#include "rbtree.h"

#ifndef lower_32_bits
#define lower_32_bits(n) ((u32)((n) & 0xffffffff))
#endif

#ifndef BIT
#define BIT(nr)			(1 << nr)
#endif

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#define IDLE_FLAGS_REQ_REVERT (0x1U)

#ifdef __cplusplus
#define CPP_ASMLINKAGE		extern "C"
#else
#define CPP_ASMLINKAGE
#endif

#ifndef asmlinkage
#define asmlinkage CPP_ASMLINKAGE
#endif
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

#define J6X_SIP_PD_NOTIFY 0x82000025

#define RST_NOTIFY      2

typedef struct {
	char *name;
	char *node_name;
	uint32_t regbase;
	uint32_t regsize;
	/* bit in BUS_LPC_ENABLE BUS_IDLE_REQ BUS_IDLE_STAT */
	uint32_t idle_req_off;
	uint32_t idle_req_bit;
	uint32_t idle_status_off;
	uint32_t idle_status_bit;
	uint32_t flags;
	uint8_t repeat_reg;
	void __iomem *base;
	struct regmap *map;
} j6x_reset_idle;

typedef struct {
#define J6X_RESET_METHOD_MMIO (0U)
#define J6X_RESET_METHOD_TEE (1U)
	uint8_t method;
	struct regmap *map;
	struct rb_node node;
	struct rb_node reg_node;
	char *name;
	uint32_t id;
	uint32_t regbase;
	uint32_t regsize;
	uint32_t reset_off;
	uint32_t reset_bit;
	uint8_t repeat_reg;
	uint8_t need_idle;
	uint32_t idle_num;
	j6x_reset_idle *idle;
	void __iomem *base;
} j6x_reset_dev;

struct j6x_reset_data {
	osal_spinlock_t lock;
	struct rb_root *rs_tree_ptr;
	struct rb_root *rs_reg_tree_ptr;;
};

struct j6x_reset_init_desc {
	uint16_t dev_num;
	j6x_reset_dev *dev_array;
};

extern struct rb_root rs_tree;
extern struct rb_root rs_reg_tree;

int32_t j6x_reset_add(struct rb_root *root, j6x_reset_dev *rsdev);
int32_t j6x_reset_reg_add(struct rb_root *root, j6x_reset_dev *rsdev,
			  uint32_t regbase);
j6x_reset_dev *j6x_rsdev_lookup(struct rb_root *root, uint32_t id);
j6x_reset_dev *j6x_rsdev_searchmap(struct rb_node *node, uint32_t regbase);

void j6x_rsdev_exit(struct j6x_reset_data *data);
int32_t j6x_rsdev_assert(struct j6x_reset_data *data, uint32_t id);
int32_t j6x_rsdev_deassert(struct j6x_reset_data *data, uint32_t id);
int32_t j6x_rsdev_init(j6x_reset_dev *rsdev);
void j6x_rsdev_deinit(j6x_reset_dev *rsdev);

int32_t j6x_reset_reset(struct j6x_reset_data *data, uint32_t id);
int32_t j6x_reset_deassert(struct j6x_reset_data *data, uint32_t id);
int32_t j6x_reset_assert(struct j6x_reset_data *data, uint32_t id);

#define DECLARE_J6X_INIT_DESC(_devs_array)            \
	{                                                 \
		.dev_num = (uint16_t)ARRAY_SIZE(_devs_array), \
		.dev_array = _devs_array,                     \
	},

/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01 */
#define DECLARE_J6X_RSDEV_SEL(_name, _id, _method, _regbase, _regsize,       \
			      _reset_off, _reset_bit, _need_idle, _idle_num, \
			      _idle)                                         \
	{																\
		.name = #_name,                                              \
		.id = (uint32_t)(_id),                                       \
		.method = (uint8_t)(_method),                                \
		.regbase = (uint32_t)(_regbase),                             \
		.regsize = (uint32_t)(_regsize),                             \
		.reset_off = (uint32_t)(_reset_off),                         \
		.reset_bit = (uint32_t)(_reset_bit),                         \
		.need_idle = (uint8_t)(_need_idle),                          \
		.idle_num = (uint32_t)(_idle_num),                           \
		.idle = (_idle),                                             \
	},

#define DECLARE_J6X_RSDEV(_name, _id, _regbase, _regsize, _reset_off,       \
			  _reset_bit, _need_idle, _idle_num, _idle)         \
	DECLARE_J6X_RSDEV_SEL(_name, _id, J6X_RESET_METHOD_MMIO, _regbase,  \
			      _regsize, _reset_off, _reset_bit, _need_idle, \
			      _idle_num, _idle)

#define DECLARE_J6X_TEE_RSDEV(_name, _id, _regbase, _regsize, _reset_off,   \
			      _reset_bit, _need_idle, _idle_num, _idle)     \
	DECLARE_J6X_RSDEV_SEL(_name, _id, J6X_RESET_METHOD_TEE, _regbase,   \
			      _regsize, _reset_off, _reset_bit, _need_idle, \
			      _idle_num, _idle)
/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01 */
#define DECLARE_J6X_TEE_IDLE(_name, _node_name, _regbase, _regsize,            \
			     _idle_req_off, _idle_req_bit, _idle_status_off,   \
			     _idle_status_bit)                                 \
	{                                                                      \
		.name = #_name, .node_name = #_node_name, .regbase = _regbase, \
		.regsize = _regsize, .idle_req_off = _idle_req_off,            \
		.idle_req_bit = _idle_req_bit,                                 \
		.idle_status_off = _idle_status_off,                           \
		.idle_status_bit = _idle_status_bit,                           \
	}

/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01 */
#define DECLARE_J6X_TEE_IDLE_FLAGS(_name, _node_name, _regbase, _regsize,            \
			     _idle_req_off, _idle_req_bit, _idle_status_off,   \
			     _idle_status_bit, _flags)                                 \
	{                                                                      \
		.name = #_name, .node_name = #_node_name, .regbase = _regbase, \
		.regsize = _regsize, .idle_req_off = _idle_req_off,            \
		.idle_req_bit = _idle_req_bit,                                 \
		.idle_status_off = _idle_status_off,                           \
		.idle_status_bit = _idle_status_bit,                           \
		.flags = _flags,                                                \
	}

#endif