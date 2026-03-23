/*
 * Register map access API - TEE support
 *
 * Copyright (c) 2020, Horizon CORPORATION.  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <osal.h>
#include "internal.h"
#include "regmap-tee.h"
#ifdef __QNX__
#include "regmap-ipc_qnx.h"
#endif

// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
typedef void(hobot_invoke_fn)(unsigned long, unsigned long, unsigned long,
			      unsigned long, unsigned long, unsigned long,
			      unsigned long, unsigned long,
			      struct arm_smccc_res *);

// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
struct regmap_tee_context {
	void __iomem *regs;
	unsigned val_bytes;
	hobot_invoke_fn *invoke_fn;
	uint32_t fid;
	uint32_t r_cmd;
	uint32_t w_cmd;
	uint32_t u_cmd;

	void (*reg_write)(struct regmap_tee_context *ctx, unsigned int reg,
			  unsigned int val);
	unsigned int (*reg_read)(struct regmap_tee_context *ctx,
				 unsigned int reg);
	unsigned int (*update_bits)(struct regmap_tee_context *ctx,
				    unsigned int reg, unsigned int mask,
				    unsigned int val);
};

/**
 * hobot_smccc_smc() - Method to call firmware via SMC.
 * @a0: Argument passed to Secure EL3.
 * @a1: Argument passed to Secure EL3.
 * @a2: Argument passed to Secure EL3.
 * @a3: Argument passed to Secure EL3.
 * @a4: Argument passed to Secure EL3.
 * @a5: Argument passed to Secure EL3.
 * @a6: Argument passed to Secure EL3.
 * @a7: Argument passed to Secure EL3.
 * @res: return code stored in.
 *
 * This function call arm_smccc_smc directly.
 *
 * Return: return value stored in res argument.
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
// coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM
static void hobot_smccc_smc(unsigned long a0, unsigned long a1,
			    unsigned long a2, unsigned long a3,
			    unsigned long a4, unsigned long a5,
			    unsigned long a6, unsigned long a7,
			    struct arm_smccc_res *res)
{
	arm_smccc_smc(a0, a1, a2, a3, a4, a5, a6, a7, res);
}

/**
 * hobot_smccc_hvc() - Method to call firmware via HVC.
 * @a0: Arguments passed to firmware.
 * @a1: Arguments passed to firmware.
 * @a2: Arguments passed to firmware.
 * @a3: Arguments passed to firmware.
 * @a4: Arguments passed to firmware.
 * @a5: Arguments passed to firmware.
 * @a6: Arguments passed to firmware.
 * @a7: Arguments passed to firmware.
 * @res: return code stored in.
 *
 * This function call arm_smccc_hvc directly.
 *
 * Return: return value stored in res argument.
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
// coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM
static void hobot_smccc_hvc(unsigned long a0, unsigned long a1,
			    unsigned long a2, unsigned long a3,
			    unsigned long a4, unsigned long a5,
			    unsigned long a6, unsigned long a7,
			    struct arm_smccc_res *res)
{
	arm_smccc_hvc(a0, a1, a2, a3, a4, a5, a6, a7, res);
}

// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static hobot_invoke_fn *get_invoke_func(struct device_node *np)
{
	const char *method;

	if (of_property_read_string(np, "method", &method)) {
		pr_warn("missing \"method\" property\n");
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(-ENXIO);
	}

	// coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (0 == strcmp("hvc", method))
		return hobot_smccc_hvc;
	else if (0 == strcmp("smc", method))
		return hobot_smccc_smc;

	pr_warn("invalid \"method\" property: %s\n", method);
	// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	return ERR_PTR(-EINVAL);
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief chck regmap tee register bits.
 *
 * @param[in] reg_bits: register bit length
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static int regmap_tee_regbits_check(size_t reg_bits)
{
	switch (reg_bits) {
	case 32:
		return 0;
	default:
		return -EINVAL;
	}
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief get the minimal stride for regmap tee.
 *
 * @param[in] val_bits: register bit length
 *
 * @retval ">=0": regmap stride
 * @retval "<0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static int regmap_tee_get_min_stride(size_t val_bits)
{
	int min_stride;

	switch (val_bits) {
	case 32:
		min_stride = 4;
		break;
	default:
		return -EINVAL;
	}

	return min_stride;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief write 32bits register value through regmap.
 *
 * @param[in] ctx: regmap tee context
 * @param[in] reg: the register to write
 * @param[in] val: write value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static void regmap_tee_write32le(struct regmap_tee_context *ctx,
				 unsigned int reg, unsigned int val)
{
	struct arm_smccc_res res;

	// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ctx->invoke_fn(ctx->fid, ctx->w_cmd, (uintptr_t)ctx->regs + reg, val, 0,
		       0, 0, 0, &res);

	if (res.a0 != 0U)
		panic("%s: return failed with status: %d\n", __func__,
		      (int32_t)res.a0);
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief write register value through regmap.
 *
 * @param[in] context: regmap tee context
 * @param[in] reg: the register to write
 * @param[in] val: write value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static int regmap_tee_write(void *context, unsigned int reg, unsigned int val)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct regmap_tee_context *ctx = context;

	ctx->reg_write(ctx, reg, val);

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief read tee 32bits register value through regmap.
 *
 * @param[in] ctx: regmap tee context
 * @param[in] reg: the register to read
 * @param[out] val: read value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static unsigned int regmap_tee_read32le(struct regmap_tee_context *ctx,
					unsigned int reg)
{
	struct arm_smccc_res res;

	// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ctx->invoke_fn(ctx->fid, ctx->r_cmd, (uintptr_t)ctx->regs + reg, 0, 0,
		       0, 0, 0, &res);

	if (res.a0 != 0U)
		panic("%s: return failed with status: %d\n", __func__,
		      (int32_t)res.a0);

	return (unsigned int)res.a1;
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief read tee register value through regmap.
 *
 * @param[in] context: regmap tee context
 * @param[in] reg: the register to read
 * @param[out] val: read value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static int regmap_tee_read(void *context, unsigned int reg, unsigned int *val)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct regmap_tee_context *ctx = context;

	*val = ctx->reg_read(ctx, reg);

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief update tee 32bits register value through regmap.
 *
 * @param[in] ctx: regmap tee context
 * @param[in] reg: the register to update
 * @param[in] mask: update mask
 * @param[in] val: udpate value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static unsigned int regmap_tee_update_bits32le(struct regmap_tee_context *ctx,
					       unsigned int reg,
					       unsigned int mask,
					       unsigned int val)
{
	struct arm_smccc_res res;

	// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ctx->invoke_fn(ctx->fid, ctx->u_cmd, (uintptr_t)ctx->regs + reg, val,
		       mask, 0, 0, 0, &res);

	if (res.a0 != 0U)
		panic("%s: return failed with status: %d\n", __func__,
		      (int32_t)res.a0);

	return (unsigned int)res.a1;
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief update tee register value through regmap.
 *
 * @param[in] context: regmap context
 * @param[in] reg: the register to update
 * @param[in] mask: update mask
 * @param[in] val: udpate value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static int regmap_tee_update_bits(void *context, unsigned int reg,
				  unsigned int mask, unsigned int val)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct regmap_tee_context *ctx = context;

	ctx->update_bits(ctx, reg, mask, val);

	return 0;
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief free the regmap tee context
 *
 * @param[in] context: regmap tee context
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
static void regmap_tee_free_context(void *context)
{
	osal_kfree(context);
}

static const struct regmap_bus regmap_tee = {
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	.fast_io = true,
	.reg_write = regmap_tee_write,
	.reg_read = regmap_tee_read,
	.reg_update_bits = regmap_tee_update_bits,
	.free_context = regmap_tee_free_context,
	.val_format_endian_default = REGMAP_ENDIAN_LITTLE,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	.free_on_exit = false,
};

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Initialise regmap tee
 *
 * @param[in] dev: Device that will be interacted with
 * @param[in] np: Device Tree Node that will be interacted with
 * @param[in] regs: register to operate
 * @param[in] config: regmap config information
 *
 * @return regmap tee context
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static struct regmap_tee_context *
regmap_tee_gen_context(struct device *dev, struct device_node *np,
		       void __iomem *regs, const struct regmap_config *config)
{
	struct regmap_tee_context *ctx;
	hobot_invoke_fn *invoke_fn;
	int min_stride;
	int ret;
	struct device_node *s_np;

	if (NULL == np) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(-EINVAL);
	}

	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = regmap_tee_regbits_check(config->reg_bits);
	if (ret) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(ret);
	}

	if (config->pad_bits) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(-EINVAL);
	}

	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	min_stride = regmap_tee_get_min_stride(config->val_bits);
	if (min_stride < 0) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(min_stride);
	}

	if (config->reg_stride < min_stride) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(-EINVAL);
	}

	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ctx = osal_kzalloc(sizeof(*ctx), OSAL_KMALLOC_KERNEL);
	if (NULL == ctx) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_PTR(-ENOMEM);
	}

	ctx->regs = regs;
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ctx->val_bytes = config->val_bits / 8;

	switch (regmap_get_val_endian(dev, &regmap_tee, config)) {
	case REGMAP_ENDIAN_DEFAULT:
	case REGMAP_ENDIAN_LITTLE:
#ifdef __LITTLE_ENDIAN
	case REGMAP_ENDIAN_NATIVE:
#endif
		switch (config->val_bits) {
		case 32:
			ctx->reg_read = regmap_tee_read32le;
			ctx->reg_write = regmap_tee_write32le;
			ctx->update_bits = regmap_tee_update_bits32le;
			break;
		default:
			ret = -EINVAL;
			// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free;
		}
		break;
	default:
		ret = -EINVAL;
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}

	s_np = of_parse_phandle(np, "services", 0);
	if (NULL == s_np)
		s_np = np;

	invoke_fn = get_invoke_func(s_np);
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	if (IS_ERR(invoke_fn)) {
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		ret = PTR_ERR(invoke_fn);
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}
	ctx->invoke_fn = invoke_fn;

// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
#define GET_OFNODE_U32(node, name, dst)                                   \
	do {                                                              \
		ret = of_property_read_u32(node, name, dst);              \
		if (ret) {                                                \
			osal_pr_err("%s: failed to get " name "\n", __func__); \
			ret = -EINVAL;                                    \
			goto err_free;                                    \
		}                                                         \
	} while (0)

	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	GET_OFNODE_U32(s_np, "fid", &ctx->fid);
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	GET_OFNODE_U32(s_np, "r_cmd", &ctx->r_cmd);
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	GET_OFNODE_U32(s_np, "w_cmd", &ctx->w_cmd);
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	GET_OFNODE_U32(s_np, "u_cmd", &ctx->u_cmd);

	return ctx;

err_free:
	osal_kfree(ctx);

	// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	return ERR_PTR(ret);
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Initialise regmap tee
 *
 * @param[in] dev: Device that will be interacted with
 * @param[in] np: Device Tree Node that will be interacted with
 * @param[in] regs: Pointer to memory-mapped IO region
 * @param[in] config: regmap config information
 *
 * @return the structure of regmap, return NULL when failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
struct regmap *__regmap_init_tee(struct device *dev, struct device_node *np,
				 void __iomem *regs,
				 const struct regmap_config *config,
				 struct lock_class_key *lock_key,
				 const char *lock_name)
{
	struct regmap_tee_context *ctx;

	ctx = regmap_tee_gen_context(dev, np, regs, config);
	if (IS_ERR(ctx)) {
		// coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_CAST(ctx);
	}

	return __regmap_init(dev, &regmap_tee, ctx, config, lock_key,
			     lock_name);
}

// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
// coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL_GPL(__regmap_init_tee);

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Initialise regmap tee
 *
 * @param[in] dev: Device that will be interacted with
 * @param[in] np: Device Tree Node that will be interacted with
 * @param[in] regs: Pointer to memory-mapped IO region
 * @param[in] config: regmap config information
 * @param[in] lock_key: key of the lock
 * @param[in] lock_name: name of the lock
 *
 * @return the structure of regmap, return NULL when failures
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
struct regmap *
__devm_regmap_init_tee(struct device *dev, struct device_node *np,
		       void __iomem *regs, const struct regmap_config *config,
		       struct lock_class_key *lock_key, const char *lock_name)
{
	struct regmap_tee_context *ctx;

	ctx = regmap_tee_gen_context(dev, np, regs, config);
	if (IS_ERR(ctx)) {
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return ERR_CAST(ctx);
	}

	return __devm_regmap_init(dev, &regmap_tee, ctx, config, lock_key,
				  lock_name);
}

// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
// coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
// coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL_GPL(__devm_regmap_init_tee);

MODULE_LICENSE("GPL v2");
