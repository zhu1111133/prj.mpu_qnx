//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/fun/std/vector.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun_types_stdlibc

#ifndef SAFE_TAR__UCM_TAR_FUN_STD__VECTOR_H_
#define SAFE_TAR__UCM_TAR_FUN_STD__VECTOR_H_

#include <vector>

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

template <typename T, typename Allocator = std::allocator<T>>
using vector = std::vector<T, Allocator>;

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_FUN_STD__VECTOR_H_
