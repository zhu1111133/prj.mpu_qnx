//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_group.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_

#include <mutex>
#include <chrono>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ara/core/result.h"
#include "ucm/lib/fun/set.h"
#include "ucm/lib/upd/cache.h"
#include "ucm/lib/upd/group_phase.h"
#include "ucm/lib/upd/group_state.h"
#include "ucm/lib/upd/transaction.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/transaction_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionGroup final : public utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, Constructor_Correct);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, Constructor_NoFolder);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, path_exists);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, path_create);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, t_path_make);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, expire);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, clear);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, create);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, remove);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, lookup);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, revert);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, transfer_info);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, files_delete_positive);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, key);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, stm_update_enter);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, stm_update_leave);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, check_methods);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, restore_state);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, restore_ucm_state);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, restore_ucm_kActivating);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, restore_ucm_kVerifying);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, activate);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, verify);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, rollback);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, exec_group_phase);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, verify_eligable);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, request_stm_reset);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionGroup, check_reset_needed);
#endif
    using callback_type  = Cache<Transaction>::callback_type;
    using predicate_type = Cache<Transaction>::predicate_type;

    static void path_create(const fun::string& path);
    static bool path_exists(const fun::string& path) noexcept;
    static void path_remove(const fun::string& path);

    static fun::string
    g_path_make(const id_type& id, lib::fun::string_view rootfs);

    static lib::fun::string_view scratch_path(app::CoreContext& core_context);

public:
    explicit TransactionGroup(const id_type& group, app::CoreContext& context,
                              Cache<Transaction>& cache);

    TransactionGroup(TransactionGroup&&) noexcept   = delete;
    TransactionGroup& operator=(TransactionGroup&&) = delete;

    TransactionGroup(const TransactionGroup&)            = delete;
    TransactionGroup& operator=(const TransactionGroup&) = delete;

    virtual ~TransactionGroup();

    //void files_delete();

    GroupState& state() noexcept;

    const id_type& key() const noexcept;

    void clear() noexcept;

    void expire(const std::chrono::seconds& interval) noexcept;

    //void destroy(const id_type& key);

    /// @brief Restore the state for the whole group
    lib::err::Error restore_state() noexcept;

    std::shared_ptr<Transaction> create();

    std::shared_ptr<Transaction> lookup(const id_type& key) noexcept;

    std::shared_ptr<Transaction> remove(const id_type& key) noexcept;

    ara_error_type revert() noexcept;

    ara_error_type finish() noexcept;

    ara_error_type activate() noexcept;

    ara_error_type verify() noexcept;

    ara_error_type rollback() noexcept;

    fun::vector<TransferInfo> transfer_info() const;

    /// @brief A generic method to create a set, quering all Transactions.
    ///
    /// @param conf The method from pkg::mnf::SectionUpdate to return the
    /// required configuration.
    /// @param pred Predicate that allows/denies inclusion of the transaction's
    /// values in the set.
    /// @return Unique collection of the selected configuration elements.
    /// @throws Underlying methods may throw, so proper handling should be done
    /// by the caller.
    fun::set<fun::string> get_fgroups(
        pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*conf)() const,
        std::function<bool(const std::shared_ptr<Transaction>&)> pred) const;

    /// @brief Create a fun::set from configurations of all transactions.
    ///
    /// @param conf The method from pkg::mnf::SectionUpdate to return the
    /// required configuration.
    /// @return Unique collection of the selected configuration elements.
    /// @throws Underlying methods may throw, so proper handling should be done
    /// by the caller.
    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*conf)()
                    const) const;

    /// @brief Create a fun::set from configurations of transactions for a state
    ///
    /// @param state The required state for each Transaction.
    /// @param conf The method from pkg::mnf::SectionUpdate to return the
    /// required configuration.
    /// @return Unique collection of the selected configuration elements.
    /// @throws Underlying methods may throw, so proper handling should be done
    /// by the caller.
    fun::set<fun::string>
    get_fgroups(pkg::mnf::FunctionGroupList (pkg::mnf::Manifest::*conf)() const,
                Transaction::State s) const;

    bool any(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept;
    bool all(std::function<bool(std::shared_ptr<Transaction>&)>&& cb) noexcept;

    bool all(std::function<bool(const std::shared_ptr<Transaction>&)>&& cb)
        const noexcept;

    void last_error(const lib::swc::aerror_type& error) noexcept;
    const lib::swc::aerror_type& last_error() const noexcept;

    bool create_hrecord(lib::swc::result_type const& resolution,
                        lib::swc::aerror_type const& error,
                        Transaction::State const& state);

    /// @brief Rollback eligable transactions.
    lib::err::Error rollback_eligable() noexcept;

    /// @brief Verify eligable transactions.
    lib::err::Error verify_eligable() noexcept;

    /// @brief Requests a STM reset.
    void request_stm_reset() noexcept;

    /// @brief Checks if a reset is necessary and performs it
    /// @return true if a reset should have been done
    bool check_reset_needed() noexcept;

private:
    id_type id_;
    GroupState state_;
    fun::string fsroot_;
    app::CoreContext& context_;
    Cache<Transaction>& cache_;
    TransactionFactory factory_;
    size_t reboot_timeout_;
    lib::swc::aerror_type last_error_{};

    template <typename T>
    using Result = ::ara::core::Result<T, ara_error_type>;

    ara_error_type stm_update_enter() noexcept;

    ara_error_type stm_update_leave() noexcept;

    /// @brief Scan the group folder and restore the transactions' states.
    lib::err::Error restore_swp_state() noexcept;

    /// @brief Reastore the global state for the group.
    lib::err::Error restore_ucm_state() noexcept;

    lib::err::Error restore_ucm_kInvalid() noexcept;

    lib::err::Error restore_ucm_kIdle() noexcept;

    lib::err::Error restore_ucm_kReady() noexcept;

    //lib::err::Error restore_ucm_kFinish() noexcept;

    lib::err::Error restore_ucm_kActivated() noexcept;

    lib::err::Error
    restore_ucm_kVerifying(const GroupState::Type& curr) noexcept;

    lib::err::Error restore_ucm_kProcessing() noexcept;

    lib::err::Error restore_ucm_kCleaningup() noexcept;

    lib::err::Error
    restore_ucm_kActivating(const GroupState::Type& curr) noexcept;

    lib::err::Error restore_ucm_kRolledBack() noexcept;

    lib::err::Error restore_ucm_kRollingBack() noexcept;

    err::Error exec_group_phase(GroupPhase& phase,
                                GroupPhase::SwPackageList&& swplist) noexcept;
};

inline GroupState& TransactionGroup::state() noexcept
{
    return state_;
}

inline const id_type& TransactionGroup::key() const noexcept
{
    return id_;
}

inline void
TransactionGroup::last_error(const lib::swc::aerror_type& error) noexcept
{
    log_debug() << "TransactionGroup::last_error("
                << static_cast<uint64_t>(error) << ")";
    // return value is suppressed since -all- method is only used to iterate over all cached elements
    // coverity[autosar_cpp14_a8_4_11_violation] The shared_ptr& is used since the signature of the lambda requires it.
    static_cast<void>(cache_.all([&](std::shared_ptr<Transaction>& arg) {
        arg->last_error(error);
        return true;  // continue to iterate
    }));
    last_error_ = error;
}

inline const lib::swc::aerror_type&
TransactionGroup::last_error() const noexcept
{
    return last_error_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_GROUP_H_
