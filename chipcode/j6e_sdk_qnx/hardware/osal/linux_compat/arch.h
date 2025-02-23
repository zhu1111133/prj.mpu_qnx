
#include <stdint.h>

#define __stringify_1(x...)     #x
#define __stringify(x...)       __stringify_1(x)

#define isb()		asm volatile("isb" : : : "memory")

#define read_sysreg(r) ({                                       \
        u64 __val;                                              \
        asm volatile("mrs %0, " __stringify(r) : "=r" (__val)); \
        __val;                                                  \
})

#define arch_counter_enforce_ordering(val) do {                         \
        u64 tmp, _val = (val);                                          \
                                                                        \
        asm volatile(                                                   \
        "       eor     %0, %1, %1\n"                                   \
        "       add     %0, sp, %0\n"                                   \
        "       ldr     xzr, [%0]"                                      \
        : "=r" (tmp) : "r" (_val));                                     \
} while (0)



static inline u64 __arch_counter_get_cntpct(void)
{
        u64 cnt;

        isb();
        cnt = read_sysreg(cntpct_el0);
        arch_counter_enforce_ordering(cnt);
        return cnt;
}

