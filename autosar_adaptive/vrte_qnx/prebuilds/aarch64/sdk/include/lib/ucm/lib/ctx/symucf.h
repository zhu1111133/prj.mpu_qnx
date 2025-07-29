//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/ctx/symucf.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup

#ifndef UCM_PLATFORM__UCM_LIB_CTX__SYMUCF_H_
#define UCM_PLATFORM__UCM_LIB_CTX__SYMUCF_H_

// coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for stdint.h as symucf.h is used in C programs as well.
#include <stdint.h>

// clang-format off

#ifdef __cplusplus
extern "C" {
#define restrict __restrict
#endif

// RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct symucf
{
    uint32_t point_id;
    uint32_t trans_id;
    uint32_t group_id;
    uint32_t ucontext;
    uint32_t facility;
};

void symucf_fetch(struct symucf *filter);

#ifdef __cplusplus
}  // extern "C"
#endif

// clang-format on

#endif  // UCM_PLATFORM__UCM_LIB_CTX__SYMUCF_H_
