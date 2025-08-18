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

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN__STRING_VIEW_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN__STRING_VIEW_H_

#include "ucm/ucms-ipc-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/ipc_processing/lib/fun/ara/string_view.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/ipc_processing/lib/fun/ucm/string_view.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/ipc_processing/lib/fun/std/string_view.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN__STRING_VIEW_H_
