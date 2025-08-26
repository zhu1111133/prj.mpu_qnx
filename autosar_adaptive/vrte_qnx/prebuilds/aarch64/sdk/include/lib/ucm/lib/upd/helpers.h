//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/helpers.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__HELPERS_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__HELPERS_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/types.h"
#include "ucm/lib/upd/group_phase.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ara/core/optional.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// \brief Transaction group
/// \return Id type of transaction group
constexpr static std::uint32_t transaction_group() noexcept
{
    return id_type(0);
}

/// @brief Calls the operator on all transactions in the group which are in the given state
/// @param error [in/out] parameter to store the error, not changed if no transaction in the group has the given state
/// @param group group for which the transactions should be checked
/// @param op operator to be applied to each transaction
/// @param state state to be checked
/// @return true if all transactions in the group with the given state have no error
///         or if no transaction in the group has the given state, check if input parameter error is ok,
///         false otherwise
bool all_ok(ucm::lib::ara::ARATypes::ApplicationErrorsType& error,
            TransactionGroup& group,
            ucm::lib::ara::ARATypes::ApplicationErrorsType (Transaction::*op)(),
            Transaction::State state);

/// @brief Gets the transaction group from the transaction manager
/// @param tmanager the transaction manager
/// @return A shared pointer to the transaction group
std::shared_ptr<TransactionGroup>
get_group(TransactionsManager& tmanager) noexcept;

/// @brief Gets the transaction with the specified ID from the transaction manager
/// @param tmanager the transaction manager
/// @param id the ID of the transaction
/// @return A shared pointer to the transaction, or nullptr if not found
std::shared_ptr<Transaction>
get_transaction(TransactionsManager& tmanager,
                ucm::lib::ara::ARATypes::TransferIdType id) noexcept;

/// @brief Removes the transaction with the specified ID from the transaction manager
/// @param tmanager the transaction manager
/// @param id the ID of the transaction to remove
/// @return true if the transaction was successfully removed, false otherwise
bool remove_from_store(TransactionsManager& tmanager,
                       ucm::lib::ara::ARATypes::TransferIdType id) noexcept;

/// @brief Collects all software packages from the group which have the given state
/// @param state the state to be checked
/// @param group the transaction group from which to collect software packages
/// @param swplist the list to store the collected software packages
void swplist_collect(Transaction::State state, TransactionGroup& group,
                     GroupPhase::SwPackageList& swplist) noexcept;

/// @brief Checks if a transaction is eligable for finish
/// @param tr the transaction to check
/// @return if the transaction is eligable for finish
bool is_finish_eligable(const Transaction& tr) noexcept;

/// @brief Checks if any transaction in the group has the given state
/// @param group the transaction group to check
/// @param state the state to check for
/// @return if any transaction in the group has the given state
bool any_state(TransactionGroup& group, Transaction::State state);

/// @brief Checks if the block counter is in a valid range for the transaction
/// @param transaction the transaction to check
/// @param blockCounter the block counter to check
/// @return if the block counter is in a valid range for the transaction
bool check_block_counter(const Transaction& transaction,
                         const std::uint64_t blockCounter) noexcept;

/// @brief Returns a list with all function groups from the transaction which have the right state and manifest configuration
/// @param group The transaction group for which the transactions should be checked
/// @param passes The PassFGsToSTMEnum values which are accepted
/// @param states The transaction states which are accepted
/// @return Empty optional if no transaction has an accepted state, FG list if at least one transaction has an accepted state, the list can be empty
::ara::core::Optional<fun::vector<fun::string>>
get_fgroups(TransactionGroup& group,
            fun::vector<ucm::lib::pkg::mnf::SwCluster::PassFGsToSTMEnum> passes,
            fun::vector<upd::Transaction::State> states) noexcept;

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__HELPERS_H_
