//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/string_vew.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PRI__STRING_VIEW_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PRI__STRING_VIEW_H_

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/lib/fun/ara/string_view.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/lib/fun/ucm/string_view.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/lib/fun/std/string_view.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PRI__STRING_VIEW_H_
