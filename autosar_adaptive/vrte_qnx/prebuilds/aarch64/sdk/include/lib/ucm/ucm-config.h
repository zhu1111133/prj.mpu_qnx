//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ucm-config.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM__UCM_CONFIG__H_
#define UCMS_PLATFORM__UCM__UCM_CONFIG__H_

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

// Should we consider this a run-time configuration option?
#ifndef UCMS_LIB_CFGPARSER_BUFF
#define UCMS_LIB_CFGPARSER_BUFF 65536
#endif

// Should we consider this a run-time configuration option?
#ifndef UCMS_LIB_MNFPARSER_BUFF
#define UCMS_LIB_MNFPARSER_BUFF 65536
#endif

#endif // UCMS_PLATFORM__UCM__UCM_CONFIG__H_
