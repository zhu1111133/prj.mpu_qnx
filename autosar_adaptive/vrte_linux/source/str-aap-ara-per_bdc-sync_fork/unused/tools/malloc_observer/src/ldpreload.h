/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ldpreload.h
/// @brief     interface provided by the ldpreload mechanism
*/

#ifndef LD_PRELOAD_H
#define LD_PRELOAD_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief pointer of the original malloc function of the clib
 *
 */
extern void* (*_ld_preload_original_malloc)(size_t);

/**
 * @brief pointer of the original free function of the clib
 *
 */
extern void (*_ld_preload_original_free)(void*);

/**
 * @brief if this value gets 1, activate original functions of
 *        the clib again at the end
 *
 */
extern int useOriginalAllocFunctionAtFinish;

#endif
