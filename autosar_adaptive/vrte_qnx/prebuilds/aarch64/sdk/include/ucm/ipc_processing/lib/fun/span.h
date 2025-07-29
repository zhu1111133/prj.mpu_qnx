//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/vector.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__SPAN_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__SPAN_H_

#include "ucm/ucms-ipc-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/ipc_processing/lib/fun/ara/span.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/ipc_processing/lib/fun/ucm/span.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/ipc_processing/lib/fun/std/span.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN__SPAN_H_
