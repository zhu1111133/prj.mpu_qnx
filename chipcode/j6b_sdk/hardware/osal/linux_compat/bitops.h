/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright 2024 Horizon Robotics Co., Ltd
 */
#ifndef _LINUX_COMPAT_BITOPS_H
#define _LINUX_COMPAT_BITOPS_H

/* find first bit set. returns 0 to "BITS_PER_LONG-1"
 * @word: the word to search
 * __ffs(1) = 0, __ffs(0x80000000) = 31 when sizeof(word) = 4
 *
 * Undefined if no bit exists, so code should check against 0 first
 * */
static inline unsigned long __ffs(unsigned long word)
{
    return (unsigned long)__builtin_ctzl(word);
}

/* ffs() defined here is same as that defined at
 * build_tools/Compiler/qnx800/target/qnx/usr/include/strings.h */
#if 0
/* find first bit set
 * @word: the word to search
 *
 * Returns one plus the index of the least significant 1-bit of word,
 * or if word is zero, returns zero
 * ffs(0) = 0, ffs(1) = 1, ffs(0x80000000) = 32
 * */
static inline int ffs(unsigned int word)
{
    if (word == 0U) {
        return 0;
    }
    return 1 + (int)__ffs((unsigned long)word);
}
#endif

/* find last (most-significant) set bit in a long word
 * @word: The word to search
 * __fls(1) = 0, __fls(0x80000000) = 31 when sizeof(word) = 4
 *
 * Undefined if no set bit exists, so code should check against 0 first
 * */
static inline unsigned long __fls(unsigned long word)
{
    return (sizeof(word) * 8UL) - 1UL - (unsigned long)__builtin_clzl(word);
}

/* fls() defined here is same as that defined at
 * build_tools/Compiler/qnx800/target/qnx/usr/include/strings.h */
#if 0
/* find last (most significant) bit set
 * @word: the word to search
 *
 * fls(0) = 0, fls(1) = 1, fls(0x80000000) = 32
 * */
static inline int fls(unsigned int word)
{
    if (word == 0U) {
        return 0;
    }
    return 1 + (int)__fls((unsigned long)word);
}
#endif

#endif /* _LINUX_COMPAT_BITOPS_H */

