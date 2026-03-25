#include <stdbool.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#include "types.h"
#include "psci.h"
#include "smccc-call.h"


/*
 * While a 64-bit OS can make calls with SMC32 calling conventions, for some
 * calls it is necessary to use SMC64 to pass or return 64-bit values.
 * For such calls PSCI_FN_NATIVE(version, name) will choose the appropriate
 * (native-width) function ID.
 */
#ifdef CONFIG_64BIT
/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02 */
#define PSCI_FN_NATIVE(version, name)	PSCI_##version##_FN64_##name
#else
/* coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02 */
#define PSCI_FN_NATIVE(version, name)	PSCI_##version##_FN_##name
#endif

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief PSCI send function
 *
 * @param[in] function_id: psci function index.
 * @param[in] arg0: argument 0.
 * @param[in] arg1: argument 1.
 * @param[in] arg2: argument 2.
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static unsigned long invoke_psci_fn(unsigned long function_id,
		     unsigned long arg0, unsigned long arg1,
		     unsigned long arg2)
{
	struct arm_smccc_res res;
	int ret = 0;

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		printf("ThreadCtl errno %d\n", errno);
		return 0UL;
	}

	arm_smccc_smc(function_id, arg0, arg1, arg2, 0, 0, 0, 0, &res);

	/* coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02 */
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_NONE);
	if(ret != EOK) {
		printf("ThreadCtl errno %d\n", errno);
		return 0UL;
	}

	return res.a0;
}

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief Board poweroff psci function
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
void psci_sys_poweroff(void)
{
	invoke_psci_fn(PSCI_0_2_FN_SYSTEM_OFF, 0, 0, 0);
}

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief Board reboot psci function
 *
 * @param[in] rebootmode: the reboot mode.
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
int psci_sys_reset(uint32_t rebootmode)
{
	static bool psci_system_reset2_supported = false;
	if ((rebootmode == (uint32_t)REBOOT_WARM || rebootmode == (uint32_t)REBOOT_SOFT) &&
	    psci_system_reset2_supported) {
		/*
		 * reset_type[31] = 0 (architectural)
		 * reset_type[30:0] = 0 (SYSTEM_WARM_RESET)
		 * cookie = 0 (ignored by the implementation)
		 */
		/* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01 */
		invoke_psci_fn(PSCI_FN_NATIVE(1_1, SYSTEM_RESET2), 0, 0, 0);
	} else {
		invoke_psci_fn(PSCI_0_2_FN_SYSTEM_RESET, 0, 0, 0);
	}

	return 0;
}

/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02 */
void cpu_resume(void)
{
	printf("CPU resume\n");
}

/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02 */
void psci_system_suspend(void)
{
	int32_t ret;
	phys_addr_t addr;

	ret = mem_offset64(cpu_resume, NOFD, 1, (off64_t *)&addr, NULL);
	if (ret != 0) {
		printf("failed to get phy addr with %d\n", ret);
	}

	/* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01 */
	invoke_psci_fn(PSCI_FN_NATIVE(1_0, SYSTEM_SUSPEND), addr, 0, 0);
}
