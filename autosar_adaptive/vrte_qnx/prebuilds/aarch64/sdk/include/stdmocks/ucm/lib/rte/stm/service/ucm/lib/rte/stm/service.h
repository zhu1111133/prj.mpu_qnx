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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/rte/stm/service/ucm/lib/stm/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_

#include "ucm/lib/rte/stm/error.h"
#include "ucm/lib/rte/stm/proxy.h"
#include "ucm/lib/app/service.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

#ifndef UCMS_GMOCK_TESTING
struct Service final
    : app::Service
    , virtual protected ucm::mock::Sequence
{
    explicit Service()
        : app::Service("stm::Service")
    {}

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    /// @brief Install a service object that executes the platform requests.
    OldError proxy_set(std::unique_ptr<Proxy>&&) noexcept
    {
        return pop<OldError>();
    }

    /// @brief Instruct STM to reset the machine.
    lib::err::Error reset_machine() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error update_enter() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error update_leave() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error fg_verify(const fun::vector<fun::string>&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fg_activate(const fun::vector<fun::string>&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error fg_rollback(const fun::vector<fun::string>&) noexcept
    {
        return pop<lib::err::Error>();
    }

protected:
    bool setup_nolock() noexcept override { return true; }

    bool startoff_nolock() noexcept override { return pop<bool>(); }

    bool shutdown_nolock() noexcept override { return pop<bool>(); }
};
#else

class Service final : app::Service
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Service_Mock
    {
    public:
        MOCK_METHOD(bool, setup_nolock, (), (noexcept));
        MOCK_METHOD(bool, startoff_nolock, (), (noexcept));
        MOCK_METHOD(bool, shutdown_nolock, (), (noexcept));

        MOCK_METHOD((OldError), proxy_set, (), (noexcept));
        MOCK_METHOD((lib::err::Error), reset_machine, (), (noexcept));
        MOCK_METHOD((lib::err::Error), update_enter, (), (noexcept));
        MOCK_METHOD((lib::err::Error), update_leave, (), (noexcept));
        MOCK_METHOD((lib::err::Error), fg_verify, (), (noexcept));
        MOCK_METHOD((lib::err::Error), fg_activate, (), (noexcept));
        MOCK_METHOD((lib::err::Error), fg_rollback, (), (noexcept));

        Service_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;

            ON_CALL(*this, setup_nolock).WillByDefault(Return(false));
            ON_CALL(*this, startoff_nolock).WillByDefault(Return(false));
            ON_CALL(*this, shutdown_nolock).WillByDefault(Return(false));

            ON_CALL(*this, proxy_set)
                .WillByDefault(Return(OldError{ErrorValue::kSuccess}));
            ON_CALL(*this, reset_machine)
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, update_enter)
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, update_leave)
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, fg_verify)
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, fg_activate)
                .WillByDefault(Return(lib::err::no_ara_error()));
            ON_CALL(*this, fg_rollback)
                .WillByDefault(Return(lib::err::no_ara_error()));
        }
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
    explicit Service()
        : app::Service("stm::Service")
    {
        make_mock();
    }

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    /// @brief Install a service object that executes the platform requests.
    OldError proxy_set(std::unique_ptr<Proxy>&&) noexcept
    {
        return pop<OldError>();
    }

    /// @brief Instruct STM to reset the machine.
    lib::err::Error reset_machine() noexcept { return mock().reset_machine(); }

    lib::err::Error update_enter() noexcept { return mock().update_enter(); }

    lib::err::Error update_leave() noexcept { return mock().update_leave(); }

    lib::err::Error fg_verify(const fun::vector<fun::string>&) noexcept
    {
        return mock().fg_verify();
    }

    lib::err::Error fg_activate(const fun::vector<fun::string>&) noexcept
    {
        return mock().fg_activate();
    }

    lib::err::Error fg_rollback(const fun::vector<fun::string>&) noexcept
    {
        return mock().fg_rollback();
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
}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__SERVICE__H_
