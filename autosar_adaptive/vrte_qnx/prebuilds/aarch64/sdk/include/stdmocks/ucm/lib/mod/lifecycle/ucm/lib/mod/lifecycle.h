//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/mod/lifecycle/ucm/lib/mod/lifecycle.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mod

#ifndef UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_

#include <mutex>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mod {

class LifeCycle : virtual protected ucm::mock::Sequence
{
public:
    enum class State:unsigned
    {
        kInititial,
        kConfigSetup,
        kConfigParse,
        kModuleSetup,
        kModuleStartoff,
        kModuleShutdown,
        kInititialError,
        kConfigSetupError,
        kConfigParseError,
        kModuleSetupError,
        kModuleStartoffError,
        kModuleShutdownError,
    };

    static const char* cstr(State) noexcept { return ""; }

    explicit LifeCycle()                   = default;

    LifeCycle(LifeCycle&&)                 = delete;
    LifeCycle(const LifeCycle&)            = delete;

    LifeCycle& operator=(LifeCycle&&)      = delete;
    LifeCycle& operator=(const LifeCycle&) = delete;

    virtual ~LifeCycle()                   = default;

    bool enter(const char*, State) noexcept { return pop<bool>(); }
};

}  // namespace mod
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_
