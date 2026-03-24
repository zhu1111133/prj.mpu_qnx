#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <sys/mman.h>
#include <osal.h>
#include <aarch64/inout.h>
#include <of_fdt.h>

#include "hb_pd_notify_common.h"
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_gpio_notify(uint32_t gate)
{
	struct arm_smccc_res res;
	int32_t delay_ms;
	int ret = 0;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret == -1) {
		osal_pr_err("scmi_smc set io_level_2 failed, errno %d\n", errno);
		return ret;
	}
	arm_smccc_smc(HB_SIP_PM_CONTROL, gate, 0, 0, 0, 0, 0, 0, &res);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.a1 != 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		delay_ms = res.a1 / 1000;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		osal_msleep(delay_ms);
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);
	 //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.a0 != 0) {
		osal_pr_err("%s: gate:[%d] return failed with status %d\n", __func__, gate,
		       (int32_t)res.a0);
	}

	return (int32_t)res.a0;
}
