//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/result.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__RESULT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__RESULT_H_

#include "ucm/ucm-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/lib/fun/ara/result.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/lib/fun/ucm/result.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/lib/fun/std/result.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN__RESULT_H_
