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

/// @file         ucm/ara/api/package_manager_ara.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_
#define UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_

#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ara/api/proc_trnsf_counters.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/service.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fsm/ucm_state_machine.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/rte/stm/service.h"
#include "ucm/lib/rte/stm/ucm_state.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/types.h"
#include "ucm/lib/upd/group_phase.h"
#include "ucm/lib/upd/transactions_manager.h"

/// @addtogroup bosch_vrte_ucm_ara_api
/// @{
namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

using ARATypes = ucm::lib::ara::ARATypes;  /// Use ARA types

/// @class PackageManagerAra
/// @ingroup bosch_vrte_ucm_ara_api
/// @brief Internal package manager API's of UCM.
///
class PackageManagerAra
{

/// Friend class for unit tests.
#if defined(UCMS_GTEST_SOURCES)
    // clang-format off
    friend class Test_ucm_ara_api_package_manager;
    friend class Test_ucm_ara_api_package_manager_ara;
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, TransferStart_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, TransferStart_InsufficientMemory_AddTransfer);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, TransferStart_InsufficientMemory_TransCreate);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, TransferStart_UploadStartError);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_Streaming);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_CancelError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_CancelError_PrevError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_InvalidTransactionGroup);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertProcessing_TransactionNotInInstallingOrStreamingState);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertReady_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertReady_ExecGroupPhaseError_Setup);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertReady_ExecGroupPhaseError_Perform);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertReady_ExecGroupPhaseError_Verify);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, RevertReady_NoGroupPhase);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, activate_processed_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, activate_processed_Success_NoFGVec);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, activate_processed_StmActivateError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, activate_processed_GroupPhaseError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, activate_processed_NoGroupPhase);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_Success_NoFGVec);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_Success_NothingToRollback);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_STMRollbackError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_AllOkError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_PhaseRollbackError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_STMVerifyError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, rollback_activated_ResetNeeded);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, stm_update_enter_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, stm_update_enter_Failure);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, stm_update_leave_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, stm_update_leave_Failure);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, exec_group_phase_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, exec_group_phase_SetupError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, exec_group_phase_PerformError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, exec_group_phase_VerifyError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, exec_group_phase_PreviousError);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, sanitize_trblock_size_DefaultSize);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, sanitize_trblock_size_MaxSize);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, sanitize_trblock_size_ValidSize);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, set_state_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, set_state_StateChangeFailure);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, set_state_DryRun);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, set_step_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, set_step_DryRun);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, update_processing_counters_StreamSuccess);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, update_processing_counters_StreamDelTransferError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, update_processing_counters_StreamAddProcessingError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, update_processing_counters_NonStreamSuccess);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, update_processing_counters_NonStreamAddProcessingError);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, verify_activated_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, verify_activated_Success_NoFgVec);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, verify_activated_GroupPhaseError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, verify_activated_StmVerifyError);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, verify_activated_NoGroupPhase);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, ucm_state_ReturnsUCMState);

    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, finalize_processing_Success);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, finalize_processing_ActiveSessions);
    FRIEND_TEST(Test_ucm_ara_api_package_manager_ara, finalize_processing_NoProcessedPackages);

    // clang-format on
#endif

    using State            = ucm::lib::fsm::UCMStateName;
    using SStep            = ucm::lib::fsm::UCMStateStep;
    using SInput           = ucm::lib::fsm::UCMStateInput;
    using SStat            = ucm::lib::fsm::OpStatusCode;
    using SValue           = ucm::lib::fsm::OpStateValue;
    using TransactionGroup = ucm::lib::upd::TransactionGroup;
    using Transaction_t    = ucm::lib::upd::Transaction;
    using RevertCtr_t      = ucm::lib::utl::SafeValue<uint32_t>::Revert;

private:
    static std::mutex cntmutex_;
    static std::size_t counter_;

    static std::size_t counter_pp() noexcept;

    /// \brief Get the block size used for transfers.
    /// \return Block size used for transfers.
    uint32_t sanitize_trblock_size() const noexcept;

