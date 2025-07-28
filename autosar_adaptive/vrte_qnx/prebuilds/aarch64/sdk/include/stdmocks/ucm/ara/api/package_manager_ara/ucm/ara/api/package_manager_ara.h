// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ara/api/package_manager_ara/ucm/ara/api/package_manager_ara.cpp
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_
#define UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_

#include <memory>
#include <functional>

#include "ucm/lib/types.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/rte/stm/ucm_state.h"
#include "ucm/lib/rte/stm/service.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/utl/upgrade_lock.h"
#include "ucm/lib/upd/transactions_manager.h"
#include "ara/ucm/ucmerror_error_domain.hpp"

#include "ucm/mock/sequence.h"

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
class PackageManagerAra : virtual protected ucm::mock::Sequence
{

/// Friend class for unit tests.
#if defined(UCMS_GTEST_SOURCES)
    friend class Test_ucm_ara_api_package_manager;
#endif

public:
    /// \brief Transaction group
    /// \return Id type of transaction group
    constexpr static const auto transaction_group() noexcept
    {
        return id_type(0);
    }

    /// Explicit constructor
    explicit PackageManagerAra(const ucm::lib::cfg::Table&,
                               ucm::lib::swc::db::Service&,
                               ucm::lib::rte::stm::UCM_State&,
                               ucm::lib::rte::stm::Service&,
                               ucm::lib::fsm::Service&,
                               ucm::lib::upd::TransactionsManager&)
    {
        pop<void>();
    }

    /// Copy Semantics
    PackageManagerAra(const PackageManagerAra&) = delete;

    /// Copy Semantics
    PackageManagerAra& operator=(const PackageManagerAra&) = delete;

    /// Move Semantics
    PackageManagerAra(PackageManagerAra&&) = delete;

    /// Move Semantics
    PackageManagerAra& operator=(PackageManagerAra&&) = delete;

    /// Virtual default destructor
    virtual ~PackageManagerAra() {}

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
    TransferStart(std::uint64_t)
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return ucm::lib::fun::Result<ARATypes::TransferIdType,
                                         ucm::lib::err::Error>{
                pop<ucm::lib::err::Error>()};
        }
        return pop<ARATypes::TransferIdType>();
    }

    /// \brief Block-wise transfer of an artifact to UCM.
    /// This can be an installation package or an image file
    /// \param [IN] id transfer id of artifact in sequence
    /// \param [IN] data Data
    /// \param [IN] length Length of data
    /// \param [IN] blockCounter counter to check for lost blocks
    /// \return Error state
    ucm::lib::err::Error
    TransferData(ARATypes::TransferIdType, const ARATypes::ByteVectorType&,
                 const std::uint64_t)
    {
        return pop<ucm::lib::err::Error>();
    }

    /// \brief Indicate end of file transfer.
    /// \param [IN] id transfer id of artifact in sequence
    /// \return Error state
    ucm::lib::err::Error TransferExit(ARATypes::TransferIdType)
    {
        return pop<ucm::lib::err::Error>();
    }

    /// \brief Delete a transfered Software Package
    /// \param [IN] id number of artifact in sequence
    /// \retval Error state
    ARATypes::ApplicationErrorsType
    DeleteTransfer(const ARATypes::TransferIdType)
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Install update package (in passive location) as "transaction::install"
    /// \param [IN] id number of artifact in sequence
    /// \param [IN] CRC32 safty check value
    /// \param [IN] signature security check value
    /// \return Error state
    ARATypes::ApplicationErrorsType ProcessSwPackage(ARATypes::TransferIdType)
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Revert the changes done by processing (ProcessSwPackage)
    /// of one or several software packages.
    ARATypes::ApplicationErrorsType RevertProcessedSwPackages()
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// @brief Return progress of the currently processed Software Package.
    /// @param[in] id The Transfer ID of the Software Package
    /// @param[in] progress Reference to progress information
    /// @return Application Errors -Transfer ID is invalid.
    ARATypes::ApplicationErrorsType
    GetSwProcessProgress(ARATypes::TransferIdType, std::uint8_t&)
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Aborts an ongoing processing of a Software Package.
    /// \return Error state
    ARATypes::ApplicationErrorsType Cancel(ARATypes::TransferIdType)
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Activates the processed components.
    /// \return Error state
    ARATypes::ApplicationErrorsType Activate(ARATypes::ActivateOptionType)
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Rollback the system to the state before the packages were processed.
    /// \return Error state
    ARATypes::ApplicationErrorsType Rollback()
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Method for clean up.
    /// \return Error state
    ///
    /// \details This method finishes the processing for the current set of
    /// processed Software Packages.It does a cleanup of all data of the
    /// processing including the sources of the Software Packages.
    ARATypes::ApplicationErrorsType Finish()
    {
        return pop<ARATypes::ApplicationErrorsType>();
    }

    /// \brief Getter method to retrieve all actions that have been performed by UCM.
    /// \param [OUT] History log
    void GetHistory(ARATypes::GetHistoryVectorType&) { pop<void>(); }

    ARATypes::GetHistoryVectorType GetHistory(const uint64_t, const uint64_t)
    {
        return pop<ARATypes::GetHistoryVectorType>();
    }

    /// \brief The method returns a list of the SoftwareClusters in kPresent state
    /// \return List of installed SoftwareClusters that are in state kPresent.
    ARATypes::SwClusterInfoVectorType GetSwClusterInfo()
    {
        return pop<ARATypes::SwClusterInfoVectorType>();
    }

    /// \brief Get change info of software clusters.
    /// \return List of SoftwareClusters that are in state kAdded,kUpdated or kRemoved.
    ///
    /// \details This method returns a list pending changes to the set of
    /// SoftwareClusters on the adaptive platform. The returned list includes
    /// all SoftwareClusters that are to be added, updated or removed.
    /// The list of changes is extended in the course of processing
    /// Software Packages.
    ARATypes::SwClusterInfoVectorType GetSwClusterChangeInfo()
    {
        return pop<ARATypes::SwClusterInfoVectorType>();
    }

    /// \brief This method returns the Software Packages that available in UCM.
    /// \return List of Software Packages.
    ARATypes::SwPackageInfoVectorType GetSwPackages()
    {
        return pop<ARATypes::SwPackageInfoVectorType>();
    }

    /// \brief Get the current status.
    /// \return Current Status of UCM
    ARATypes::PackageManagementStatusType CurrentStatus() const
    {
        return pop<ARATypes::PackageManagementStatusType>();
    }

    /// \brief Get the id of the UCM subordinate.
    /// \return Id of the UCM subordinate
    ucm::lib::fun::string GetId() const { return pop<ucm::lib::fun::string>(); }

    /// \brief Get the block size used for transfers.
    /// \return Block size used for transfers.
    uint32_t max_trblock_size() const noexcept { return pop<uint32_t>(); }

    /// \brief Get the UCM state.
    /// \return State of the UCM
    ucm::lib::rte::stm::UCM_State& ucm_state() noexcept
    {
        return pop<ucm::lib::rte::stm::UCM_State&>();
    }

    ARATypes::SwDescVectorType GetSwClusterDescription()
    {
        return pop<ARATypes::SwDescVectorType>();
    }
};

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_ARA_H_
