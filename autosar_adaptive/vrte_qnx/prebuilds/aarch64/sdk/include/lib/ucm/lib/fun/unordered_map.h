//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/unordered_map.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__UNORDERED_MAP_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__UNORDERED_MAP_H_

#include "ucm/ucm-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/lib/fun/ara/unordered_map.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/lib/fun/ucm/unordered_map.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/lib/fun/std/unordered_map.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__UNORDERED_MAP_H_
