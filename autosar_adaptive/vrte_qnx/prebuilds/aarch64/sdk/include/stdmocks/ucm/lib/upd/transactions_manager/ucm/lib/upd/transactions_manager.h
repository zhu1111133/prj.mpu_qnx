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

/// @file         ucm/lib/upd/transactions_manager.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTIONS_MANAGER_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTIONS_MANAGER_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/upd/cache.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/upd/transaction.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/fsm/ucmstate_cache.h"
#include "ucm/lib/upd/transaction_group.h"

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
class TransactionsManager final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{

    explicit TransactionsManager(app::CoreContext&) noexcept
        : app::Service("upd::TransactionsManager")
    {}

    static std::unique_ptr<TransactionsManager>& instance() noexcept
    {
        static std::unique_ptr<TransactionsManager> instance_;
        return instance_;
    }

public:
    static TransactionsManager& create(app::CoreContext& context) noexcept
    {
        instance().reset(new TransactionsManager(context));
        return *instance();
    }

    static TransactionsManager& get() noexcept
    {
        if (not instance()) {
            std::abort();
        }
        return *instance();
    }

    static void destroy() noexcept { instance().reset(); }

    // copy semantics
    TransactionsManager(const TransactionsManager&)            = delete;
    TransactionsManager& operator=(const TransactionsManager&) = delete;

    // move semantic
    TransactionsManager(TransactionsManager&&)            = delete;
    TransactionsManager& operator=(TransactionsManager&&) = delete;

    ~TransactionsManager() = default;

    ucm::lib::fsm::UCMStateCache& ucm_state_cache() noexcept
    {
        return pop<fsm::UCMStateCache&>();
    }

    void expire() noexcept { pop<void>(); }

    bool trans_destroy(const id_type&) noexcept { return pop<bool>(); }

    void group_destroy(const id_type&) { pop<void>(); }

    bool broadcast_group_states() noexcept { return pop<bool>(); };

    std::shared_ptr<Transaction> trans_create(const id_type&)
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    std::shared_ptr<Transaction> trans_lookup(const id_type&)
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    std::shared_ptr<Transaction> trans_remove(const id_type&)
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    std::shared_ptr<TransactionGroup> group_create(const id_type&)
    {
        return pop<std::shared_ptr<TransactionGroup>>();
    }

    std::shared_ptr<TransactionGroup> group_lookup(const id_type&)
    {
        return pop<std::shared_ptr<TransactionGroup>>();
    }

    std::shared_ptr<TransactionGroup> group_remove(const id_type&)
    {
        return pop<std::shared_ptr<TransactionGroup>>();
    }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
};
#else

class TransactionsManager final : public app::Service
{
private:
    app::CoreContext& ctx_;

public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class TransactionsManager_Mock
    {
    public:
        MOCK_METHOD(ucm::lib::fsm::UCMStateCache&, ucm_state_cache, (),
                    (noexcept));
        MOCK_METHOD(bool, trans_destroy, (), (noexcept));
        MOCK_METHOD(bool, broadcast_group_states, (), (noexcept));
        MOCK_METHOD(std::shared_ptr<Transaction>, trans_create, ());
        MOCK_METHOD(std::shared_ptr<Transaction>, trans_lookup, ());
        MOCK_METHOD(std::shared_ptr<Transaction>, trans_remove, ());
        MOCK_METHOD(std::shared_ptr<TransactionGroup>, group_create, ());
        MOCK_METHOD(std::shared_ptr<TransactionGroup>, group_lookup, ());
        MOCK_METHOD(std::shared_ptr<TransactionGroup>, group_remove, ());
        MOCK_METHOD(bool, setup_nolock, (), (noexcept));
        MOCK_METHOD(bool, startoff_nolock, (), (noexcept));
        MOCK_METHOD(bool, shutdown_nolock, (), (noexcept));

        TransactionsManager_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, ucm_state_cache())
                .WillByDefault(ReturnRef(state_cache_));
            ON_CALL(*this, trans_destroy()).WillByDefault(Return(true));
            ON_CALL(*this, broadcast_group_states())
                .WillByDefault(Return(true));
            ON_CALL(*this, trans_create())
                .WillByDefault(
                    Return(std::make_shared<Transaction>(Transaction::Args{})));
            ON_CALL(*this, trans_lookup())
                .WillByDefault(
                    Return(std::make_shared<Transaction>(Transaction::Args{})));
            ON_CALL(*this, trans_remove())
                .WillByDefault(
                    Return(std::make_shared<Transaction>(Transaction::Args{})));
            ON_CALL(*this, group_create()).WillByDefault(Return(nullptr));
            ON_CALL(*this, group_lookup()).WillByDefault(Return(nullptr));
            ON_CALL(*this, group_remove()).WillByDefault(Return(nullptr));
            ON_CALL(*this, setup_nolock()).WillByDefault(Return(true));
            ON_CALL(*this, startoff_nolock()).WillByDefault(Return(true));
            ON_CALL(*this, shutdown_nolock()).WillByDefault(Return(true));
        }

        virtual ~TransactionsManager_Mock() = default;

    private:
        ucm::lib::fsm::UCMStateCache state_cache_{
            std::make_unique<lib::dbs::FilePair>("", utl::LockFile{})};
    };

