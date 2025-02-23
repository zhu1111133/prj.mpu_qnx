#ifndef __OSAL_BITOPS_H__
#define __OSAL_BITOPS_H__

static inline void osal_set_bit(uint32_t nr, volatile uint64_t *p) {return;}
static inline void osal_clear_bit(uint32_t nr, volatile uint64_t *p) {return;}
static inline void osal_change_bit(uint32_t nr, volatile uint64_t *p) {return;}
static inline bool osal_test_and_set_bit(uint32_t nr, volatile uint64_t *p) {return 0;}
static inline bool osal_test_and_clear_bit(uint32_t nr, volatile uint64_t *p) {return 0;}
static inline bool osal_test_bit(uint32_t nr, const volatile uint64_t *p) {return 0;}
static inline bool osal_test_and_change_bit(uint32_t nr, volatile uint64_t *p) {return 0;}
static inline size_t osal_find_first_bit(const uint64_t *addr, size_t size) {return 0;}
static inline size_t osal_find_first_zero_bit(const uint64_t *addr, size_t size) {return 0;}

#endif //__OSAL_BITOPS_H__
