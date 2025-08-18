//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sec/types/ucm/lib/rte/sec/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__TYPES_H_

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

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

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__TYPES_H_
