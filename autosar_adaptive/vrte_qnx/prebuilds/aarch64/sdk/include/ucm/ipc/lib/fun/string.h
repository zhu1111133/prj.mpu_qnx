//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc/lib/fun/string.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__STRING_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__STRING_H_

#include "ucm/ucms-ipc-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)

// RULECHECKER_comment(1, 4, check_pragma_usage, "suppressed warning as error from imported files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include "ucm/ipc/lib/fun/ara/string.h"
#pragma GCC diagnostic pop

#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/ipc/lib/fun/ucm/string.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/ipc/lib/fun/std/string.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PRI__STRING_H_
