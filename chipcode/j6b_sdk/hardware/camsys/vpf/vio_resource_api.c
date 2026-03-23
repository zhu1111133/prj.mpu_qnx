
/**
 * @file: vio_pm_api.c
 * @
 * @NO{S090E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_node_api.h"
#include "hobot_vpf_manager.h"
#include "vio_resource_api.h"

#define recovery_time_gap (5000000ULL) //ns
/**
 * Purpose: vps module name
 * Value: NA
 * Range: vio_chain_api.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char* vps_module_name[] = {
    "vin",
    "isp",
    "ynr",
    "pym",
    "gdc",
    "sth",
    "codec",
    "idu",
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
static struct camsys_ip_info g_cam_ip_info = {
	"J6E",
	{
		{1, 1, 0, 1, 1, 1, 0, 0},
		{1, 1, 1, 1, 0, 0, 0, 0},
	}
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
static struct camsys_ip_info g_cam_ip_info = {
    "J6P",
    {
        {1, 1, 1, 1, 1, 1, 0, 0},
        {1, 1, 1, 1, 1, 0, 0, 0},
        {1, 1, 1, 1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 0, 0, 0},
    }
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
static struct camsys_ip_info g_cam_ip_info = {
    "J6B",
    {
        {1, 1, 0, 1, 1, 0, 0, 0},
    }
};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
static struct camsys_ip_info g_cam_ip_info = {
	"J6E",
	{
		{1, 1, 0, 1, 1, 1, 0, 0},
		{1, 1, 1, 1, 0, 0, 0, 0},
	}
};
#endif

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get module name by module id;
 * @param[in] module_id: module id;;
 * @retval char string pointer
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
char *vio_get_ip_name(u32 module_id)
{
    return vps_module_name[module_id];
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
struct camsys_ip_info *vio_get_camsys_info(void)
{
    return &g_cam_ip_info;
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Enable clock;
 * @param[in] *name: clock name;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_clk_enable(const char *name)
{
	s32 ret = 0;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_clk_enable != NULL)
		ret = camsys_cops->cam_clk_enable(name);

    return ret;
}
EXPORT_SYMBOL(vio_clk_enable);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Disable clock;
 * @param[in] *name: clock name;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_clk_disable(const char *name)
{
	s32 ret = 0;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_clk_disable != NULL)
		ret = camsys_cops->cam_clk_disable(name);

    return ret;
}
EXPORT_SYMBOL(vio_clk_disable);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Set clock frequence;
 * @param[in] *name: clock name;
 * @param[in] frequency: frequence value;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_set_clk_rate(const char *name, u64 frequency)
{
    s32 ret = 0;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_clk_set_rate != NULL)
		ret = camsys_cops->cam_clk_set_rate(name, frequency);

    return ret;
}
EXPORT_SYMBOL(vio_set_clk_rate);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get clock frequence;
 * @param[in] *name: clock name;
 * @retval frequence value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u64 vio_get_clk_rate(const char *name)
{
    u64 frequency = 0;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_clk_get_rate != NULL)
		frequency = camsys_cops->cam_clk_get_rate(name);

    return frequency;
}
EXPORT_SYMBOL(vio_get_clk_rate);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief IP reset function;
 * @param[in] module_id: module id of ip;
 * @param[in] cfg: reset config;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_reset_module(u32 module_id, u32 cfg)
{
	s32 ret;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->ip_reset_func != NULL) {
		ret = camsys_cops->ip_reset_func(module_id, cfg);
		if (ret < 0)
			vio_err("%s: module_id %d failed\n", __func__, module_id);
	}
}
EXPORT_SYMBOL(vio_reset_module);/*PRQA S 0605,0307*/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 vio_get_hw_id(u32 alias_id)
{
	u32 hw_id;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_get_hw_id != NULL) {
		hw_id = camsys_cops->cam_get_hw_id(alias_id);
	} else {
		hw_id = alias_id;
	}

	return hw_id;
}
EXPORT_SYMBOL(vio_get_hw_id);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 vio_get_alias_id(u32 hw_id)
{
	u32 alias_id;
	struct camsys_interface_ops *camsys_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	camsys_cops = (struct camsys_interface_ops *) vpf_dev->sys_cops[COPS_1].cops;
	if (camsys_cops->cam_get_alias_id != NULL) {
		alias_id = camsys_cops->cam_get_alias_id(hw_id);
	} else {
		alias_id = hw_id;
	}

	return alias_id;
}
EXPORT_SYMBOL(vio_get_alias_id);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Power up and enable clock;
 * @param[in] *vresource: point to struct vio_hw_resource instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_hw_resource_get(struct vio_hw_resource *vresource)
{
	s32 ret = 0;

	if (vresource == NULL)
		return 0;

	ret = vio_hw_resource_get_os(vresource);

	return ret;
}
EXPORT_SYMBOL(vio_hw_resource_get);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Power down and disable clock;
 * @param[in] *vresource: point to struct vio_hw_resource instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_hw_resource_put(struct vio_hw_resource *vresource)
{
	s32 ret = 0;

	if (vresource == NULL)
		return 0;

	(void)vio_hw_resource_put_os(vresource);

    return ret;
}
EXPORT_SYMBOL(vio_hw_resource_put);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Do reset operation;
 * @param[in] module_id: module id;
 * @param[in] hw_id: hardware id;
 * @param[in] *name: reset name;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_reset_control(u32 module_id, u32 hw_id, const char *name)
{
	s32 ret;

	if (module_id >= MODULE_NUM) {
		vio_err("%s: module_id %d beyond [0, %d]\n", __func__, module_id, MODULE_NUM);
		return -EFAULT;
	}

	if (hw_id >= MAX_HW_ID) {
		vio_err("%s: hw_id %d beyond [0, %d]\n", __func__, hw_id, MAX_HW_ID);
		return -EFAULT;
	}

	if (name == NULL) {
		vio_err("%s: name = NULL\n", __func__);
		return -EFAULT;
	}

	ret = vio_reset_control_os(module_id, hw_id, name);

	return ret;
}
EXPORT_SYMBOL(vio_reset_control);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get clock frequence;
 * @param[in] module_id: module id;
 * @param[in] hw_id: hardware id;
 * @param[in] *name: clock name;
 * @retval frequence value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
