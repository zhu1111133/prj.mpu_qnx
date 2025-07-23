//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/fun/string_vew.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun

#ifndef SAFE_TAR__UCM_TAR_PRI__STRING_VIEW_H_
#define SAFE_TAR__UCM_TAR_PRI__STRING_VIEW_H_

#include "ucm/ucms-safe-tar-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/tar/fun/ara/string_view.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/tar/fun/ucm/string_view.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/tar/fun/std/string_view.h"
#else
#error No UCM type system defined!
#endif

#endif  // SAFE_TAR__UCM_TAR_PRI__STRING_VIEW_H_
