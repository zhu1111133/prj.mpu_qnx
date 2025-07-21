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

/// @file         ucm/lib/upd/transaction_group.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_

#include <mutex>
#include <chrono>

#include "ucm/lib/types.h"
#include "ara/core/result.h"
#include "ucm/lib/fun/set.h"
#include "ucm/lib/upd/cache.h"
#include "ucm/lib/upd/group_state.h"
#include "ucm/lib/upd/transaction.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/pkg/mnf/model/function_group_list.h"

// only present in mock, not in original file
#include "ucm/lib/fun/vector.h"
#include <algorithm>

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
class TransactionGroup final
    : public utl::ObjectLocker
    , virtual protected ucm::mock::Sequence
{
public:
    fun::vector<std::shared_ptr<Transaction>> __mock_vector{};

    explicit TransactionGroup(const id_type&, app::CoreContext&,
                              Cache<Transaction>&)
    {}

    TransactionGroup(TransactionGroup&&) noexcept   = delete;
    TransactionGroup& operator=(TransactionGroup&&) = delete;

    TransactionGroup(const TransactionGroup&)            = delete;
    TransactionGroup& operator=(const TransactionGroup&) = delete;

    virtual ~TransactionGroup() {}

    void files_delete() { pop<void>(); }

    GroupState& state() noexcept { return pop<GroupState&>(); }

    const id_type& key() const noexcept { return pop<id_type const&>(); }

    void clear() noexcept { pop<void>(); }

    void expire(const std::chrono::seconds&) noexcept { pop<void>(); }

    void destroy(const id_type&) { pop<void>(); }

    lib::err::Error restore_state() noexcept { return pop<lib::err::Error>(); }

    std::shared_ptr<Transaction> create()
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    std::shared_ptr<Transaction> lookup(const id_type&)
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    std::shared_ptr<Transaction> remove(const id_type&)
    {
        return pop<std::shared_ptr<Transaction>>();
    }

    __attribute__((warn_unused_result)) ara_error_type revert() noexcept
    {
        return pop<ara_error_type>();
    }

    __attribute__((warn_unused_result)) ara_error_type finish() noexcept
    {
        return pop<ara_error_type>();
    }

    __attribute__((warn_unused_result)) ara_error_type activate() noexcept
    {
        return pop<ara_error_type>();
    }

    __attribute__((warn_unused_result)) ara_error_type verify() noexcept
    {
        return pop<ara_error_type>();
    }

    __attribute__((warn_unused_result)) ara_error_type rollback() noexcept
    {
        return pop<ara_error_type>();
    }

    fun::vector<TransferInfo> transfer_info() const
    {
        return pop<fun::vector<TransferInfo>>();
    }

    fun::set<fun::string> get_fgroups(
        pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)() const,
        std::function<bool(const std::shared_ptr<Transaction>&)> predicate)
    {
        auto transactionp{pop<const std::shared_ptr<Transaction>>()};
        if (predicate(transactionp)) {
            return pop<fun::set<fun::string>>();
        }
        else {
            return fun::set<fun::string>{};
        }
    }

    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)()
                    const) const
    {
        return pop<fun::set<fun::string>>();
    }

    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)() const,
                Transaction::State) const
    {
        return pop<fun::set<fun::string>>();
    }

    bool any(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept
    {
        if (not __mock_vector.empty()) {
            return std::any_of(__mock_vector.begin(), __mock_vector.end(), cb);
        }
        return pop<bool>();
    }

    bool all(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept
    {
        if (not __mock_vector.empty()) {
            return std::all_of(__mock_vector.begin(), __mock_vector.end(), cb);
        }
        return pop<bool>();
    }

    bool all(std::function<bool(const std::shared_ptr<Transaction>&)>&& cb)
        const noexcept
    {
        if (not __mock_vector.empty()) {
            return std::all_of(__mock_vector.begin(), __mock_vector.end(), cb);
        }
        return pop<bool>();
    }

    void last_error(const lib::swc::aerror_type&) noexcept {}
    const lib::swc::aerror_type& last_error() const noexcept
    {
        return pop<lib::swc::aerror_type&>();
    }

    bool create_hrecord(lib::swc::result_type const&,
                        lib::swc::aerror_type const&, Transaction::State const&)
    {
        return true;
    }

    lib::err::Error rollback_eligable() noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error verify_eligable() noexcept
    {
        return pop<lib::err::Error>();
    }

    /// @brief Requests a STM reset.
    void request_stm_reset() noexcept {}

    bool check_reset_needed() noexcept { return pop<bool>(); }
};
#else

class TransactionGroup final : public utl::ObjectLocker
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class TransactionGroup_Mock
    {
    public:
        MOCK_METHOD(GroupState&, state, (), (noexcept));
        MOCK_METHOD(const id_type&, key, (), (const, noexcept));
        MOCK_METHOD(lib::err::Error, restore_state, (), (noexcept));
        MOCK_METHOD(std::shared_ptr<Transaction>, create, ());
        MOCK_METHOD(std::shared_ptr<Transaction>, lookup, ());
        MOCK_METHOD(std::shared_ptr<Transaction>, remove, ());
        MOCK_METHOD(ara_error_type, revert, (), (noexcept));
        MOCK_METHOD(ara_error_type, finish, (), (noexcept));
        MOCK_METHOD(ara_error_type, activate, (), (noexcept));
        MOCK_METHOD(ara_error_type, verify, (), (noexcept));
        MOCK_METHOD(ara_error_type, rollback, (), (noexcept));
        MOCK_METHOD(fun::vector<TransferInfo>, transfer_info, (), (const));

        MOCK_METHOD(fun::set<fun::string>, get_fgroups, (), (const));
        MOCK_METHOD(bool, any,
                    (std::function<bool(std::shared_ptr<Transaction>&)> && cb),
                    (noexcept));
        MOCK_METHOD(bool, all,
                    (std::function<bool(std::shared_ptr<Transaction>&)> && cb),
                    (noexcept));
        MOCK_METHOD(bool, all,
                    (std::function<bool(const std::shared_ptr<Transaction>&)> &&
                     cb),
                    (noexcept));
        MOCK_METHOD(const lib::swc::aerror_type&, last_error, (),
                    (const, noexcept));

        MOCK_METHOD(bool, create_hrecord, ());

        MOCK_METHOD(lib::err::Error, rollback_eligable, (), (noexcept));
        MOCK_METHOD(lib::err::Error, verify_eligable, (), (noexcept));

        MOCK_METHOD(void, request_stm_reset, (), (noexcept));
        MOCK_METHOD(bool, check_reset_needed, (), (noexcept));

        TransactionGroup_Mock()
        {
            using testing::_;
            using testing::An;
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, state()).WillByDefault(ReturnRef(default_state_));
            ON_CALL(*this, key()).WillByDefault(ReturnRef(default_key_));
            ON_CALL(*this, restore_state())
                .WillByDefault(Return(default_error_));
            ON_CALL(*this, create())
                .WillByDefault(Return(default_transaction_));
            ON_CALL(*this, lookup())
                .WillByDefault(Return(default_transaction_));
            ON_CALL(*this, remove())
                .WillByDefault(Return(default_transaction_));
            ON_CALL(*this, revert()).WillByDefault(Return(default_ara_error_));
            ON_CALL(*this, finish()).WillByDefault(Return(default_ara_error_));
            ON_CALL(*this, activate())
                .WillByDefault(Return(default_ara_error_));
            ON_CALL(*this, verify()).WillByDefault(Return(default_ara_error_));
            ON_CALL(*this, rollback())
                .WillByDefault(Return(default_ara_error_));
            ON_CALL(*this, transfer_info())
                .WillByDefault(Return(default_transfer_info_));
            ON_CALL(*this, get_fgroups())
                .WillByDefault(Return(default_fgroups_));
            ON_CALL(
                *this,
                any(An<std::function<bool(std::shared_ptr<Transaction>&)>&&>()))
                .WillByDefault(Return(default_bool_));
            ON_CALL(
                *this,
                all(An<std::function<bool(std::shared_ptr<Transaction>&)>&&>()))
                .WillByDefault(Return(default_bool_));
            ON_CALL(*this, all(An<std::function<bool(
                                   const std::shared_ptr<Transaction>&)>&&>()))
                .WillByDefault(Return(default_bool_));

            ON_CALL(*this, last_error())
                .WillByDefault(ReturnRef(default_aerror_));
            ON_CALL(*this, create_hrecord())
                .WillByDefault(Return(default_bool_));
            ON_CALL(*this, rollback_eligable())
                .WillByDefault(Return(default_error_));
            ON_CALL(*this, verify_eligable())
                .WillByDefault(Return(default_error_));
            ON_CALL(*this, request_stm_reset()).WillByDefault(Return());
            ON_CALL(*this, check_reset_needed())
                .WillByDefault(Return(default_bool_));
        }

    private:
        id_type default_key_{};
        GroupState default_state_{default_key_};
        lib::err::Error default_error_{lib::err::no_ara_error()};
        std::shared_ptr<Transaction> default_transaction_{};
        ara_error_type default_ara_error_{};
        fun::vector<TransferInfo> default_transfer_info_{};
        fun::set<fun::string> default_fgroups_{};
        bool default_bool_{false};
        const lib::swc::aerror_type default_aerror_{};
    };

