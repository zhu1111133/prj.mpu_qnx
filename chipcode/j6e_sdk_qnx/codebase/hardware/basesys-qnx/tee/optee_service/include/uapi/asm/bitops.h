/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright 1995, Russell King.
 * Various bits and pieces copyrights include:
 *  Linus Torvalds (test_bit).
 * Big endian support: Copyright 2001, Nicolas Pitre
 *  reworked by rmk.
 *
 * bit 0 is the LSB of an "uint64_t" quantity.
 *
 * Please note that the code in this file should never be included
 * from user space.  Many of these are not implemented in assembler
 * since they would be too costly.  Also, they require privileged
 * instructions (which are not available from user mode) to ensure
 * that they are atomic.
 */

#ifndef __ASM_ARM_BITOPS_H
#define __ASM_ARM_BITOPS_H

#include <stdint.h>
#include <sys/neutrino.h>

#define CONFIG_64BIT

#ifdef CONFIG_64BIT
#define BITS_PER_LONG 64
#else
#define BITS_PER_LONG 32
#endif /* CONFIG_64BIT */


#define BIT(nr)			(1UL << (nr))
#define BIT_ULL(nr)		(1ULL << (nr))
#define BIT_MASK(nr)		(1UL << ((nr) % BITS_PER_LONG))
#define BIT_WORD(nr)		((nr) / BITS_PER_LONG)
#define BIT_ULL_MASK(nr)	(1ULL << ((nr) % BITS_PER_LONG_LONG))
#define BIT_ULL_WORD(nr)	((nr) / BITS_PER_LONG_LONG)
#define BITS_PER_BYTE		8

/*
 * These functions are the basis of our bit ops.
 *
 * First, the atomic bitops. These use native endian.
 */
static inline void ____atomic_set_bit(unsigned int bit, volatile uint64_t *p)
{
	uint64_t mask = BIT_MASK(bit);
	intrspin_t spin;

	memset(&spin, 0, sizeof(spin));


	p += BIT_WORD(bit);

	InterruptLock(&spin);
	*p |= mask;
	InterruptUnlock(&spin);
}

static inline void ____atomic_clear_bit(unsigned int bit, volatile uint64_t *p)
{
	uint64_t mask = BIT_MASK(bit);

	intrspin_t spin;
	memset(&spin, 0, sizeof(spin));

	p += BIT_WORD(bit);

	InterruptLock(&spin);

	*p &= ~mask;
	InterruptUnlock(&spin);
}

static inline int
____atomic_test_and_set_bit(unsigned int bit, volatile uint64_t *p)
{
	unsigned int res;
	uint64_t mask = BIT_MASK(bit);

	intrspin_t spinlock;
	memset(&spinlock, 0, sizeof( spinlock ) );

	p += BIT_WORD(bit);

	InterruptLock(&spinlock);
	res = *p;
	*p = res | mask;
	InterruptUnlock(&spinlock);

	return (res & mask) != 0;
}

static inline int
____atomic_test_and_clear_bit(unsigned int bit, volatile uint64_t *p)
{
	unsigned int res;
	uint64_t mask = BIT_MASK(bit);

	intrspin_t spinlock;
	memset(&spinlock, 0, sizeof(spinlock));

	p += BIT_WORD(bit);

	InterruptLock(&spinlock);

	res = *p;
	*p = res & ~mask;
	InterruptUnlock(&spinlock);

	return (res & mask) != 0;
}


/*
 *  A note about Endian-ness.
 *  -------------------------
 *
 * When the ARM is put into big endian mode via CR15, the processor
 * merely swaps the order of bytes within words, thus:
 *
 *          ------------ physical data bus bits -----------
 *          D31 ... D24  D23 ... D16  D15 ... D8  D7 ... D0
 * little     byte 3       byte 2       byte 1      byte 0
 * big        byte 0       byte 1       byte 2      byte 3
 *
 * This means that reading a 32-bit word at address 0 returns the same
 * value irrespective of the endian mode bit.
 *
 * Peripheral devices should be connected with the data bus reversed in
 * "Big Endian" mode.  ARM Application Note 61 is applicable, and is
 * available from http://www.arm.com/.
 *
 * The following assumes that the data bus connectivity for big endian
 * mode has been followed.
 *
 * Note that bit 0 is defined to be 32-bit word bit 0, not byte 0 bit 0.
 */

/*
 * Native endian assembly bitops.  nr = 0 -> word 0 bit 0.
 */
extern void _set_bit(int nr, volatile uint64_t * p);
extern void _clear_bit(int nr, volatile uint64_t * p);
extern int _test_and_set_bit(int nr, volatile uint64_t * p);
extern int _test_and_clear_bit(int nr, volatile uint64_t * p);

uint64_t find_first_bit(const uint64_t *addr, uint64_t size);

uint64_t find_next_bit(const uint64_t *addr, uint64_t size,
			    uint64_t offset);
uint64_t find_first_zero_bit(const uint64_t *addr, uint64_t size);

#ifndef CONFIG_SMP
/*
 * The __* form of bitops are non-atomic and may be reordered.
 */
#define ATOMIC_BITOP(name, nr, p) ____atomic_##name(nr, p)
#else
#define ATOMIC_BITOP(name, nr, p)		_##name(nr, p)
#endif

/*
 * Native endian atomic definitions.
 */
#define set_bit(nr, p)			ATOMIC_BITOP(set_bit, nr, p)
#define clear_bit(nr, p)			ATOMIC_BITOP(clear_bit, nr, p)
#define test_and_set_bit(nr, p)		ATOMIC_BITOP(test_and_set_bit, nr, p)
#define test_and_clear_bit(nr, p)	ATOMIC_BITOP(test_and_clear_bit, nr, p)


#endif /* _ARM_BITOPS_H */
