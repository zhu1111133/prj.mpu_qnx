#include "FreeRTOS.h"
#include "task.h"
#include "osal_bitops.h"

void osal_set_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	*p |= mask;

	taskEXIT_CRITICAL(); // enable interrupt
}

void osal_clear_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	*p &= (~mask);

	taskEXIT_CRITICAL(); // enable interrupt
}

void osal_change_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	*p ^= mask;

	taskEXIT_CRITICAL(); // enable interrupt
}

int32_t osal_test_and_set_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t old;
	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	old = *p;
	*p |= mask;
	
	taskEXIT_CRITICAL(); // enable interrupt

	return (old & mask) != 0;
}

int32_t osal_test_and_clear_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t old;
	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	old = *p;
	*p &= (~mask);

	taskEXIT_CRITICAL(); // enable interrupt

	return (old & mask) != 0;
}

int32_t osal_test_and_change_bit(uint32_t nr, volatile uint64_t *p)
{
	taskENTER_CRITICAL(); // disable interrupt

	size_t old;
	size_t mask = (size_t)BIT_MASK(nr);
	p = (size_t *)p + BIT_WORD(nr);
	old = *p;
	*p ^= mask;

	taskEXIT_CRITICAL(); // enable interrupt

	return (old & mask) != 0;
}

uint64_t osal_find_first_bit(const uint64_t *addr, size_t size)
{
	return osal_cmn_find_first_bit(addr, size);
}

uint64_t osal_find_first_zero_bit(const uint64_t *addr, size_t size)
{
	return osal_cmn_find_first_zero_bit(addr, size);
}

int32_t osal_test_bit(uint32_t nr, const volatile uint64_t *p)
{
	return osal_cmn_test_bit(nr, p);
}


