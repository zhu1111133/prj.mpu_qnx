#ifndef SDEI_BACKTRACE_H
#define SDEI_BACKTRACE_H

#include <stdint.h>

/*******************************************************************************
 * Constants that allow assembler code to access members of and the 'gp_regs'
 * structure at their correct offsets.
 ******************************************************************************/
#define CTX_GPREGS_OFFSET	U(0x0)
#define CTX_GPREG_X0		U(0x0)
#define CTX_GPREG_X1		U(0x8)
#define CTX_GPREG_X2		U(0x10)
#define CTX_GPREG_X3		U(0x18)
#define CTX_GPREG_X4		U(0x20)
#define CTX_GPREG_X5		U(0x28)
#define CTX_GPREG_X6		U(0x30)
#define CTX_GPREG_X7		U(0x38)
#define CTX_GPREG_X8		U(0x40)
#define CTX_GPREG_X9		U(0x48)
#define CTX_GPREG_X10		U(0x50)
#define CTX_GPREG_X11		U(0x58)
#define CTX_GPREG_X12		U(0x60)
#define CTX_GPREG_X13		U(0x68)
#define CTX_GPREG_X14		U(0x70)
#define CTX_GPREG_X15		U(0x78)
#define CTX_GPREG_X16		U(0x80)
#define CTX_GPREG_X17		U(0x88)
#define CTX_GPREG_X18		U(0x90)
#define CTX_GPREG_X19		U(0x98)
#define CTX_GPREG_X20		U(0xa0)
#define CTX_GPREG_X21		U(0xa8)
#define CTX_GPREG_X22		U(0xb0)
#define CTX_GPREG_X23		U(0xb8)
#define CTX_GPREG_X24		U(0xc0)
#define CTX_GPREG_X25		U(0xc8)
#define CTX_GPREG_X26		U(0xd0)
#define CTX_GPREG_X27		U(0xd8)
#define CTX_GPREG_X28		U(0xe0)
#define CTX_GPREG_X29		U(0xe8)
#define CTX_GPREG_LR		U(0xf0)
#define CTX_GPREG_SP_EL0	U(0xf8)
#define CTX_GPREGS_END		U(0x100)

/*******************************************************************************
 * Constants that allow assembler code to access members of and the 'el3_state'
 * structure at their correct offsets. Note that some of the registers are only
 * 32-bits wide but are stored as 64-bit values for convenience
 ******************************************************************************/
#define CTX_EL3STATE_OFFSET	(CTX_GPREGS_OFFSET + CTX_GPREGS_END)
#define CTX_SCR_EL3		U(0x0)
#define CTX_ESR_EL3		U(0x8)
#define CTX_RUNTIME_SP		U(0x10)
#define CTX_SPSR_EL3		U(0x18)
#define CTX_ELR_EL3		U(0x20)
#define CTX_PMCR_EL0		U(0x28)
#define CTX_IS_IN_EL3		U(0x30)
#define CTX_CPTR_EL3		U(0x38)
#define CTX_ZCR_EL3		U(0x40)
#define CTX_EL3STATE_END	U(0x50) /* Align to the next 16 byte boundary */

/*******************************************************************************
 * Constants that allow assembler code to access members of and the
 * 'el1_sys_regs' structure at their correct offsets. Note that some of the
 * registers are only 32-bits wide but are stored as 64-bit values for
 * convenience
 ******************************************************************************/
#define CTX_EL1_SYSREGS_OFFSET	(CTX_EL3STATE_OFFSET + CTX_EL3STATE_END)
#define CTX_SPSR_EL1		U(0x0)
#define CTX_ELR_EL1		U(0x8)
#define CTX_SCTLR_EL1		U(0x10)
#define CTX_TCR_EL1		U(0x18)
#define CTX_CPACR_EL1		U(0x20)
#define CTX_CSSELR_EL1		U(0x28)
#define CTX_SP_EL1		U(0x30)
#define CTX_ESR_EL1		U(0x38)
#define CTX_TTBR0_EL1		U(0x40)
#define CTX_TTBR1_EL1		U(0x48)
#define CTX_MAIR_EL1		U(0x50)
#define CTX_AMAIR_EL1		U(0x58)
#define CTX_ACTLR_EL1		U(0x60)
#define CTX_TPIDR_EL1		U(0x68)
#define CTX_TPIDR_EL0		U(0x70)
#define CTX_TPIDRRO_EL0		U(0x78)
#define CTX_PAR_EL1		U(0x80)
#define CTX_FAR_EL1		U(0x88)
#define CTX_AFSR0_EL1		U(0x90)
#define CTX_AFSR1_EL1		U(0x98)
#define CTX_CONTEXTIDR_EL1	U(0xa0)
#define CTX_VBAR_EL1		U(0xa8)

