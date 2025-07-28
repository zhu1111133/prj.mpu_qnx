// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/helpers/ucm/ara/lib/helpers.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD_HELPERS_H_
#define UCMS_PLATFORM__UCM_LIB_UPD_HELPERS_H_

#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/types.h"
#include "ucm/lib/upd/group_phase.h"
#include "ucm/lib/upd/transaction_group.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ara/core/optional.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

using ARATypes           = ucm::lib::ara::ARATypes;
using SwPackageList      = ucm::lib::upd::GroupPhase::SwPackageList;
using Transaction        = ucm::lib::upd::Transaction;
using TransactionGroup   = ucm::lib::upd::TransactionGroup;
using TransactionManager = ucm::lib::upd::TransactionsManager;

constexpr std::uint32_t transaction_group() noexcept
{
    return id_type(0);
}

#ifndef UCMS_GMOCK_TESTING
bool all_ok(ARATypes::ApplicationErrorsType& error, TransactionGroup&,
            ARATypes::ApplicationErrorsType (Transaction::*)(),
            Transaction::State)
{
    error = ucm::mock::Sequence::pop<ARATypes::ApplicationErrorsType>();
    return error != ARATypes::ApplicationErrorsType::Ok;
}

std::shared_ptr<TransactionGroup> get_group(TransactionManager&) noexcept
{
    return ucm::mock::Sequence::pop<std::shared_ptr<TransactionGroup>>();
}

std::shared_ptr<Transaction>
get_transaction(TransactionManager&, ARATypes::TransferIdType) noexcept
{
    return ucm::mock::Sequence::pop<std::shared_ptr<Transaction>>();
}

bool remove_from_store(TransactionManager&, ARATypes::TransferIdType) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

void swplist_collect(Transaction::State, TransactionGroup&,
                     SwPackageList& swplist) noexcept
{
    swplist.emplace_back(ucm::mock::Sequence::pop<ucm::lib::pkg::SwPackage&>());
}

bool is_finish_eligable(const Transaction&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

bool any_state(TransactionGroup&, Transaction::State)
{
    return ucm::mock::Sequence::pop<bool>();
}

bool check_block_counter(const Transaction&, const std::uint64_t) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

::ara::core::Optional<fun::vector<fun::string>>
get_fgroups(TransactionGroup&,
            fun::vector<ucm::lib::pkg::mnf::SwCluster::PassFGsToSTMEnum>,
            fun::vector<upd::Transaction::State>) noexcept
{
    return ucm::mock::Sequence::pop<::ara::core::Optional<fun::vector<fun::string>>>();
}

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class Helpers_Mock
{
public:
    MOCK_METHOD(bool, all_ok, (ARATypes::ApplicationErrorsType&));
    MOCK_METHOD(std::shared_ptr<TransactionGroup>, get_group, (), (noexcept));
    MOCK_METHOD(std::shared_ptr<Transaction>, get_transaction, (), (noexcept));
    MOCK_METHOD(bool, remove_from_store, (), (noexcept));
    MOCK_METHOD(bool, is_finish_eligable, (), (noexcept));
    MOCK_METHOD(bool, any_state, (), ());
    MOCK_METHOD(bool, check_block_counter, (), (noexcept));
    MOCK_METHOD(::ara::core::Optional<fun::vector<fun::string>>, get_fgroups, (), (noexcept));

    Helpers_Mock()
    {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ReturnRef;

        ON_CALL(*this, all_ok(_))
            .WillByDefault([](ARATypes::ApplicationErrorsType& err) {
                err = ARATypes::ApplicationErrorsType::Ok;
                return true;
            });
        ON_CALL(*this, get_group()).WillByDefault(Return(nullptr));
        ON_CALL(*this, get_transaction()).WillByDefault(Return(nullptr));
        ON_CALL(*this, remove_from_store()).WillByDefault(Return(true));
        ON_CALL(*this, is_finish_eligable()).WillByDefault(Return(true));
        ON_CALL(*this, any_state()).WillByDefault(Return(true));
        ON_CALL(*this, check_block_counter()).WillByDefault(Return(true));
        ON_CALL(*this, get_fgroups())
            .WillByDefault(Return(::ara::core::Optional<fun::vector<fun::string>>{fun::vector<fun::string>{}}));
    }
};

#pragma GCC diagnostic pop

using Helpers_NiceMock = ::testing::NiceMock<Helpers_Mock>;
using Helpers_MockPtr  = std::unique_ptr<Helpers_NiceMock>;
extern Helpers_MockPtr Helpers_mock;

inline Helpers_MockPtr make_helpers_mock()
{
    return std::make_unique<Helpers_NiceMock>();
}

inline Helpers_Mock& helpers_mock()
{
    return *Helpers_mock;
}

inline bool
all_ok(ARATypes::ApplicationErrorsType& err, TransactionGroup&,
       ARATypes::ApplicationErrorsType (Transaction::*)(), Transaction::State)
{
    return helpers_mock().all_ok(err);
}

inline std::shared_ptr<TransactionGroup> get_group(TransactionManager&) noexcept
{
    return helpers_mock().get_group();
}

inline std::shared_ptr<Transaction>
get_transaction(TransactionManager&, ARATypes::TransferIdType) noexcept
{
    return helpers_mock().get_transaction();
}

inline bool
remove_from_store(TransactionManager&, ARATypes::TransferIdType) noexcept
{
    return helpers_mock().remove_from_store();
}

inline void
swplist_collect(Transaction::State, TransactionGroup&, SwPackageList&) noexcept
{}

inline bool is_finish_eligable(const Transaction&) noexcept
{
    return helpers_mock().is_finish_eligable();
}

inline bool any_state(TransactionGroup&, Transaction::State)
{
    return helpers_mock().any_state();
}

inline bool
check_block_counter(const Transaction&, const std::uint64_t) noexcept
{
    return helpers_mock().check_block_counter();
}

inline ::ara::core::Optional<fun::vector<fun::string>>
get_fgroups(TransactionGroup&,
            fun::vector<ucm::lib::pkg::mnf::SwCluster::PassFGsToSTMEnum>,
            fun::vector<upd::Transaction::State>) noexcept
{
    return helpers_mock().get_fgroups();
}

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD_HELPERS_H_