public:
    /// Explicit constructor
    explicit PackageManagerAra(const ucm::lib::cfg::Table& config,
                               ucm::lib::swc::db::Service& swcdbs,
                               ucm::lib::rte::stm::UCM_State& ucm_state,
                               ucm::lib::rte::stm::Service& stm_service,
                               ucm::lib::fsm::Service& fsm_service,
                               ucm::lib::upd::TransactionsManager& tmanager);

    /// Copy Semantics
    PackageManagerAra(const PackageManagerAra&) = delete;

    /// Copy Semantics
    PackageManagerAra& operator=(const PackageManagerAra&) = delete;

    /// Move Semantics
    PackageManagerAra(PackageManagerAra&&) = delete;

    /// Move Semantics
    PackageManagerAra& operator=(PackageManagerAra&&) = delete;

    /// Virtual default destructor
    virtual ~PackageManagerAra() = default;

    /// \brief Start the transfer of a Software Package.
    ///
    /// \param [IN] size Size of the expected Software Package
    /// \return new TransferIdType
    /// \note the size is size of the Manifest.
    ///
    /// \details The size of the Software Package to be transferred to UCM must be
    /// provided. UCM will generate a Transfer ID for subsequent calls to
    /// TransferData, TransferExit, ProcessSwPackage, DeleteTransfer
    ucm::lib::fun::Result<ARATypes::TransferIdType, ucm::lib::err::Error>
    TransferStart(std::uint64_t size);

    /// \brief Block-wise transfer of an artifact to UCM.
    /// This can be an installation package or an image file
    /// \param [IN] id transfer id of artifact in sequence
    /// \param [IN] data Data
    /// \param [IN] blockCounter counter to check for lost blocks
    /// \return Error state
    ucm::lib::err::Error TransferData(ARATypes::TransferIdType id,
                                      const ARATypes::ByteVectorType& data,
                                      const std::uint64_t blockCounter);

    /// \brief Indicate end of file transfer.
    /// \param [IN] id transfer id of artifact in sequence
    /// \return Error state
    ucm::lib::err::Error TransferExit(ARATypes::TransferIdType id);

    /// \brief Delete a transfered Software Package
    /// \param [IN] id number of artifact in sequence
    /// \retval Error state
    ARATypes::ApplicationErrorsType
    DeleteTransfer(const ARATypes::TransferIdType id);

    /// \brief Install update package (in passive location) as "transaction::install"
    /// \param [IN] id number of artifact in sequence
    /// \return Error state
    ARATypes::ApplicationErrorsType
    ProcessSwPackage(ARATypes::TransferIdType id);

    /// \brief Revert the changes done by processing (ProcessSwPackage)
    /// of one or several software packages.
    ARATypes::ApplicationErrorsType RevertProcessedSwPackages();

    /// @brief Return progress of the currently processed Software Package.
    /// @param[in] id The Transfer ID of the Software Package
    /// @param[in] progress Reference to progress information
    /// @return Application Errors -Transfer ID is invalid.
    ARATypes::ApplicationErrorsType
    GetSwProcessProgress(ARATypes::TransferIdType id,
                         std::uint8_t& progress) const;

    /// \brief Aborts an ongoing processing of a Software Package.
    /// \return Error state
    ARATypes::ApplicationErrorsType Cancel(ARATypes::TransferIdType id) const;

    /// \brief Activates the processed components.
    /// \return Error state
    ARATypes::ApplicationErrorsType
    Activate(ARATypes::ActivateOptionType Action);

    /// \brief Rollback the system to the state before the packages were processed.
    /// \return Error state
    ARATypes::ApplicationErrorsType Rollback();

    /// \brief Method for clean up.
    /// \return Error state
    ///
    /// \details This method finishes the processing for the current set of
    /// processed Software Packages.It does a cleanup of all data of the
    /// processing including the sources of the Software Packages.
    ARATypes::ApplicationErrorsType Finish();

    /// \brief Getter method to retrieve actions that have been performed by UCM
    ///        in a given time interval.
    /// \param [IN] timestamp_ge Lowest timestamp, included
    /// \param [IN] timestamp_lt Highest timestamp, excluded
    /// \param [OUT] History log
    ARATypes::GetHistoryVectorType
    GetHistory(const uint64_t timestamp_ge, const uint64_t timestamp_lt) const;

    /// \brief The method returns a list of the SoftwareClusters in kPresent state
    /// \return List of installed SoftwareClusters that are in state kPresent.
    ARATypes::SwClusterInfoVectorType GetSwClusterInfo() const;

    /// \brief Get change info of software clusters.
    /// \return List of SoftwareClusters that are in state kAdded,kUpdated or kRemoved.
    ///
    /// \details This method returns a list pending changes to the set of
    /// SoftwareClusters on the adaptive platform. The returned list includes
    /// all SoftwareClusters that are to be added, updated or removed.
    /// The list of changes is extended in the course of processing
    /// Software Packages.
    ARATypes::SwClusterInfoVectorType GetSwClusterChangeInfo() const;

    /// \brief This method returns the Software Packages that available in UCM.
    /// \return List of Software Packages.
    ARATypes::SwPackageInfoVectorType GetSwPackages() const;

    /// \brief Get the current status.
    /// \return Current Status of UCM
    ARATypes::PackageManagementStatusType CurrentStatus() const;

    /// \brief Get the id of the UCM subordinate.
    /// \return Id of the UCM subordinate
    ucm::lib::fun::string GetId() const;

    /// @brief Returns the general information of the Software Clusters
    /// present in the platform
    /// @param[out] SwDescVectorType
    /// SwClusterDescription for the list of SoftwareClusters present in the platform.
    ARATypes::SwDescVectorType GetSwClusterDescription() const;

    /// \brief Get the UCM state.
    /// \return State of the UCM
    ucm::lib::rte::stm::UCM_State& ucm_state() const noexcept;

    void ucmstate_restore() noexcept;

    std::uint32_t max_trblock_size() const noexcept;

