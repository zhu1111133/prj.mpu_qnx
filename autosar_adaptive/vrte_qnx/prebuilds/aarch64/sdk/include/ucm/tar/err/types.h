//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/err/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR_ERR__TYPES_H_
#define SAFE_TAR__UCM_TAR_ERR__TYPES_H_

#include <array>
#include <thread>
#include <cstdint>

#include "ucm/tar/utl/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace err {

using value_type = std::int32_t;
using Location   = utl::source_location;
using ThreadID   = std::thread::id;
using ThreadName = std::array<char, 16>;

enum class Facility : unsigned
{
    kGeneral
};

}  // namespace err
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_ERR__TYPES_H_
