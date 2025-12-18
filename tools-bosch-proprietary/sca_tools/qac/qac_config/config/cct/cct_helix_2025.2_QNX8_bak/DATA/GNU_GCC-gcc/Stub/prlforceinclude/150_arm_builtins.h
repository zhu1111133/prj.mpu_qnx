#ifndef _ARM_BUILTINS_H
#define _ARM_BUILTINS_H

#ifdef __arm__

#include <stdint.h>

/* These 6 from https://developer.arm.com/documentation/101028/0012/8--Data-processing-intrinsics */
uint32_t      __rev16(uint32_t);
unsigned long __rev16l(unsigned long);
uint64_t      __rev16ll(uint64_t);
uint32_t __rbit(uint32_t);
unsigned long __rbitl(unsigned long);
uint64_t __rbitll(uint64_t);

void __builtin_arm_cdp(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRd, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
void __builtin_arm_ldc(const unsigned int __coproc, const unsigned int __CRd, const void * __p);
void __builtin_arm_ldcl(const unsigned int __coproc, const unsigned int __CRd, const void * __p);
void __builtin_arm_stc(const unsigned int __coproc, const unsigned int __CRd, void * __p);
void __builtin_arm_stcl(const unsigned int __coproc, const unsigned int __CRd, void * __p);
void __builtin_arm_mcr(const unsigned int __coproc, const unsigned int __opc1, uint32_t __value, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
uint32_t __builtin_arm_mrc(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
void __builtin_arm_cdp2(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRd, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
void __builtin_arm_ldc2(const unsigned int __coproc, const unsigned int __CRd, const void * __p);
void __builtin_arm_ldc2l(const unsigned int __coproc, const unsigned int __CRd, const void * __p);
void __builtin_arm_stc2(const unsigned int __coproc, const unsigned int __CRd, void * __p);
void __builtin_arm_stc2l(const unsigned int __coproc, const unsigned int __CRd, void * __p);
void __builtin_arm_mcr2(const unsigned int __coproc, const unsigned int __opc1, uint32_t __value, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
uint32_t __builtin_arm_mrc2(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRn, const unsigned int __CRm, const unsigned int __opc2);
void __builtin_arm_mcrr(const unsigned int __coproc, const unsigned int __opc1, uint64_t __value, const unsigned int __CRm);
uint64_t __builtin_arm_mrrc(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRm);
void __builtin_arm_mcrr2(const unsigned int __coproc, const unsigned int __opc1, uint64_t __value, const unsigned int __CRm);
uint64_t __builtin_arm_mrrc2(const unsigned int __coproc, const unsigned int __opc1, const unsigned int __CRm);

#ifdef __ARM_FEATURE_SIMD32

typedef int32_t int16x2_t;
typedef uint32_t uint16x2_t;
typedef int32_t int8x4_t;
typedef uint32_t uint8x4_t;

int16x2_t __builtin_arm_sxtab16(int16x2_t __a, int8x4_t __b);
int16x2_t __builtin_arm_sxtb16(int8x4_t __a);
uint16x2_t __builtin_arm_uxtab16(uint16x2_t __a, uint8x4_t __b);
uint16x2_t __builtin_arm_uxtb16(uint8x4_t __a);
int8x4_t __builtin_arm_qadd8(int8x4_t __a, int8x4_t __b);
int8x4_t __builtin_arm_qsub8(int8x4_t __a, int8x4_t __b);
int8x4_t __builtin_arm_shadd8(int8x4_t __a, int8x4_t __b);
int8x4_t __builtin_arm_shsub8(int8x4_t __a, int8x4_t __b);
uint8x4_t __builtin_arm_uhadd8(uint8x4_t __a, uint8x4_t __b);
uint8x4_t __builtin_arm_uhsub8(uint8x4_t __a, uint8x4_t __b);
uint8x4_t __builtin_arm_uqadd8(uint8x4_t __a, uint8x4_t __b);
uint8x4_t __builtin_arm_uqsub8(uint8x4_t __a, uint8x4_t __b);
int16x2_t __builtin_arm_qadd16(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_qasx(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_qsax(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_qsub16(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_shadd16(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_shasx(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_shsax(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_shsub16(int16x2_t __a, int16x2_t __b);
uint16x2_t __builtin_arm_uhadd16(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uhasx(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uhsax(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uhsub16(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uqadd16(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uqasx(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uqsax(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uqsub16(uint16x2_t __a, uint16x2_t __b);
int32_t __builtin_arm_smusd(int16x2_t __a, int16x2_t __b);
int32_t __builtin_arm_smusdx(int16x2_t __a, int16x2_t __b);
uint32_t __builtin_arm_usad8(uint8x4_t __a, uint8x4_t __b);
uint32_t __builtin_arm_usada8(uint8x4_t __a, uint8x4_t __b, uint32_t __c);
int64_t __builtin_arm_smlald(int16x2_t __a, int16x2_t __b, int64_t __c);
int64_t __builtin_arm_smlaldx(int16x2_t __a, int16x2_t __b, int64_t __c);
int64_t __builtin_arm_smlsld(int16x2_t __a, int16x2_t __b, int64_t __c);
int64_t __builtin_arm_smlsldx(int16x2_t __a, int16x2_t __b, int64_t __c);
uint8x4_t __builtin_arm_sel(uint8x4_t __a, uint8x4_t __b);
int8x4_t __builtin_arm_sadd8(int8x4_t __a, int8x4_t __b);
int8x4_t __builtin_arm_ssub8(int8x4_t __a, int8x4_t __b);
uint8x4_t __builtin_arm_uadd8(uint8x4_t __a, uint8x4_t __b);
uint8x4_t __builtin_arm_usub8(uint8x4_t __a, uint8x4_t __b);
int16x2_t __builtin_arm_sadd16(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_sasx(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_ssax(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_ssub16(int16x2_t __a, int16x2_t __b);
uint16x2_t __builtin_arm_uadd16(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_uasx(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_usax(uint16x2_t __a, uint16x2_t __b);
uint16x2_t __builtin_arm_usub16(uint16x2_t __a, uint16x2_t __b);
int32_t __builtin_arm_smlad(int16x2_t __a, int16x2_t __b, int32_t __c);
int32_t __builtin_arm_smladx(int16x2_t __a, int16x2_t __b, int32_t __c);
int32_t __builtin_arm_smlsd(int16x2_t __a, int16x2_t __b, int32_t __c);
int32_t __builtin_arm_smlsdx(int16x2_t __a, int16x2_t __b, int32_t __c);
int32_t __builtin_arm_smuad(int16x2_t __a, int16x2_t __b);
int32_t __builtin_arm_smuadx(int16x2_t __a, int16x2_t __b);
int16x2_t __builtin_arm_ssat16(int16x2_t __arg, int32_t __sat);
uint16x2_t __builtin_arm_usat16(uint16x2_t __arg, uint32_t __sat);
int32_t __builtin_arm_ssat(int32_t __arg, int32_t __sat);
uint32_t __builtin_arm_usat(uint32_t __arg, uint32_t __sat);
void __builtin_sat_imm_check(int32_t __sat, int, int);
#endif /* __ARM_FEATURE_SIMD32 */

#ifdef __ARM_FEATURE_QBIT
int __builtin_arm_saturation_occurred(void);
void __builtin_arm_set_saturation(int);
#endif

int32_t __builtin_arm_qadd(int32_t __a, int32_t __b);
int32_t __builtin_arm_qsub(int32_t __a, int32_t __b);
int32_t __builtin_arm_qdbl(int32_t __x);
int32_t __builtin_arm_smlabb(int32_t __a, int32_t __b, int32_t __c);
int32_t __builtin_arm_smlatb(int32_t __a, int32_t __b, int32_t __c);
int32_t __builtin_arm_smlabt(int32_t __a, int32_t __b, int32_t __c);
int32_t __builtin_arm_smlatt(int32_t __a, int32_t __b, int32_t __c);
int32_t __builtin_arm_smlawb(int32_t __a, int32_t __b, int32_t __c);
int32_t __builtin_arm_smlawt(int32_t __a, int32_t __b, int32_t __c);
uint32_t __builtin_arm_crc32b(uint32_t __a, uint8_t __b);
uint32_t __builtin_arm_crc32h(uint32_t __a, uint16_t __b);
uint32_t __builtin_arm_crc32w(uint32_t __a, uint32_t __b);
uint32_t __builtin_arm_crc32d(uint32_t __a, uint64_t __b);
uint32_t __builtin_arm_crc32cb(uint32_t __a, uint8_t __b);
uint32_t __builtin_arm_crc32ch(uint32_t __a, uint16_t __b);
uint32_t __builtin_arm_crc32cw(uint32_t __a, uint32_t __b);
uint32_t __builtin_arm_crc32cd(uint32_t __a, uint64_t __b);

/* Based on usage in arm_acle.h (see QCT-57497)
  Some also from https://github.com/llvm-mirror/clang/blob/master/include/clang/Basic/BuiltinsARM.def
  */

 /* HINT */
void __builtin_arm_nop();
void __builtin_arm_yield();
void __builtin_arm_wfe();
void __builtin_arm_wfi();
void __builtin_arm_sev();
void __builtin_arm_sevl();
void __builtin_arm_dbg(uint32_t __a);

/* Data barrier */
void __builtin_arm_dmb(unsigned int x);
void __builtin_arm_dsb(unsigned int x);
void __builtin_arm_isb(unsigned int x);

/* Prefetch */
void __builtin_arm_prefetch(const void *ptr, unsigned int type, unsigned int locality);

/* System registers (ACLE) */
unsigned int __builtin_arm_rsr(const char *sysreg);
unsigned long long __builtin_arm_rsr64(const char *sysreg);
void *__builtin_arm_rsrp(const char *sysreg);
void __builtin_arm_wsr(const char *sysreg, unsigned int value);
void __builtin_arm_wsr64(const char *sysreg, unsigned long long value);
void __builtin_arm_wsrp(const char *sysreg, void *value);

/* Store and load exclusive */
uint64_t __builtin_arm_ldrexd(uint64_t *__a);
int __builtin_arm_strexd(uint64_t __a, uint64_t *__b);

void* __builtin_arm_ldrex(void *__a);
void* __builtin_arm_ldaex(void *__a);
int __builtin_arm_strex(void *__a, void *__b);
int __builtin_arm_stlex(void *__a, void *__b);
void __builtin_arm_clrex(void);

/* VFP */
unsigned int __builtin_arm_get_fpscr(void);
void __builtin_arm_set_fpscr(unsigned int fpscr);
float __builtin_arm_vcvtr_f(float value, int integer);
double __builtin_arm_vcvtr_d(float value, int integer);

/* End of functions from BuiltinsARM.def */

#endif /* __arm__ */

#endif /* _ARM_BUILTINS_H */
