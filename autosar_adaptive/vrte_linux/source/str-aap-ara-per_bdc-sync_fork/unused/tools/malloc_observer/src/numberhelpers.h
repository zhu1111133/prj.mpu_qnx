//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      numberhelpers.h
/// @brief     helpers for number printing and reading with small usage of stdlib
/// @copyright Robert Bosch GmbH  2020

#ifndef NUMBER_HELPERS_H
#define NUMBER_HELPERS_H

#include <stdint.h>

/**
 * @brief put hex value to stderr
 * @param number : 64 bit number to put on stderr
 *
 */
void
puthex(uint64_t number);

/**
 * @brief put decimal value to stdout
 * @param number : 64 bit number to put on stderr
 */
void
putdec(uint64_t number);

/**
 * @brief put string to stdout without carrage return
 * @param number : 64 bit number to put on stderr
 *
 */
void
putnocr(const char* ptr);

/**
 * @brief read hexadecimal number from string
 * @param ptr : pointer to string
 * @return 64 bit number
 */
uintptr_t
gethex(const char* ptr);

#endif
