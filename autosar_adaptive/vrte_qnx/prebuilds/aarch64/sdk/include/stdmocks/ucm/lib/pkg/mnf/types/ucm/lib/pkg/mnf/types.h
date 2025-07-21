//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/types/ucm/lib/pkg/mnf/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__TYPES_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__TYPES_H_

#include "ucm/lib/fun/string.h"

#include "ucm/lib/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using Error = lib::err::Error;

using Result = lib::fun::Result<Manifest, Error>;

inline fun::string action_str(SwPackage::Action) noexcept
{
    return mock::Sequence::pop<fun::string>();
}

inline fun::string update_type_str(SwCluster::UpdateType) noexcept
{
    return mock::Sequence::pop<fun::string>();
}

using ByteVecType = fun::vector<uint8_t>;

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__TYPES_H_
