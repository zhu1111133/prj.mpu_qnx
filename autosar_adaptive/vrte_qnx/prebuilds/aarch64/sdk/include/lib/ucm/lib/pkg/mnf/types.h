//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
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
#include "ucm/lib/pkg/mnf/model/sw_cluster.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Error type for the manifest parsing service.
/// Error type for the manifest parsing service
using Error = lib::err::Error;

/// @brief Result type for the manifest parsing service.
/// An object of this type is returned as a result of manifest parsing
/// operation. In essence it is the C++17 std::optional<>
using Result = lib::fun::Result<Manifest, Error>;

/// @brief Convert an \ref SwPackage::Action value to a string.
fun::string action_str(SwPackage::Action action) noexcept;

/// @brief Convert an \ref SwPackage::Action value to a string.
fun::string
update_type_str(lib::pkg::mnf::SwCluster::UpdateType update_type) noexcept;

/// @brief Byte vector type alias
using ByteVecType = fun::vector<uint8_t>;

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__TYPES_H_
