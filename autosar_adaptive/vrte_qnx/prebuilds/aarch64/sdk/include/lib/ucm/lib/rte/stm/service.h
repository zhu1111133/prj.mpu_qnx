//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/stm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2019
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_stm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_

#include <map>
#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/types.h"
#include "ucm/lib/types.h"
#include "ucm/lib/app/service.h"

#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/lib/rte/stm/fg_cache.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

/// @brief Declaration for UCM wide STM service.
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_stm__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_stm__Service, Setup);
    FRIEND_TEST(Test__ucm_lib_stm__Service, Startoff);
    FRIEND_TEST(Test__ucm_lib_stm__Service, Shutdown);
    FRIEND_TEST(Test__ucm_lib_stm__Service, ResetMachine);
    FRIEND_TEST(Test__ucm_lib_stm__Service, UpdateEnter);
    FRIEND_TEST(Test__ucm_lib_stm__Service, UpdateLeave);
    FRIEND_TEST(Test__ucm_lib_stm__Service, FG_Verify);
    FRIEND_TEST(Test__ucm_lib_stm__Service, FG_Activate);
    FRIEND_TEST(Test__ucm_lib_stm__Service, FG_Rollback);
#endif

    using Base = app::Service;

public:
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    /// @brief Install a service object that executes the platform requests.
    OldError proxy_set(std::unique_ptr<Proxy>&& instance) noexcept;

    /// @brief Instruct STM to reset the machine.
    lib::err::Error reset_machine() noexcept;

    /// @brief Instruct STM to enter update state.
    lib::err::Error update_enter() noexcept;

    /// @brief Instruct STM to leave update state.
    lib::err::Error update_leave() noexcept;

    /// @brief Request STM to put the listed entries in verify state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error fg_verify(const fun::vector<fun::string>& fg_list) noexcept;

    /// @brief Request STM to put the listed entries in activate state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error
    fg_activate(const fun::vector<fun::string>& fg_list) noexcept;

    /// @brief Request STM to put the listed entries in rollback state.
    /// @param fg_list List of FGs to be transitioned
    lib::err::Error
    fg_rollback(const fun::vector<fun::string>& fg_list) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    FG_Cache fg_cache_{};
    std::unique_ptr<Proxy> proxy_{};
};

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_
