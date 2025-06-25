/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file io-pgtable-arm.c
 *
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E08C02-00027}
 */

#include "smmu_common.h"

unsigned long __ffs(unsigned long word)
{
	int num = 0;

#if __SIZEOF_LONG__ == 8U
	if ((word & 0xffffffffUL) == 0UL) {
	    num += 32;
	    word >>= 32;
	}
#endif
	if ((word & 0xffffUL) == 0UL) {
	    num += 16;
	    word >>= 16;
	}
	if ((word & 0xffUL) == 0U) {
	    num += 8;
	    word >>= 8;
	}
	if ((word & 0xfUL) == 0UL) {
	    num += 4;
	    word >>= 4;
	}
	if ((word & 0x3UL) == 0UL) {
	    num += 2;
	    word >>= 2;
	}
	if ((word & 0x1UL) == 0UL)
	    num += 1;
	return (unsigned long)num;
}

unsigned long __fls(unsigned long word)
{
	int num = BITS_PER_LONG - 1;

#if __SIZEOF_LONG__ == 8U
	if (!(word & (~0ul << 32))) {
		num -= 32;
		word <<= 32;
	}
#endif
	if (!(word & (~0ul << (BITS_PER_LONG-16)))) {
		num -= 16;
		word <<= 16;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-8)))) {
		num -= 8;
		word <<= 8;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-4)))) {
		num -= 4;
		word <<= 4;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-2)))) {
		num -= 2;
		word <<= 2;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-1))))
		num -= 1;
	return num;
}