#pragma GCC diagnostic pop

    using TransactionsManager_NiceMock =
        ::testing::NiceMock<TransactionsManager_Mock>;
    using TransactionsManager_MockPtr =
        std::unique_ptr<TransactionsManager_NiceMock>;
    static TransactionsManager_MockPtr TransactionsManager_mock;

    static void make_mock()
    {
        if (not TransactionsManager_mock) {
            TransactionsManager_mock =
                std::make_unique<TransactionsManager_NiceMock>();
        }
    }

    static TransactionsManager_Mock& mock()
    {
        return *TransactionsManager_mock;
    }

private:
    explicit TransactionsManager(app::CoreContext& ctx) noexcept
        : app::Service("upd::TransactionsManager")
        , ctx_{ctx}
    {}

    static std::unique_ptr<TransactionsManager>& instance() noexcept
    {
        static std::unique_ptr<TransactionsManager> instance_;
        return instance_;
    }

public:
    static TransactionsManager& create(app::CoreContext& context) noexcept
    {

        instance().reset(new TransactionsManager(context));
        return *instance();
    }
    static TransactionsManager& get() noexcept
    {
        if (not instance()) {
            std::abort();
        }
        return *instance();
    }

    static void destroy() noexcept { instance().reset(); }

    // copy semantics
    TransactionsManager(const TransactionsManager&)            = delete;
    TransactionsManager& operator=(const TransactionsManager&) = delete;

    // move semantic
    TransactionsManager(TransactionsManager&&)            = delete;
    TransactionsManager& operator=(TransactionsManager&&) = delete;

    ~TransactionsManager() = default;

    ucm::lib::fsm::UCMStateCache& ucm_state_cache() noexcept
    {
        return mock().ucm_state_cache();
    }

    void expire() noexcept {}

    bool trans_destroy(const id_type&) noexcept
    {
        return mock().trans_destroy();
    }

    void group_destroy(const id_type&) {}

    bool broadcast_group_states() noexcept
    {
        return mock().broadcast_group_states();
    };

    std::shared_ptr<Transaction> trans_create(const id_type&)
    {
        return mock().trans_create();
    }

    std::shared_ptr<Transaction> trans_lookup(const id_type&)
    {
        return mock().trans_lookup();
    }

    std::shared_ptr<Transaction> trans_remove(const id_type&)
    {
        return mock().trans_remove();
    }

    std::shared_ptr<TransactionGroup> group_create(const id_type&)
    {
        return mock().group_create();
    }

    std::shared_ptr<TransactionGroup> group_lookup(const id_type&)
    {
        return mock().group_lookup();
    }

    std::shared_ptr<TransactionGroup> group_remove(const id_type&)
    {
        return mock().group_remove();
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

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTIONS_MANAGER_H_
