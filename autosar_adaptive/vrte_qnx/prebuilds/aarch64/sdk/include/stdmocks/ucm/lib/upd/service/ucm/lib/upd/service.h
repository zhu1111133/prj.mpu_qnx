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

/// @file         tests/VRTE_UT/stdmocs/ucm/lib/upd/service/ucm/lib/upd/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_

#include <mutex>
#include <memory>
#include <functional>

#include "ucm/error.h"
#include "ucm/lib/types.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/upd/phase_factory.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
#ifndef UCMS_GMOCK_TESTING
class Service final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{
public:
    explicit Service()
        : app::Service("upd::Service")
    {}

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    err::Error register_factory(std::unique_ptr<PhaseFactory>&&)
    {
        return pop<err::Error>();
    }

    std::shared_ptr<Phase> create_phase(const PhaseType&, const TargetType&,
                                        const Phase::Device&, UpdateContext&)
    {
        return pop<std::shared_ptr<Phase>>();
    }

    std::unique_ptr<GroupPhase> create_phase(const PhaseType) noexcept
    {
        return pop<std::unique_ptr<GroupPhase>>();
    }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
};
#else

class Service final : public app::Service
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

        MOCK_METHOD(err::Error, register_factory, ());
        MOCK_METHOD(std::shared_ptr<Phase>, create_phase,
                    (PhaseType, TargetType, const Phase::Device&,
                     UpdateContext&));
        MOCK_METHOD(std::unique_ptr<GroupPhase>, create_phase,
                    (const PhaseType), (noexcept));
        Service_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;

            ON_CALL(*this, setup_nolock).WillByDefault(Return(false));
            ON_CALL(*this, startoff_nolock).WillByDefault(Return(false));
            ON_CALL(*this, shutdown_nolock).WillByDefault(Return(false));
            ON_CALL(*this, register_factory)
                .WillByDefault(Return(err::no_ucm_error()));
            ON_CALL(*this, create_phase(_, _, _, _))
                .WillByDefault(Return(nullptr));
            ON_CALL(*this, create_phase(_)).WillByDefault([](const PhaseType) {
                return nullptr;
            });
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
        : app::Service("upd::Service")
    {
        make_mock();
    }

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    err::Error register_factory(std::unique_ptr<PhaseFactory>&&)
    {
        return mock().register_factory();
    }

    std::shared_ptr<Phase>
    create_phase(PhaseType type, TargetType target, const Phase::Device& device,
                 UpdateContext& ucontext)
    {
        return mock().create_phase(type, target, device, ucontext);
    }

    std::unique_ptr<GroupPhase> create_phase(const PhaseType type) noexcept
    {
        return mock().create_phase(type);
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
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__SERVICE_H_
