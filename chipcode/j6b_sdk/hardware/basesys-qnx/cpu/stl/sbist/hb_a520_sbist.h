#ifndef DRIVERS_HOBOT_A520_SBIST_H_
#define DRIVERS_HOBOT_A520_SBIST_H_

#include <hobot_diag_id.h>
#include <hobot_diag.h>

#define NR_A520_CPUS					4U

#define HB_SIP_DIAG_CPU_SBIST				0x82000020

#define	INJECT_EVENT					0
#define	OOR_EVENT					1
#define	ONL_EVENT					2

#define A520_SBIST_EVENT_ID				(uint16_t)EventId_SelfcheckFail
#define A520_BASE_MODULE_ID				(uint16_t)ModuleId_Subsysreg20

#define MAX_CASE_NUM					76
#define MIN_CASE_NUM					0

#define CPU_POLLING_INTERVAL				100
#define CPU_POLLING_MAX					2000
#define CPU_POLLING_MIN					100

#define CPU_SBIST_EXECUTE_MAX				100
#define NS_TO_US					1000
#define US_TO_S						1000000

#define CORE_MAX_NUM					4U

typedef struct cpubist_info {
	osal_thread_t manager_thread;
	osal_thread_t sbist_thread[CORE_MAX_NUM];
	osal_complete_t sbist_complete[CORE_MAX_NUM];
	int32_t case_start;
	int32_t case_end;
	int32_t is_disabled;
	int32_t interval;
} cpusbist_info_t;

#endif