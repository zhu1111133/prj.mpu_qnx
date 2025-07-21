//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/types.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TYPES_H_

#include <iostream>

#include "ucm/lib/types.h"
#include "ucm/lib/swc/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @brief Enumerator for the Phase the Transaction is executing.
enum class PhaseType : unsigned
{
    kAny,
    kErase,
    kUpload,
    kStream,
    kVerify,
    kFinish,
    kRevert,
    kInstall,
    kActivate,
    kRollback,
};

/// @brief Convert the PhaseType to a C string for logging purposes.
const char* cstr(PhaseType value) noexcept;
std::ostream& operator<<(std::ostream& s, const PhaseType& v) noexcept;

/// @brief Enumerator for the Target type the Transaction is updating.
enum class TargetType : unsigned
{
    kAny,
    kImage,
    kDevice,
    kApplication
};

/// @brief Convert the TargetType to a C string for logging purposes.
const char* cstr(TargetType value) noexcept;
std::ostream& operator<<(std::ostream& s, const TargetType& v) noexcept;

// TODO This needs to go!
using ActionType = lib::swc::action_type;
const char* cstr(ActionType value) noexcept;
std::ostream& operator<<(std::ostream& s, const ActionType& v) noexcept;

struct TransInfo
{
    id_type trans_id_{0U};
    id_type group_id_{0U};
    PhaseType phase_{};
    ActionType action_{};
    TargetType target_{};
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TYPES_H_
