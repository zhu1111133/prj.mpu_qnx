//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ucms-safe-tar-config.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_SAFE_TAR_UCM__UCMS_SAFE_TAR_CONFIG__H_
#define UCMS_SAFE_TAR_UCM__UCMS_SAFE_TAR_CONFIG__H_

/*
 * This header file MUST be included before any other #include directives.
 */

/*
 * Usage pattern for boolean flags of a group:
 * #if defined(UCMS_LIB_XXXXXXX)
 * .......
 * #elif // UCMS_LIB_XXXXXXX
 * #error No valid UCMS_LIB_XXXXXXX flag
 * #endif // UCMS_LIB_XXXXXXX
 *
 */

#if !defined(UCMS_CPPTYPES_STDLIBC)
#if !defined(UCMS_CPPTYPES_ARACORE)
#if !defined(UCMS_CPPTYPES_UCMCORE)
#error No UCM types system defined!
#endif
#endif
#endif

#ifndef UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE
#define UCMS_SAFE_TAR_LIB_ALLOCATOR_SIZE 65536
#endif

#ifndef UCMS_SAFE_TAR_PMR_ALLOCATOR
#define UCMS_SAFE_TAR_PMR_ALLOCATOR
#endif

#endif  // UCMS_SAFE_TAR_UCM__UCMS_SAFE_TAR_CONFIG__H_
