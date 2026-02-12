#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#include <osal_debug.h>
#include "hb_shutdown_int.h"
#include "hb_powman.h"

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_on	= HB_PM_STATE_ON;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_suspend	= HB_PM_STATE_SUSPEND;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static hb_pm_state_t pm_state_error	= HB_PM_STATE_ERROR;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static hb_pm_state_t *pm_states_list[]	= { &pm_state_on, &pm_state_suspend, &pm_state_error, NULL };

static int32_t hb_shutdown_state_check(struct hb_powman *powman)
{
	unsigned req_num;
	void **allowed_list[sizeof(pm_states_list) / sizeof(pm_states_list[0])];
	void **mode;
	int32_t status;

	status = hb_powman_get_allowed_modes(powman, &req_num, allowed_list);
	if(status != 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "get_allowed_modes failed with %d\n", status);
		return status;
	}

	mode = allowed_list[0];

	if(mode == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "no valid allowed modes\n");
		return -EFAULT;
	}
	if (mode == (void **)&pm_state_suspend) {
		HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "all device suspended\n");
		return 0;
	}
	if (mode == (void **)&pm_state_error) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "some device in error state\n");
		return -EFAULT;
	}

	return -1;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_shutdown_notify_system(void)
{
	struct hb_powman *powman;
	int32_t ret;
	uint32_t timeout = 5000;

	// Must do jobs on core0
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)BIT(0));

	powman = hb_powman_create("hb_shutdown", "hb_shutdown", "generic", (void ***)pm_states_list, 1, (void *)pm_states_list[0]);
	if (powman == NULL) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_create failed\n");
		return -1;
	}

	ret = hb_powman_connect(powman);
	if (ret) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "hb_powman_connect failed\n");
		return ret;
	}

	HB_PM_PRINTF(HB_POWMAN_LOG_DBG, "Client registered to PM server.\n");

	ret = hb_powman_set_current_mode(powman, 1, (void **)&pm_state_suspend);
	if (ret != 0) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "powman_mode_set failed with %d\n", ret);
	}

	while (timeout > 0U) {
		ret = hb_shutdown_state_check(powman);
		if (ret == 0 || ret == -EFAULT) {
			break;
		}

		timeout--;
		osal_msleep(10);
	}

	if (timeout == 0U) {
		HB_PM_PRINTF(HB_POWMAN_LOG_ERR, "devices suspend timeout!!!!!!!!!!!!!!!!!!!\n");
		ret = -ETIMEDOUT;
	}


	hb_powman_disconnect(powman);
	hb_powman_destroy(powman);

	return ret;
}
