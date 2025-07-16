//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/rte/exm/types/ucm/lib/rte/exm/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup  bosch_vrte_ucm_lib_rte_exm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__TYPES_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace exm {

enum class AppAction : uint32_t
{
    kUpdate,
    kRemove,
    kInstall
};

enum class VerifyState : uint32_t
{
    kVerify,
    kRollback
};

}  // namespace exm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_EXM__TYPES_H_