#pragma GCC diagnostic pop

    using TransactionGroup_NiceMock =
        ::testing::NiceMock<TransactionGroup_Mock>;
    using TransactionGroup_MockPtr = std::unique_ptr<TransactionGroup_NiceMock>;
    static TransactionGroup_MockPtr TransactionGroup_mock;

    static void make_mock()
    {
        if (not TransactionGroup_mock) {
            TransactionGroup_mock =
                std::make_unique<TransactionGroup_NiceMock>();
        }
    }

    static TransactionGroup_Mock& mock() { return *TransactionGroup_mock; }

    explicit TransactionGroup(const id_type&, app::CoreContext&,
                              Cache<Transaction>&)
    {
        make_mock();
    }

    TransactionGroup(TransactionGroup&&) noexcept   = delete;
    TransactionGroup& operator=(TransactionGroup&&) = delete;

    TransactionGroup(const TransactionGroup&)            = delete;
    TransactionGroup& operator=(const TransactionGroup&) = delete;

    virtual ~TransactionGroup() {}

    GroupState& state() noexcept { return mock().state(); }
    const id_type& key() const noexcept { return mock().key(); }
    lib::err::Error restore_state() noexcept { return mock().restore_state(); }

    void clear() noexcept {}
    void destroy(const id_type&) {}
    void expire(const std::chrono::seconds&) noexcept {}
    void files_delete() {}

    std::shared_ptr<Transaction> create() { return mock().create(); }

    std::shared_ptr<Transaction> lookup(const id_type&)
    {
        return mock().lookup();
    }

    std::shared_ptr<Transaction> remove(const id_type&)
    {
        return mock().remove();
    }

    __attribute__((warn_unused_result)) ara_error_type revert() noexcept
    {
        return mock().revert();
    }

    __attribute__((warn_unused_result)) ara_error_type finish() noexcept
    {
        return mock().finish();
    }

    __attribute__((warn_unused_result)) ara_error_type activate() noexcept
    {
        return mock().activate();
    }

    __attribute__((warn_unused_result)) ara_error_type verify() noexcept
    {
        return mock().verify();
    }

    __attribute__((warn_unused_result)) ara_error_type rollback() noexcept
    {
        return mock().rollback();
    }

    fun::vector<TransferInfo> transfer_info() const
    {
        return mock().transfer_info();
    }

    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)() const,
                std::function<bool(const std::shared_ptr<Transaction>&)>) const
    {
        return mock().get_fgroups();
    }

    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)()
                    const) const
    {
        return mock().get_fgroups();
    }

    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*)() const,
                Transaction::State) const
    {
        return mock().get_fgroups();
    }

    bool any(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept
    {
        return mock().any(std::move(cb));
    }

    bool all(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept
    {
        return mock().all(std::move(cb));
    }

    bool all(std::function<bool(const std::shared_ptr<Transaction>&)>&& cb)
        const noexcept
    {
        return mock().all(std::move(cb));
    }

    void last_error(const lib::swc::aerror_type&) noexcept {}

    const lib::swc::aerror_type& last_error() const noexcept
    {
        return mock().last_error();
    }

    bool create_hrecord(lib::swc::result_type const&,
                        lib::swc::aerror_type const&, Transaction::State const&)
    {
        return mock().create_hrecord();
    }

    lib::err::Error rollback_eligable() noexcept
    {
        return mock().rollback_eligable();
    }

    lib::err::Error verify_eligable() noexcept
    {
        return mock().verify_eligable();
    }

    /// @brief Requests a STM reset.
    void request_stm_reset() noexcept {}

    bool check_reset_needed() noexcept { return mock().check_reset_needed(); }
};

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_