#define DWORD_SHIFT		U(3)

typedef struct gp_regs {
	uint64_t ctx_regs[((0x100U) >> (3U))];
} __attribute__((__aligned__(16))) gp_regs_t;

typedef struct el1_sysregs {
	uint64_t ctx_regs[((0xE0U) >> (3U))];
} __attribute__((__aligned__(16))) el1_sysregs_t;

typedef struct el3_state {
	uint64_t ctx_regs[((0x50U) >> (3U))];
} __attribute__((__aligned__(16))) el3_state_t;

typedef struct cve_2018_3639 {
	uint64_t ctx_regs[((0x10U) >> (3U))];
} __attribute__((__aligned__(16))) cve_2018_3639_t;

/*
 * Macros to access members of any of the above structures using their
 * offsets
 */
#define read_ctx_reg(ctx, offset)	((ctx)->ctx_regs[(offset) >> DWORD_SHIFT])
#define write_ctx_reg(ctx, offset, val) \
		(((ctx)->ctx_regs[(offset) >> DWORD_SHIFT]) = (uint64_t) (val))

typedef struct cpu_context {
	gp_regs_t gpregs_ctx;
	el3_state_t el3state_ctx;
	el1_sysregs_t el1_sysregs_ctx;
// #if CTX_INCLUDE_EL2_REGS
// 	el2_sysregs_t el2_sysregs_ctx;
// #endif
// #if CTX_INCLUDE_FPREGS
// 	fp_regs_t fpregs_ctx;
// #endif
	cve_2018_3639_t cve_2018_3639_ctx;
// #if CTX_INCLUDE_PAUTH_REGS
// 	pauth_t pauth_ctx;
// #endif
} cpu_context_t;

/* Macros to access members of the 'cpu_context_t' structure */
#define get_el3state_ctx(h)	(&((cpu_context_t *) h)->el3state_ctx)
// #if CTX_INCLUDE_FPREGS
// # define get_fpregs_ctx(h)	(&((cpu_context_t *) h)->fpregs_ctx)
// #endif
#define get_el1_sysregs_ctx(h)	(&((cpu_context_t *) h)->el1_sysregs_ctx)
// #if CTX_INCLUDE_EL2_REGS
// # define get_el2_sysregs_ctx(h)	(&((cpu_context_t *) h)->el2_sysregs_ctx)
// #endif
#define get_gpregs_ctx(h)	(&((cpu_context_t *) h)->gpregs_ctx)
#define get_cve_2018_3639_ctx(h)	(&((cpu_context_t *) h)->cve_2018_3639_ctx)
// #if CTX_INCLUDE_PAUTH_REGS
// # define get_pauth_ctx(h)	(&((cpu_context_t *) h)->pauth_ctx)
// #endif

#define HB_SIP_BACKTRACE_CONTROL 0x82000021
#define HB_SIP_CMD_BACKTRACE_INIT 0x02
#define HB_SIP_CMD_BACKTRACE_BACK 0x03

#define MAX_CORE_COUNT               16
#define SDEI_BACKTRACE_STACK_SIZE    0x1000
extern uint8_t backtrace_stack[MAX_CORE_COUNT][SDEI_BACKTRACE_STACK_SIZE];
extern cpu_context_t optee_ctx[MAX_CORE_COUNT];

void sdei_backtrace(size_t core_pos);
/* coverity[misra_c_2012_rule_8_6_violation], ## violation reason SYSSW_V_8.6_01 */
void sdei_backtrace_entry(void);
/* coverity[misra_c_2012_rule_8_6_violation], ## violation reason SYSSW_V_8.6_01 */
void no_return_smc(unsigned long func_id, unsigned long a1,
			 unsigned long a2, unsigned long a3);

#endif /* SDEI_BACKTRACE_H */
