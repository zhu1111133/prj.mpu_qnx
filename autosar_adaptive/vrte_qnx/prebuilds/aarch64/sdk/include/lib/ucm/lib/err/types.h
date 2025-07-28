//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/err/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__TYPES_H_

#include <array>
#include <thread>
#include <cstdint>

#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

using value_type = std::int32_t;
using Location   = fun::source_location;
using ThreadID   = std::thread::id;
using ThreadName = std::array<char, 16>;

enum class Facility : unsigned
{
    kGeneral,
    kManifest,
    kArtefact,
    kSWPackage,
    kWriteVerify,
};

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__TYPES_H_
