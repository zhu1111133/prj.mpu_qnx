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
#include <osal_log_ctx.h>

#include "hb_pd_reset_notify.h"
#include "hb_pd_notify_common.h"
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_reset_notify(uint32_t id, uint32_t event)
{
	struct arm_smccc_res res;
	int ret = 0;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret == -1) {
		osal_pr_err("scmi_smc set io_level_2 failed, errno %d\n", errno);
		return ret;
	}

	if(ret != EOK) {
		osal_pr_err("scmi_smc set io_level_2 failed, errno %d\n", errno);
		return ret;
	}
	arm_smccc_smc(J6X_SIP_PD_NOTIFY,
		(uintptr_t)RST_NOTIFY, id, event, 0, 0, 0, 0, &res);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res.a0 != 0) {
		osal_pr_err("%s: %d %d return failed with status %d\n", __func__, id, event,
		       (int32_t)res.a0);
	}

	return (int32_t)res.a0;
}
