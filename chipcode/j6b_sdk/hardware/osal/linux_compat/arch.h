#ifndef __LINUX_COMPAT_ARCH_H__
#define __LINUX_COMPAT_ARCH_H__
#include <stdint.h>

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define __stringify_1(x...)     #x
#define __stringify(x...)       __stringify_1(x)

#define isb()		__asm__ volatile("isb" : : : "memory")

#define read_sysreg(r) ({                                       \
        u64 __val;                                              \
        __asm__ volatile("mrs %0, " __stringify(r) : "=r" (__val)); \
        __val;                                                  \
})

#define arch_counter_enforce_ordering(val) do {                         \
        u64 tmp, _val = (val);                                          \
                                                                        \
        __asm__ volatile(                                                   \
        "       eor     %0, %1, %1\n"                                   \
        "       add     %0, sp, %0\n"                                   \
        "       ldr     xzr, [%0]"                                      \
        : "=r" (tmp) : "r" (_val));                                     \
} while (0)


static inline u64 __arch_counter_get_cntvct(void)
{
        u64 cnt;

        isb();
        cnt = read_sysreg(cntvct_el0);
        arch_counter_enforce_ordering(cnt);
        return cnt;
}

static inline u64 __arch_counter_get_cntpct(void)
{
        u64 cnt;

        isb();
        cnt = read_sysreg(cntpct_el0);
        arch_counter_enforce_ordering(cnt);
        return cnt;
}
#endif
