//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      numberhelpers.c
/// @brief     helpers for hex printing and reading with small usage of stdlib
/// @copyright Robert Bosch GmbH  2020

#include "numberhelpers.h"

#include <ctype.h>
#include <stdio.h>

/**
 * @brief array of hex numbers
 *
 */
static const char hexdigits[16] = "0123456789ABCDEF";

/**
 * @brief put hex value to stderr
 * @param number : 64 bit number to put on stderr
 *
 */
void
puthex(uint64_t number)
{
    uint64_t temp;
    char buffer[17];
    int i;
    char* buffer_ptr = buffer;
    for (i = 60; i >= 0; i -= 4)
    {
        temp = number >> i;
        temp &= 0xf;
        *buffer_ptr++ = hexdigits[temp];
    }
    *buffer_ptr = 0;
    fputs(buffer, stderr);
}

/**
 * @brief put decimal value to stdout
 * @param number : 64 bit number to put on stderr
 *
 */
void
putdec(uint64_t number)
{
    int any_printed = 0;
    char buffer[21];
    char current;
    char* buffer_ptr = buffer;
    uint64_t val = 10000000000000000000ULL;
    while (val > 0ULL)
    {
        current = '0';
        while (val <= number)
        {
            number -= val;
            ++current;
        }
        if ((current != '0') || (any_printed != 0))
        {
            any_printed = 1;
            *buffer_ptr++ = current;
        }
        val /= 10ULL;
    }
    *buffer_ptr = 0;
    fputs(buffer, stdout);
}

/**
 * @brief put string to stdout without carrage return
 * @param number : 64 bit number to put on stderr
 *
 */
void
putnocr(const char* ptr)
{
    while (*ptr)
    {
        putchar(*ptr++);
    }
}

/**
 * @brief read hexadecimal number from string
 * @param ptr : pointer to string
 * @return 64 bit number
 *
 */
uintptr_t
gethex(const char* ptr)
{
    uintptr_t result = 0;
    if (ptr)
    {
        while (*ptr != 0)
        {
            int i;
            for (i = 0; i < 16; ++i)
            {
                if (toupper(*ptr) == hexdigits[i])
                {
                    break;
                }
            }
            if (i < 16)
            {
                result = result << 4;
                result |= (uintptr_t)i;
            }
            else
            {
                break;
            }
            ++ptr;
        }
    }
    return result;
}
