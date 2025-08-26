//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/mod/lifecycle.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mod

#ifndef UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_mod
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mod {

/// @class LifeCycle lifecycle.h ucm/lib/mod/lifecycle.h
/// @ingroup bosch_vrte_ucm_lib_mod
/// @brief Common life-cycle mechanism for services and modules
///
class LifeCycle
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mod__LifeCycle, cstr);
    FRIEND_TEST(Test__ucm_lib_mod__LifeCycle, CTor);
    FRIEND_TEST(Test__ucm_lib_mod__LifeCycle, enter);
    FRIEND_TEST(Test__ucm_lib_mod__LifeCycle, has_error);
    FRIEND_TEST(Test__ucm_lib_mod__LifeCycle, may_enter);
#endif

public:
    enum class State: uint8_t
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

    static const char* cstr(State state) noexcept;

    explicit LifeCycle() noexcept          = default;

    LifeCycle(LifeCycle&&)                 = delete;
    LifeCycle(const LifeCycle&)            = delete;

    LifeCycle& operator=(LifeCycle&&)      = delete;
    LifeCycle& operator=(const LifeCycle&) = delete;

    virtual ~LifeCycle()                   = default;

    bool enter(const char* name, State nstate) noexcept;

private:
    mutable std::mutex mutex_{};
    State curr_state_{State::kInititial};
    State prev_state_{State::kInititial};

    bool may_enter(State nstate) noexcept;

    bool has_error() const noexcept;
};

}  // namespace mod
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_MOD__LIFECYCLE__H_
