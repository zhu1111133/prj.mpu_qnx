#ifndef _UTIL_H_
#define _UTIL_H_

#include <sys/types.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>


#define PFN_DOWN(x)	            ((x) >> PAGE_SHIFT)
#define PFN_UP(x)	            (((x) + PAGE_SIZE - 1) >> PAGE_SHIFT)
#define PFN_PHYS(x)	            ((phys_addr_t)(x) << PAGE_SHIFT)

#define offset_in_page(ptr)		((unsigned long)ptr & (PAGE_SIZE - 1))
#define virt_to_page(ptr)		((struct page *)((unsigned long)ptr & ~(PAGE_SIZE - 1)))

#define pfn_to_page(pfn)	    (struct page *)(PFN_PHYS(pfn))
#define page_to_pfn(page_num)       ((unsigned long)page_num >> PAGE_SHIFT)
#define atomic_read(v)			(*v)
#define nth_page(page_num,n)        pfn_to_page(page_to_pfn((page_num)) + (n))

//#define min(x, y)               ((x) < (y) ? (x) : (y))
//#define max(x, y)               ((x) > (y) ? (x) : (y))
#define div_u64(x, y)           ((x) / (y))

void *kmalloc_array(size_t n, size_t size, uint32_t flags);
int get_process_name_by_pid(pid_t hb_pid, char *name_buf, int name_max_len);
int32_t ion_snprintf(char *buf, size_t max_len, int32_t *written_len, const char *format, ...);
#if 0
unsigned long cmpxchg(void *ptr, unsigned long old, unsigned long new);
void cpu_relax(void);
//unsigned long __get_free_page(uint32_t gfp);
#define KSTRTOX_OVERFLOW	(1U << 31)
const char *_parse_integer_fixup_radix(const char *s, unsigned int *base);
unsigned int _parse_integer_limit(const char *s, unsigned int base, unsigned long long *res,
				  size_t max_chars);
unsigned int _parse_integer(const char *s, unsigned int base, unsigned long long *res);
#endif

static inline void cpu_relax(void)
{
	__asm__ volatile("yield" ::: "memory");
}

static inline unsigned long cmpxchg(void *ptr, unsigned long old, unsigned long new)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	volatile atomic_ulong *tmp = (volatile atomic_ulong *)ptr;
	unsigned long *p_old = &old;

	if (atomic_compare_exchange_strong(tmp, p_old, new)) {
		return old;
	} else {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return *(unsigned long *)ptr;
	}
}


#endif