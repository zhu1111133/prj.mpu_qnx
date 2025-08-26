//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/upd/group_phase.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_
#define UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_

#include <mutex>
#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/group_phase.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

// coverity[autosar_cpp14_a12_1_6_violation:FALSE] #68777 - The constructor adds new initializations with respect the base class one
class GroupPhase : public lib::upd::GroupPhase
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_upd__GroupPhase, methods);
#endif

public:

    using lib::upd::GroupPhase::GroupPhase;

    GroupPhase(GroupPhase&&)      = delete;
    GroupPhase(GroupPhase const&) = delete;

    GroupPhase& operator=(GroupPhase&&)      = delete;
    GroupPhase& operator=(GroupPhase const&) = delete;

    ~GroupPhase() = default;

protected:
    /// @brief Setup the the execution.
    lib::err::Error setup_impl() noexcept override;

    /// @brief Verify the result of the execution.
    lib::err::Error  verify_impl() noexcept override;

    /// @brief Perform the associated action.
    lib::err::Error perform_impl() noexcept override;

    /// @brief Executed if setup() fails.
    lib::err::Error on_setup_failure() noexcept override;

    /// @brief Executed after the worker method succeeds.
    lib::err::Error on_setup_success() noexcept override;

    /// @brief Executed after the worker method fails.
    lib::err::Error on_verify_failure() noexcept override;

    /// @brief Executed after the worker method succeeds.
    lib::err::Error on_verify_success() noexcept override;

    /// @brief Executed after the worker method fails.
    lib::err::Error on_perform_failure() noexcept override;

    /// @brief Executed after the worker method succeeds.
    lib::err::Error on_perform_success() noexcept override;
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_APP_UPD__GROUP_PHASE_H_