private:
    // revert when in processing state, i.e. cancel
    static bool revert_processing(ucm::lib::upd::TransactionGroup& group,
                                  ARATypes::ApplicationErrorsType& error);

    // revert when in ready state
    bool revert_ready(ucm::lib::upd::TransactionGroup& group,
                      ARATypes::ApplicationErrorsType& error);

    // rollback when in verifying state, i.e. cancel
    static ARATypes::ApplicationErrorsType
    rollback_verifying(ucm::lib::upd::TransactionGroup& group);

    // rollback when in activated state

    ucm::lib::err::Error
    rollback_activated(ucm::lib::upd::TransactionGroup& group,
                       ARATypes::ApplicationErrorsType& error,
                       bool internal_rollback = false);

    /// @brief Verify the activated SwCs changes.
    ///
    /// @param group The transaction group owning the affected transactions.
    /// @param error Reference to ARA error to store the result.
    /// @returns true on success, false otherwise
    ARATypes::ApplicationErrorsType
    verify_activated(ucm::lib::upd::TransactionGroup& group);

    /// @brief Prepare an FG list and send it to STM::PrepareUpdate.
    ///
    /// @param group The transaction group owning the affected transactions.
    /// @param error Reference to ARA error to store the result.
    /// @returns true on success, false otherwise
    ucm::lib::err::Error
    activate_processed(ucm::lib::upd::TransactionGroup& group,
                       ARATypes::ApplicationErrorsType& error);

    ARATypes::ApplicationErrorsType
    activate_stage_check_deps(TransactionGroup& group);

    ARATypes::ApplicationErrorsType
    activate_stage_pre_activation(TransactionGroup& group);

    ARATypes::ApplicationErrorsType
    activate_stage_reset(TransactionGroup& group);

    ARATypes::ApplicationErrorsType
    activate_stage_verify(TransactionGroup& group);

    std::mutex mutex_{};

    const ucm::lib::cfg::Table& cfg_table_;  /// Configuration table
    const ucm::lib::cfg::Model& cfg_model_;  /// Configuration model
    ucm::lib::cfg::AutosarSettings
        cfg_ara_settings_;  /// Configuration AutosarSettings
    ucm::lib::cfg::ExtendedSettings
        cfg_ext_settings_;  /// Configuration ExtendedSettings

    std::uint32_t max_trblock_size_;      ///< sanitized transfer block size
    ucm::lib::swc::db::Service& swcdbs_;  /// SW database handling
    ucm::lib::rte::stm::UCM_State& ucm_state_;  /// UCM state
    ucm::lib::rte::stm::Service& stm_service_;  /// Object for STM handling
    ucm::lib::fsm::Service& fsm_service_;       /// Object for FSM handling
    ucm::lib::upd::TransactionsManager&
        tmanager_;  /// Object for transaction manager
    std::shared_ptr<ucm::lib::upd::TransactionGroup> group_{};

    const uint32_t max_transfers_processing_;
    ProcTrnsfCounters proc_trnsf_counters_;

    bool set_state(TransactionGroup& group, SInput input,
                   SStep sstep  = SStep::kInvalid,
                   bool dry_run = false) const noexcept;
    State curr_state() const noexcept;

    void set_step(TransactionGroup& group, SStep sstep,
                  bool dry_run = false) noexcept;

    ARATypes::ApplicationErrorsType stm_update_enter() const noexcept;
    ARATypes::ApplicationErrorsType stm_update_leave() const noexcept;

    bool finalize_processing(ucm::lib::upd::TransactionGroup& group) noexcept;

    std::mutex temp_mtx_{};

    static ara_error_type exec_group_phase(
        ara_error_type prever, ucm::lib::upd::GroupPhase& phase,
        ucm::lib::upd::GroupPhase::SwPackageList&& swplist) noexcept;

    static void
    print_begin(const char* func,
                ucm::lib::fun::source_location sloc =
                    ucm::lib::fun::source_location::current()) noexcept;
    static void
    print_end(const char* func, bool is_err = false,
              ucm::lib::fun::source_location sloc =
                  ucm::lib::fun::source_location::current()) noexcept;

    ucm::lib::fsm::UCMStateMachine& ucm_sm() const noexcept;

    static bool is_streaming(const ucm::lib::upd::Transaction& trans) noexcept;

    bool update_processing_counters(bool is_stream);
};

inline std::uint32_t PackageManagerAra::max_trblock_size() const noexcept
{
    return max_trblock_size_;
}

inline ucm::lib::fsm::UCMStateMachine&
PackageManagerAra::ucm_sm() const noexcept
{
    return fsm_service_.ucm_state_machine();
}

inline bool PackageManagerAra::is_streaming(
    const ucm::lib::upd::Transaction& trans) noexcept
{
    return trans.transaction_mode() ==
           ucm::lib::upd::Transaction::TransactionMode::kStream;
}

inline PackageManagerAra::State PackageManagerAra::curr_state() const noexcept
{
    return ucm_sm().current_state();
}

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_
