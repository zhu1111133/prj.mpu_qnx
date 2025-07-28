//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/upc_processing/ucms-ipc-config.h
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC_UCM__UCMS_IPC_CONFIG__H_
#define UCMS_IPC_UCM__UCMS_IPC_CONFIG__H_

/*
 * This header file MUST be included before any other #include directives.
 */

#if !defined(UCMS_CPPTYPES_STDLIBC)
#if !defined(UCMS_CPPTYPES_ARACORE)
#if !defined(UCMS_CPPTYPES_UCMCORE)
/* #undef UCMS_CPPTYPES_STDLIBC */
#define UCMS_CPPTYPES_ARACORE @UCMS_CPPTYPES_ARACORE @
/* #undef UCMS_CPPTYPES_UCMCORE */
#endif
#endif
#endif

#ifndef UCMS_IPC_LIB_ALLOCATOR_SIZE
#define UCMS_IPC_LIB_ALLOCATOR_SIZE @UCMS_IPC_LIB_ALLOCATOR_SIZE @
#endif

#ifndef UCMS_IPC_PMR_ALLOCATOR
#define UCMS_IPC_PMR_ALLOCATOR
#endif

#endif  // UCMS_IPC_UCM__UCMS_IPC_CONFIG__H_
