// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/upd/group_state/ucm/lib/upd/group_state.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fsm/ucmstate_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

#ifndef UCMS_GMOCK_TESTING
class GroupState final : virtual protected ucm::mock::Sequence
{
public:
    using Type     = fsm::UCMState;
    using NameType = fsm::UCMStateName;
    using StepType = fsm::UCMStateStep;

    explicit GroupState(id_type) noexcept {}

    GroupState(GroupState&&)      = default;
    GroupState(const GroupState&) = delete;

    GroupState& operator=(GroupState&&)      = delete;
    GroupState& operator=(const GroupState&) = delete;

    ~GroupState() = default;

    void autodel() noexcept {}

    Type get_curr() const noexcept { return pop<Type>(); }

    Type get_prev() const noexcept { return pop<Type>(); }

    void set_both(Type, Type) noexcept {}

    void set_both(NameType, StepType, NameType, StepType) noexcept {}

    void doupdate(bool) noexcept {};

    void update() noexcept {};
    void update(Type) noexcept {}
    void update(NameType) noexcept {}
    void update(NameType, StepType) noexcept {}

    void stm_notify() noexcept {}

    lib::err::Error scache_open() noexcept { return pop<lib::err::Error>(); }
};
#else
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class GroupState final
{
public:
    using Type     = fsm::UCMState;
    using NameType = fsm::UCMStateName;
    using StepType = fsm::UCMStateStep;

    class GroupState_Mock
    {
    public:
        MOCK_METHOD(Type, get_curr, (), (const, noexcept));
        MOCK_METHOD(Type, get_prev, (), (const, noexcept));
        MOCK_METHOD(lib::err::Error, scache_open, (), (noexcept));

        GroupState_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, get_curr()).WillByDefault(Return(Type{}));
            ON_CALL(*this, get_prev()).WillByDefault(Return(Type{}));
            ON_CALL(*this, scache_open())
                .WillByDefault(Return(lib::err::no_ara_error()));
        }

        virtual ~GroupState_Mock() = default;
    };

#pragma GCC diagnostic pop

    using GroupState_NiceMock = ::testing::NiceMock<GroupState_Mock>;
    using GroupState_MockPtr  = std::unique_ptr<GroupState_NiceMock>;
    static GroupState_MockPtr GroupState_mock;

    static void make_mock()
    {
        if (not GroupState_mock) {
            GroupState_mock = std::make_unique<GroupState_NiceMock>();
        }
    }

    static GroupState_Mock& mock() { return *GroupState_mock; }

    explicit GroupState(id_type) noexcept { make_mock(); }

    GroupState(GroupState&&)      = default;
    GroupState(const GroupState&) = delete;

    GroupState& operator=(GroupState&&)      = delete;
    GroupState& operator=(const GroupState&) = delete;

    ~GroupState() = default;

    void autodel() noexcept {}

    Type get_curr() const noexcept { return mock().get_curr(); }

    Type get_prev() const noexcept { return mock().get_prev(); }

    void set_both(Type, Type) noexcept {}

    void set_both(NameType, StepType, NameType, StepType) noexcept {}

    void doupdate(bool) noexcept {};

    void update() noexcept {};
    void update(Type) noexcept {}
    void update(NameType) noexcept {}
    void update(NameType, StepType) noexcept {}

    void stm_notify() noexcept {}

    lib::err::Error scache_open() noexcept { return mock().scache_open(); }
};

#endif

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__GROUP_STATE_H_
