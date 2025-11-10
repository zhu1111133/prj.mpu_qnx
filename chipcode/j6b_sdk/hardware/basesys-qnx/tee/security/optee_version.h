#ifndef OPTEE_VERSION_H
#define OPTEE_VERSION_H

#ifdef __linux__
#include <linux/types.h>
#endif

#ifdef __QNX__
#include <osal.h>

struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};
struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void __arm_smccc_smc(unsigned long a0, unsigned long a1,
            unsigned long a2, unsigned long a3, unsigned long a4,
            unsigned long a5, unsigned long a6, unsigned long a7,
            struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)
#endif

#define OPTEE_VERSION "version_optee"
#define OPTEE_SMC_CALL_GET_OS_REVISION 0xb2000001

struct optee_smc_call_get_os_revision_result {
	unsigned long major;
	unsigned long minor;
	unsigned long build_id;
	unsigned long reserved1;
};

int optee_version_init(void);
void optee_version_exit(void);

#endif /* OPTEE_VERSION_H */
