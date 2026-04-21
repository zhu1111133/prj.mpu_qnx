#include "hobot_diag.h"
#include "hobot_lpwm_stl.h"
#include "hobot_lpwm_hw_reg.h"
static uint32_t g_reg_mask = 0U;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason SYSSW_V_8.9_01
static struct platform_device *g_pdevs;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t lpwm_fusa_reg_init()
{
	int32_t ret = LPWM_RET_OK, i;
	lpwm_stl_info(NULL, "lpwm fusa reg init \n");

	/* Unlock password */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
	ret |= regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x95F2D303);
	for (i = 0; (uint32_t)i < LPWM_INUM; i++) {
		/*open irq mask*/
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		ret |= regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(core_id), BIT(core_id));

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		ret |= regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, BIT(core_id), 0);
		g_reg_mask |=  BIT(core_id);

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		ret |= regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(apb_id), BIT(apb_id));

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		ret |= regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, BIT(apb_id), 0);
		g_reg_mask |=  BIT(apb_id);

		core_id++;
		apb_id++;
		if(core_id == CORE_BEGIN_BIT + LPWM_INUM)
			core_id = CORE_BEGIN_BIT;
		if(apb_id == APB_BEGIN_BIT + LPWM_INUM)
			apb_id = APB_BEGIN_BIT;
	}
	/* Lock password */
	regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x0);
	return ret;
}

/** @Requirement ID {SYSSW-S61E04C01-0061} */
int32_t lpwm_fusa_periodic_check_cb(void *data, struct diag_cb_info *cb_info)
{

	uint32_t mask = 0;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, &mask);
	if ((mask & g_reg_mask)) {
		lpwm_stl_err(NULL, "lpwm_periodic check fail 0x%08x, reg mask 0x%08x\n", mask, g_reg_mask);
		*(uint32_t *)&payload = mask;
		(void)diag_send_event_software_payload(cb_info->module_id, (uint16_t)EventId_MaskRegErr, 
				(uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
		return DIAG_PERIODIC_CHECK_MASK_INVALID;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],	## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_01
int32_t hobot_lpwm_stl_init(void)
{
	g_pdevs = qnx_drv_register_device(NULL, "hobot,lpwm-stl", lpwm_stl_probe);
	if (g_pdevs == NULL) {
		vio_err("%s failed\n", __func__);
		return -ENODEV;
	}
	return 0;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],	## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_01
int32_t hobot_lpwm_stl_exit(void)
{
	int32_t ret;

	/* report remove start status */
	lpwm_stl_report_status(STL_REMOVE_START);

	ret = lpwm_fusa_func_unregister();
	if (ret != LPWM_RET_OK)
		return -EINVAL;

	/* report remove start status */
	lpwm_stl_report_status(STL_REMOVE_END);

	osal_free(lpwm_kfifo_buffer);
	lpwm_kfifo_buffer = NULL;

	lpwm_stl_info(NULL, "Remove done\n");
	return LPWM_RET_OK;
}