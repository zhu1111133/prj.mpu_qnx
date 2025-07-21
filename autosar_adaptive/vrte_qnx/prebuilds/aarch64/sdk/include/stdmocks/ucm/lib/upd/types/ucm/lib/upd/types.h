//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/types/ucm/lib/upd/types.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TYPES_H_

#include <iostream>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

enum class PhaseType : unsigned
{
    kAny,
    kErase,
    kUpload,
    kStream,
    kVerify,
    kRevert,
    kInstall,
    kActivate,
    kFinish,
    kRollback,
};

const char* cstr(PhaseType value) noexcept
{
    return "";
}
std::ostream& operator<<(std::ostream& s, const PhaseType&) noexcept
{
    return s;
}

enum class TargetType : unsigned
{
    kAny,
    kImage,
    kDevice,
    kApplication
};

const char* cstr(TargetType value) noexcept
{
    return "";
}
std::ostream& operator<<(std::ostream& s, const TargetType&) noexcept
{
    return s;
}

// TODO This needs to go!
using ActionType = lib::swc::action_type;
const char* cstr(ActionType) noexcept
{
	return "";
}
std::ostream& operator<<(std::ostream& s, const ActionType&) noexcept
{
	return s;
}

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
