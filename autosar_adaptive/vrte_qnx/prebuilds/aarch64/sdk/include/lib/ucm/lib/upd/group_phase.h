//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/group_phase.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_

#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/pkg/swpackage.h"
#include "ucm/lib/log/class_logger.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

// coverity[autosar_cpp14_a12_1_6_violation:FALSE] #68777 - The constructor adds new initializations with respect the base class one
class GroupPhase : public log::ClassLogger
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, setup1);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, setup2);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, verify1);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, verify2);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, perform1);
    FRIEND_TEST(Test__ucm_lib_upd__GroupPhase, perform2);
#endif

public:
    using SwPackageRef  = std::reference_wrapper<pkg::SwPackage>;
    using SwPackageList = fun::vector<SwPackageRef>;
    explicit GroupPhase(fun::string_view name) noexcept;

protected:

    GroupPhase(GroupPhase&&)      = delete;
    GroupPhase(GroupPhase const&) = delete;

    GroupPhase& operator=(GroupPhase&&)      = delete;
    GroupPhase& operator=(GroupPhase const&) = delete;

public:
    ~GroupPhase() = default;

    /// @brief Setup the the execution.
    err::Error setup(SwPackageList&& list) noexcept;

    /// @brief Verify the result of the execution.
    err::Error verify() noexcept;

    /// @brief Perform the associated action.
    err::Error perform() noexcept;

protected:
    /// @brief Setup the the execution.
    virtual err::Error setup_impl() noexcept = 0;

    /// @brief Verify the result of the execution.
    virtual err::Error verify_impl() noexcept = 0;

    /// @brief Perform the associated action.
    virtual err::Error perform_impl() noexcept = 0;

    /// @brief Executed if setup() fails.
    virtual err::Error on_setup_failure() noexcept = 0;

    /// @brief Executed after the worker method succeeds.
    virtual err::Error on_setup_success() noexcept = 0;

    /// @brief Executed after the worker method fails.
    virtual err::Error on_verify_failure() noexcept = 0;

    /// @brief Executed after the worker method succeeds.
    virtual err::Error on_verify_success() noexcept = 0;

    /// @brief Executed after the worker method fails.
    virtual err::Error on_perform_failure() noexcept = 0;

    /// @brief Executed after the worker method succeeds.
    virtual err::Error on_perform_success() noexcept = 0;

    SwPackageList& swplist() noexcept;

private:
    SwPackageList swplist_{};
};

inline GroupPhase::SwPackageList& GroupPhase::swplist() noexcept
{
    return swplist_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_
