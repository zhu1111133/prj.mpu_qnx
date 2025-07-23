//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/promise.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__PROMISE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__PROMISE_H_

#include "ucm/ucm-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/lib/fun/ara/promise.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/lib/fun/ucm/future.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/lib/fun/std/promise.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__PROMISE_H_