u64 vio_hw_get_clk_gate(u32 module_id, u32 hw_id, const char *name)
{
	u64 frequency = 0;

	if (module_id >= MODULE_NUM) {
		vio_err("%s: module_id %d beyond [0, %d]\n", __func__, module_id, MODULE_NUM);
		return frequency;
	}

	if (hw_id >= MAX_HW_ID) {
		vio_err("%s: hw_id %d beyond [0, %d]\n", __func__, hw_id, MAX_HW_ID);
		return frequency;
	}

	if (name == NULL) {
		vio_err("%s: name = NULL\n", __func__);
		return frequency;
	}

	frequency = vio_hw_get_clk_gate_os(module_id, hw_id, name);

	return frequency;
}
EXPORT_SYMBOL(vio_hw_get_clk_gate);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whether current chain do global recovery or not;
 * @param[in] *vchain: point to struct vio_chain instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vio_check_recovery_policy(struct vio_chain *vchain)
{
	u32 notify_flag = 0;
	u64 flags = 0;
	struct vio_recovery_mgr *rec_mgr;
	struct vio_node *vnode;

	rec_mgr = &vchain->rec_mgr;
	vio_e_barrier_irqs(rec_mgr, flags);
	if (rec_mgr->rec_policy == 0u) {
		rec_mgr->rec_policy = 1u;
		rec_mgr->notify_time = 0ULL;
		rec_mgr->recovery_flag = 0u;
		vnode = vio_get_vnode(vchain->id, VIN_MODULE);
		if (vnode != NULL) {
			notify_flag = 1u << VIN_MODULE;
			vnode = vnode->next;
			while (vnode != NULL && osal_test_bit((u32)VIO_NODE_OTF_MODE, &vnode->state)) {
				if (vnode->set_recovery != NULL) {
					rec_mgr->notify_flag = notify_flag;
					rec_mgr->recovery_flag |= (u32)1u << vnode->id;
				}
				vnode = vnode->next;
			}
			vio_dbg("%s: notify_flag 0x%x, recovery_flag 0x%x\n", __func__,
				rec_mgr->notify_flag, rec_mgr->recovery_flag);
		}
	}
	vio_x_barrier_irqr(rec_mgr, flags);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static u8 vio_check_do_recovery(struct vio_chain *vchain, u32 module_id)
{
	u64 flags = 0;
	u64 diff_time;
	u8 do_recovery = 0;
	struct vio_recovery_mgr *rec_mgr;

	rec_mgr = &vchain->rec_mgr;
	vio_e_barrier_irqs(rec_mgr, flags);
	if (rec_mgr->cur_notify == (u32)1u << module_id)
		vio_warn("[S%d] invalid notify 0x%x, expect notify_flag 0x%x",
			vchain->id, rec_mgr->cur_notify, rec_mgr->notify_flag);

	if (rec_mgr->notify_time != 0u) {
		diff_time = osal_time_get_ns() - rec_mgr->notify_time;
		if (diff_time >= recovery_time_gap) {
			vio_warn("notify gap is too much, drop last notify 0x%x.", rec_mgr->cur_notify);
			rec_mgr->cur_notify = 0u;
		}
	}

	rec_mgr->cur_notify |= (u32)1u << module_id;
	if (rec_mgr->cur_notify == rec_mgr->notify_flag) {
		rec_mgr->cur_notify = 0;
		rec_mgr->notify_time = 0ULL;
		do_recovery = 1u;
	} else {
		rec_mgr->notify_time = osal_time_get_ns();
	}
	vio_x_barrier_irqr(rec_mgr, flags);

	return do_recovery;
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call recovery function;
 * @param[in] *vnode: piont to struct vio_node instance;
 * @param[in] event: event type;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_notify_recovery(struct vio_node *vnode, enum vio_err_type event)
{
	u8 do_recovery = 0;
	struct vio_chain *vchain;
	struct vio_recovery_mgr *rec_mgr;
	struct vio_node *tmp_vnode;

	if (vnode == NULL) {
		vio_err("%s: vnode is NULL\n", __func__);
		return 0;
	}

	vchain = vnode->vchain;
	if (vchain == NULL)
		return 0;

	vio_check_recovery_policy(vchain);

	rec_mgr = &vchain->rec_mgr;
	if (rec_mgr->notify_flag == 0u ||
		((rec_mgr->notify_flag != ((u32)1u << VIN_MODULE)) && event == VIO_WIDTH_ERR))
		return 0;

	do_recovery = vio_check_do_recovery(vchain, vnode->id);
	if (do_recovery == 1u) {
		tmp_vnode = vnode->next;
		while (tmp_vnode != NULL) {
			if ((rec_mgr->recovery_flag & (u32)1u << tmp_vnode->id) != 0u &&
				tmp_vnode->set_recovery != NULL)
				tmp_vnode->set_recovery(tmp_vnode);
			tmp_vnode = tmp_vnode->next;
		}
	}
	vio_dbg("[S%d][%s] %s notify_flag 0x%x, event %d",
		vchain->id, vnode->name, __func__, rec_mgr->notify_flag, event);

	return 1;
}
EXPORT_SYMBOL(vio_notify_recovery);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Recovery done function;
 * @param[in] *vnode: piont to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_recovery_done(struct vio_node *vnode)
{
	u64 flags = 0;
	struct vio_chain *vchain;
	struct vio_recovery_mgr *rec_mgr;
	struct vio_node *tmp_vnode;

	if (vnode == NULL) {
		vio_err("%s: vnode is NULL\n", __func__);
		return;
	}

	vchain = vnode->vchain;
	if (vchain == NULL)
		return;

	rec_mgr = &vchain->rec_mgr;
	if (rec_mgr->rec_policy == 1u) {
		vio_e_barrier_irqs(rec_mgr, flags);
		rec_mgr->cur_recovery |= (u32)1u << vnode->id;
		if (rec_mgr->cur_recovery == rec_mgr->recovery_flag) {
			rec_mgr->cur_recovery = 0;
			tmp_vnode = vio_get_vnode(vchain->id, VIN_MODULE);
			if (tmp_vnode != NULL && tmp_vnode->enable_input != NULL)
				tmp_vnode->enable_input(tmp_vnode);
		}
		vio_x_barrier_irqr(rec_mgr, flags);
	}
	vio_info("[S%d][%s] %s cur_recovery 0x%x, recovery_flag %d",
		vchain->id, vnode->name, __func__, rec_mgr->cur_recovery, rec_mgr->recovery_flag);
}
EXPORT_SYMBOL(vio_recovery_done);/*PRQA S 0605,0307*/
