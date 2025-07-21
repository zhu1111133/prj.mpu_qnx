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

/// @file         ucm/lib/swc/db/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_

#include <mutex>
#include <memory>
#include <type_traits>

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/swc/db/backend.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/rte/sec/service.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
#ifndef UCMS_GMOCK_TESTING
class Service final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{

public:
    explicit Service(rte::sec::Service&) noexcept
        : app::Service("sdb::Service")
    {}

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    Transaction
    wr_transaction() noexcept(std::is_nothrow_constructible<Transaction>::value)
    {
        return pop<Transaction>();
    }
    Transaction
    rd_transaction() noexcept(std::is_nothrow_constructible<Transaction>::value)
    {
        return pop<Transaction>();
    }

    void backend(std::unique_ptr<Backend>&&) noexcept(
        std::is_nothrow_move_constructible<Backend>::value)
    {
        pop<void>();
    }

private:
    bool startoff_nolock() noexcept override { return pop<bool>(); }
    bool shutdown_nolock() noexcept override { return pop<bool>(); }
    bool setup_nolock() noexcept override { return pop<bool>(); }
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
        MOCK_METHOD(Transaction, wr_transaction, (), (noexcept));
        MOCK_METHOD(Transaction, rd_transaction, (), (noexcept));

        Service_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;

            ON_CALL(*this, setup_nolock).WillByDefault(Return(false));
            ON_CALL(*this, startoff_nolock).WillByDefault(Return(false));
            ON_CALL(*this, shutdown_nolock).WillByDefault(Return(false));
            ON_CALL(*this, wr_transaction()).WillByDefault([&]() {
                return Transaction{false, be_vec_};
            });
            ON_CALL(*this, rd_transaction()).WillByDefault([&]() {
                return Transaction{false, be_vec_};
            });
        }

    private:
        fun::vector<std::unique_ptr<Backend>> be_vec_{};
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

    explicit Service(rte::sec::Service&) noexcept
        : app::Service("sdb::Service")
    {
        make_mock();
    }

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    Transaction
    wr_transaction() noexcept(std::is_nothrow_constructible<Transaction>::value)
    {
        return mock().wr_transaction();
    }
    Transaction
    rd_transaction() noexcept(std::is_nothrow_constructible<Transaction>::value)
    {
        return mock().rd_transaction();
    }

    void backend(std::unique_ptr<Backend>&&) noexcept(
        std::is_nothrow_move_constructible<Backend>::value)
    {}

private:
    bool startoff_nolock() noexcept override
    {
        return mock().startoff_nolock();
    }
    bool shutdown_nolock() noexcept override
    {
        return mock().shutdown_nolock();
    }
    bool setup_nolock() noexcept override { return mock().setup_nolock(); }
};

#endif

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__SERVICE_H_
