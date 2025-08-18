// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__ARRAY_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__ARRAY_H_

#include "ucm/ucm-config.h"

#if defined(UCMS_CPPTYPES_ARACORE)
#include "ucm/lib/fun/ara/array.h"
#elif defined(UCMS_CPPTYPES_UCMCORE)
#include "ucm/lib/fun/ucm/array.h"
#elif defined(UCMS_CPPTYPES_STDLIBC)
#include "ucm/lib/fun/std/array.h"
#else
#error No UCM type system defined!
#endif

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__ARRAY_H_
