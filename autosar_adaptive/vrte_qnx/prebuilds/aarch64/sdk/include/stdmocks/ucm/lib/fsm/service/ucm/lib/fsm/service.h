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

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/service/ucm/lib/fsm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_

#include <set>
#include <memory>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/app/service.h"
#include "ucm/lib/dbs/service.h"

#include "ucm/lib/fsm/ucmstate_cache.h"
#include "ucm/lib/fsm/ucm_state_machine.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

#ifndef UCMS_GMOCK_TESTING
class Service final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{

    using Base = app::Service;

public:
    explicit Service(lib::dbs::Service&) noexcept
        : app::Service{"fsm::Service"}
    {}

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    UCMStateMachine& ucm_state_machine() noexcept
    {
        return pop<UCMStateMachine&>();
    }

protected:
    bool setup_nolock() noexcept override { return pop<bool>(); }

    bool startoff_nolock() noexcept override { return pop<bool>(); }

    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};
#else

class Service final : public app::Service
{

    using Base = app::Service;

public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Service_Mock
    {
    public:
        MOCK_METHOD((UCMStateMachine&), ucm_state_machine, (), (noexcept));
        MOCK_METHOD(bool, setup_nolock, (), (noexcept));
        MOCK_METHOD(bool, startoff_nolock, (), (noexcept));
        MOCK_METHOD(bool, shutdown_nolock, (), (noexcept));

        Service_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, ucm_state_machine).WillByDefault(ReturnRef(sm_));
            ON_CALL(*this, setup_nolock).WillByDefault(Return(false));
            ON_CALL(*this, startoff_nolock).WillByDefault(Return(false));
            ON_CALL(*this, shutdown_nolock).WillByDefault(Return(false));
        }

    private:
        UCMStateMachine sm_{};
    };
#pragma GCC diagnostic pop

    using Service_NiceMock = ::testing::NiceMock<Service_Mock>;
    using Service_MockPtr  = std::unique_ptr<Service_NiceMock>;
    static Service_MockPtr Service_mock;

    static void make_mock()
    {
        if (not Service_mock) {
            Service_mock = std::make_unique<Service_NiceMock>();
        }
    }

    static Service_Mock& mock() { return *Service_mock; }

    explicit Service(lib::dbs::Service&) noexcept
        : app::Service{"fsm::Service"}
    {
        make_mock();
    }

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    UCMStateMachine& ucm_state_machine() noexcept
    {
        return mock().ucm_state_machine();
    }

protected:
    bool setup_nolock() noexcept override { return mock().setup_nolock(); }

    bool startoff_nolock() noexcept override
    {
        return mock().startoff_nolock();
    }

    bool shutdown_nolock() noexcept override
    {
        return mock().shutdown_nolock();
    }
};

#endif
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__SERVICE_H_
