/**
 * @file: hobot_vio_stl.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifdef __linux__
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#else
#include "hobot_diag.h"
#include "osal_log_ctx.h"
#endif

#include "hobot_vio_stl.h"
#include "hobot_vpf_manager.h"

#define REG_SIZE 0x10000u

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Convert IP id to module id;
 * @param[in] id: IP id;
 * @param[in] hw_id: hardware id;
 * @retval module id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 vio_id_cov_module_id(u32 id, u32 hw_id)
{
	u32 module_id = 0u;

	switch (id) {
		case VIN_MODULE:
			module_id = (u32)ModuleId_Cim0 + hw_id;
			break;
#ifdef __QNX__
		case ISP_MODULE:
			module_id = (u32)ModuleId_Isp0 + hw_id;
			break;
#endif
		case YNR_MODULE:
			module_id = (u32)ModuleId_Ynr0;
			break;
		case PYM_MODULE:
			module_id = (u32)ModuleId_Pyramid0 + hw_id;
			break;
		case GDC_MODULE:
			module_id = (u32)ModuleId_Gdc0 + hw_id;
			break;
#ifdef __QNX__
		case DPU_MODULE:
			module_id = (u32)ModuleId_Idu0 + hw_id;
			break;
#endif
		case STH_MODULE:
			module_id = (u32)ModuleId_Stitch0 + hw_id;
			break;
		default:
			vio_warn("%s: mismatch module id %d\n", __func__, id);
			break;
	}

	return (u16)module_id;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get module id by IO base offset;
 * @param[in] *base_offset: io base offset;
 * @param[in] *reg_name: register name;
 * @retval module id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 vio_get_module_id(u64 base_offset, char *reg_name)
{
	u16 module_id = (u16)ModuleId_Cim0;
	u32 i;
	struct hobot_vpf_dev *vpf_dev;
	struct vpf_device *vdevice;
	struct vio_node *vnode;

	vpf_dev = vpf_get_drvdata();
	for (i = 0; i < MAXIMUM_DEVICE; i++) {
		vdevice = vpf_dev->vdevice[i];
		if (vdevice == NULL)
			continue;

		if (vdevice->max_ctx > 0u &&
			base_offset >= vdevice->base_reg &&
			base_offset < (vdevice->base_reg + REG_SIZE)) {
			vnode = &vdevice->vnode[0];
			module_id = vio_id_cov_module_id(vnode->id, vnode->hw_id);
			break;
		}
		vio_dbg("[%s]: %s base_offset 0x%llx\n", vdevice->name, __func__, vdevice->base_reg);
	}

	if (i == MAXIMUM_DEVICE)
		vio_warn("%s: base_offset 0x%llx can't find module_id by reg_name %s\n",
			__func__, base_offset, reg_name);

	return module_id;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whether the written value and read back value are the same.
 * If the three times are different, report fusa error;
 * @param[in] *base_addr: io base address;
 * @param[in] *reg: point to struct vio_reg_def instance;
 * @param[in] val: register value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vio_fusa_check_rback_error(void __iomem *base_addr, const struct vio_reg_def *reg, u32 val)
{
	u16 module_id;
	s32 ret;
	u32 i;
	u32 rb_value;

	if (reg->attr != RW)
		return;

	for (i = 0; i < FUSA_RBACK_TIMES; i++) {
		rb_value = vio_hw_get_reg(base_addr, reg);
		if (val == rb_value || rb_value == 0xbadbeefu)
			break;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		writel(val, base_addr + reg->sfr_offset);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		vio_warn("module_id(%d) %s the value from register 0x%x != which write 0x%x, retry(%d)",
				vio_get_module_id((u64)base_addr, reg->reg_name), reg->reg_name, rb_value, val, i);
	}

	if (i == FUSA_RBACK_TIMES) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		module_id = vio_get_module_id((u64)base_addr, reg->reg_name);
		ret = diag_send_event_software(module_id, (u16)EventId_RBackErr, (u8)CF_LEVEL, (u8)EventStaFail);
		if (ret < 0)
			vio_err("%s diagnose_send_event failed\n", __func__);
	}
}
#ifdef __QNX__
static void vio_stl_irq_mismatch(u32 id, u32 hw_id)
{
	u16 module_id;
	s32 ret;

	module_id = vio_id_cov_module_id(id, hw_id);
	ret = diag_send_event_software(module_id, (u16)EventId_IrqMismatch, (u8)NCF_LEVEL, (u8)EventStaFail);
	if (ret < 0)
		vio_err("%s diagnose_send_event failed\n", __func__);
}
#endif
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief VPF manager stl driver intialization function;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int __init hobot_vio_stl_init(void)
{
	s32 ret = 0;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_stl *vstl;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	vstl = (struct vio_stl *) osal_kzalloc(sizeof(struct vio_stl), OSAL_KMALLOC_ATOMIC);
	if (vstl == NULL) {
		vio_err("vstl is NULL");
		return -ENOMEM;
	}

	vstl->stl_ops.stl_rback = vio_fusa_check_rback_error;
#ifdef __QNX__
	vstl->stl_ops.stl_irq_mismatch = vio_stl_irq_mismatch;
#endif
	vpf_dev->vstl = vstl;
	vio_info("%s: done\n", __func__);

	return ret;
}

#ifdef __linux__
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief VPF manager stl driver deintialization function;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_vio_stl_exit(void)
{
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	osal_kfree((void *)vpf_dev->vstl);
	vpf_dev->vstl = NULL;
	vio_info("%s: done\n", __func__);
}

module_init(hobot_vio_stl_init);
module_exit(hobot_vio_stl_exit);

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.cc>");
MODULE_DESCRIPTION("VIO STL driver");
MODULE_LICENSE("GPL v2");
#endif
