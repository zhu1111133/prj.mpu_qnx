#include <kernel/unwind.h>
#include <unw/unwind.h>
#include <kernel/thread.h>
#include <kernel/misc.h>
#include <kernel/thread_arch.h>
#include "sdei_backtrace.h"

/* coverity[misra_c_2012_rule_8_7_violation], ## violation reason SYSSW_V_8.7_01 */
uint8_t backtrace_stack[MAX_CORE_COUNT][SDEI_BACKTRACE_STACK_SIZE];
cpu_context_t optee_ctx[MAX_CORE_COUNT];


void sdei_backtrace(size_t core_pos)
{
	struct unwind_state_arm64 state = { };
	vaddr_t stack_start = thread_stack_start();
	vaddr_t stack_size = thread_stack_size();

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	state.pc = read_ctx_reg(get_gpregs_ctx(optee_ctx + core_pos), CTX_GPREG_LR);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	state.fp = read_ctx_reg(get_gpregs_ctx(optee_ctx + core_pos), CTX_GPREG_X29);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	state.sp = read_ctx_reg(get_el1_sysregs_ctx(optee_ctx + core_pos), CTX_SP_EL1);
	IMSG("%s: optee cpu %ld, pc: %lx, sp %lx, fp %lx\n",
		 __func__, core_pos, state.pc, state.sp, state.fp);

	IMSG("%s: print optee stack\n", __func__);
	print_stack_arm64(&state, stack_start, stack_size);

	/* no return */
	no_return_smc(HB_SIP_BACKTRACE_CONTROL, HB_SIP_CMD_BACKTRACE_BACK, 0, 0);
}
