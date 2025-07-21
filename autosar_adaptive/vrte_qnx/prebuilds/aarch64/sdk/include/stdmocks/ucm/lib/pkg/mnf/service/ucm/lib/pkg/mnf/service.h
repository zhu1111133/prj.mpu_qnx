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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/service/ucm/lib/pkg/mnf/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SERVICE_H_

#include <array>
#include <memory>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/app/service.h"
#include "ucm/lib/pkg/mnf/factory.h"
#include "ucm/lib/pkg/mnf/update_manifest_validator.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {
#ifndef UCMS_GMOCK_TESTING
class Service final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{
    using Base = app::Service;

public:
    explicit Service()
        : app::Service("mnf::Service") {};

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    Result parse_buff(ByteVecType&&) noexcept
    {
        bool e = pop<bool>();
        if (e) {
            return Result{pop<lib::err::Error>()};
        }
        return Result{Manifest{}};
    }

    Result parse_buff(const void*, size_t) noexcept
    {
        bool e = pop<bool>();
        if (e) {
            return Result{pop<lib::err::Error>()};
        }
        return Result{Manifest{}};
    }

    Result parse_file(const fun::string&) noexcept
    {
        bool e = pop<bool>();
        if (e) {
            return Result{pop<lib::err::Error>()};
        }
        return Result{Manifest{}};
    }

    void register_factory(std::unique_ptr<Factory>&&) { pop<void>(); }

    std::unique_ptr<UpdateManifestValidator>
    get_update_manifest_validator(bool, lib::cfg::Service&,
                                  lib::swc::db::Service&) noexcept
    {
        return pop<std::unique_ptr<UpdateManifestValidator>>();
    }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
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
        MOCK_METHOD(Result, parse_buff, (), (noexcept));
        MOCK_METHOD(Result, parse_file, (), (noexcept));
        MOCK_METHOD(bool, setup_nolock, (), (noexcept));
        MOCK_METHOD(bool, startoff_nolock, (), (noexcept));
        MOCK_METHOD(bool, shutdown_nolock, (), (noexcept));
        MOCK_METHOD(std::unique_ptr<UpdateManifestValidator>,
                    get_update_manifest_validator, (), (noexcept));

        Service_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            ON_CALL(*this, parse_buff()).WillByDefault([]() {
                return pkg::mnf::Manifest{};
            });
            ON_CALL(*this, parse_file()).WillByDefault([]() {
                return pkg::mnf::Manifest{};
            });
            ON_CALL(*this, setup_nolock()).WillByDefault(Return(true));
            ON_CALL(*this, startoff_nolock()).WillByDefault(Return(true));
            ON_CALL(*this, shutdown_nolock()).WillByDefault(Return(true));
            ON_CALL(*this, get_update_manifest_validator()).WillByDefault([]() {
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

public:
    explicit Service()
        : app::Service("mnf::Service") {};

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    Result parse_buff(ByteVecType&&) noexcept { return mock().parse_buff(); };
    Result parse_buff(const void*, size_t) noexcept
    {
        return mock().parse_buff();
    };
    Result parse_file(const fun::string&) noexcept
    {
        return mock().parse_file();
    };
    void register_factory(std::unique_ptr<Factory>&&) {};

    std::unique_ptr<UpdateManifestValidator>
    get_update_manifest_validator(bool, lib::cfg::Service&,
                                  lib::swc::db::Service&) noexcept
    {
        return mock().get_update_manifest_validator();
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

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SERVICE_H_
