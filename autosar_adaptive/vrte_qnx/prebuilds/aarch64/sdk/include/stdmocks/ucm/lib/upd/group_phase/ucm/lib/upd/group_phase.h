// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/group_phase/ucm/lib/upd/group_phase.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_

#include <memory>
#include <utility>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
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

#ifndef UCMS_GMOCK_TESTING
class GroupPhase
    : public log::ClassLogger
    , virtual protected ucm::mock::Sequence
{
public:
    using SwPackageRef  = std::reference_wrapper<pkg::SwPackage>;
    using SwPackageList = fun::vector<SwPackageRef>;

protected:
    explicit GroupPhase(fun::string_view) noexcept {}

    GroupPhase(GroupPhase&&)      = delete;
    GroupPhase(GroupPhase const&) = delete;

    GroupPhase& operator=(GroupPhase&&)      = delete;
    GroupPhase& operator=(GroupPhase const&) = delete;

public:
    ~GroupPhase() = default;

    err::Error setup(SwPackageList&&) noexcept { return pop<err::Error>(); }

    err::Error verify() noexcept { return pop<err::Error>(); }

    err::Error perform() noexcept { return pop<err::Error>(); }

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

    SwPackageList& swplist() noexcept { return pop<SwPackageList&>(); }
};
#else
class GroupPhase : public log::ClassLogger
{
public:
    using SwPackageRef  = std::reference_wrapper<pkg::SwPackage>;
    using SwPackageList = fun::vector<SwPackageRef>;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class GroupPhase_Mock
    {
    public:
        MOCK_METHOD((lib::err::Error), setup, (), (noexcept));
        MOCK_METHOD((lib::err::Error), verify, (), (noexcept));
        MOCK_METHOD((lib::err::Error), perform, (), (noexcept));
        MOCK_METHOD((SwPackageList&), swplist, (), (noexcept));

        GroupPhase_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, setup)
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, verify)
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, perform)
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, swplist).WillByDefault(ReturnRef(swplist_));
        }

    private:
        SwPackageList swplist_{};
    };
#pragma GCC diagnostic pop

    using GroupPhase_NiceMock = ::testing::NiceMock<GroupPhase_Mock>;
    using GroupPhase_MockPtr  = std::unique_ptr<GroupPhase_NiceMock>;
    static GroupPhase_MockPtr GroupPhase_mock;

    static void make_mock()
    {
        if (not GroupPhase_mock) {
            GroupPhase_mock = std::make_unique<GroupPhase_NiceMock>();
        }
    }
    static GroupPhase_Mock& mock() { return *GroupPhase_mock; }

protected:
    explicit GroupPhase(fun::string_view) noexcept { make_mock(); }

    GroupPhase(GroupPhase&&)      = delete;
    GroupPhase(GroupPhase const&) = delete;

    GroupPhase& operator=(GroupPhase&&)      = delete;
    GroupPhase& operator=(GroupPhase const&) = delete;

public:
    ~GroupPhase() = default;

    err::Error setup(SwPackageList&&) noexcept { return mock().setup(); }

    err::Error verify() noexcept { return mock().verify(); }

    err::Error perform() noexcept { return mock().perform(); }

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

    SwPackageList& swplist() noexcept { return mock().swplist(); }
};
#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__GROUP_PHASE_H_
