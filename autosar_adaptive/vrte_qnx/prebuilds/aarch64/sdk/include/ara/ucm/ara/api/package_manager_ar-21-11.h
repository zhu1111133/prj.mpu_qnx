//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/ara/api/package_manager_ar-21-11.h
/// @brief        UCM Autosar Service Interfaces
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_2111_H_
#define UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_2111_H_

#include <array>
#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ara/lib/araconv.h"
#include "ucm/ara/api/state_observer.h"
#include "ucm/ara/api/aracom_includes.h"
#include "ucm/ara/api/package_manager_ara.h"

/// @addtogroup bosch_vrte_ucm_ara_api
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

/// @class PackageManagerAR
/// @ingroup bosch_vrte_ucm_ara_api
/// @brief This is the interface for accessing public interfaces of the UCM over
/// ARA::COM.
///
/// Provides methods and fields for performing update.
///
class PackageManagerAR : public ::ara::ucm::skeleton::PackageManagementSkeleton
{
/// Friend class for unit tests.
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, TransferData);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, TransferExit);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, TransferStart);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, CurrentStatus);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, ProcessSwPackage);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, Activate);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, Finish);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, Cancel);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, Rollback);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, GetSwClusterChangeInfo);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, GetSwClusterInfo);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, OfferService);
    FRIEND_TEST(Test_ucm_ara_api_PackageManagerAR, GetSwProcessProgress);
#endif

    /// Class PackageManagerAR inherits from
    /// ::ara::ucm::skeleton::PackageManagementSkeleton
    using skeleton_t = ::ara::ucm::skeleton::PackageManagementSkeleton;

public:
    /// Explicit constructor
    explicit PackageManagerAR(std::unique_ptr<PackageManagerAra>&& pkgmgr);

    /// Copy Semantics
    PackageManagerAR(PackageManagerAR&&) = delete;
    /// Copy Semantics
    PackageManagerAR(PackageManagerAR const&) = delete;

    /// Move semantics
    PackageManagerAR& operator=(PackageManagerAR&&) = delete;
    /// Move semantics
    PackageManagerAR& operator=(PackageManagerAR const&) = delete;

    /// Virtual destructor
    virtual ~PackageManagerAR();

    /// \brief Method to offer services over ARA:COM
    void startoff_services();

    ///\brief Method to stop offering services over ARA:COM
    void shutdown_services();

    /// \brief Start the transfer of a Software Package.
    ///
    /// \param [IN] size Size of the expected Software Package
    /// \return New TransferIdType
    /// \note the size is size of the Manifest.
    ///
    /// \details The size of the Software Package to be transferred to UCM must be
    /// provided. UCM will generate a Transfer ID for subsequent calls to
    /// TransferData, TransferExit, ProcessSwPackage, DeleteTransfer
    ::ara::core::Future<::ara::ucm::OutputTransferStart>
    TransferStart(const uint64_t input0) override;

    /// \brief Block-wise transfer of an artifact to UCM.
    /// This can be an installation package or an image file
    /// \param [IN] id transfer id of artifact in sequence
    /// \param [IN] data Data
    /// \param [IN] length Length of data
    /// \param [IN] blockCounter counter to check for lost blocks
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputTransferData>
    TransferData(const ::ara::ucm::TransferIdType input0,
                 const ::ara::ucm::ByteVectorType input1,
                 const uint64_t input2) override;

    /// \brief Indicate end of file transfer.
    /// \param [IN] id transfer id of artifact in sequence
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputTransferExit>
    TransferExit(const ::ara::ucm::TransferIdType input0) override;

    /// \brief Install update package (in passive location) as "transaction::install"
    /// \param [IN] id number of artifact in sequence
    /// \param [IN] CRC32 safty check value
    /// \param [IN] signature security check value
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputProcessSwPackage>
    ProcessSwPackage(const ::ara::ucm::TransferIdType input0) override;

    /// \brief Get the id of the UCM subordinate.
    /// \return Id of the UCM subordinate
    ::ara::core::Future<::ara::ucm::OutputGetId> GetId() override;

    /// \brief Activates the processed components.
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputActivate> Activate() override;

    /// \brief Method for clean up.
    /// \return Error state
    ///
    /// \details This method finishes the processing for the current set of
    /// processed Software Packages.It does a cleanup of all data of the
    /// processing including the sources of the Software Packages.
    ::ara::core::Future<::ara::ucm::OutputFinish> Finish() override;

    /// \brief Aborts an ongoing processing of a Software Package.
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputCancel>
    Cancel(const ::ara::ucm::TransferIdType input0) override;

    /// \brief Rollback the system to the state before the packages were processed.
    /// \return Error state
    ::ara::core::Future<::ara::ucm::OutputRollback> Rollback() override;

    /// \brief Get change info of software clusters.
    /// \return List of SoftwareClusters that are in state kAdded,kUpdated or kRemoved.
    ///
    /// \details This method returns a list pending changes to the set of
    /// SoftwareClusters on the adaptive platform. The returned list includes
    /// all SoftwareClusters that are to be added, updated or removed.
    /// The list of changes is extended in the course of processing
    /// Software Packages.
    ::ara::core::Future<::ara::ucm::OutputGetSwClusterChangeInfo>
    GetSwClusterChangeInfo() override;

    /// \brief The method returns a list of the SoftwareClusters in kPresent state
    /// \return List of installed SoftwareClusters that are in state kPresent.
    ::ara::core::Future<::ara::ucm::OutputGetSwClusterInfo>
    GetSwClusterInfo() override;

    /// \brief This method returns the Software Packages that available in UCM.
    /// \return List of Software Packages.
    ::ara::core::Future<::ara::ucm::OutputGetSwPackages>
    GetSwPackages() override;

    /// \brief Revert the changes done by processing (ProcessSwPackage)
    /// of one or several software packages.
    ::ara::core::Future<::ara::ucm::OutputRevertProcessedSwPackages>
    RevertProcessedSwPackages() override;

    /// \brief Delete a transfered Software Package
    /// \param [IN] Id number of artifact in sequence
    /// \retval Error state
    ::ara::core::Future<::ara::ucm::OutputDeleteTransfer>
    DeleteTransfer(const ::ara::ucm::TransferIdType input0) override;

    /// @brief Return progress of the currently processed Software Package.
    /// @param[in] input0 The Transfer ID of the Software Package
    /// @return The progress of the current package processing 0x00 ... 0x64.
    /// 0xFF for No information available.
    ::ara::core::Future<::ara::ucm::OutputGetSwProcessProgress>
    GetSwProcessProgress(const ::ara::ucm::TransferIdType input0) override;

    /// @brief Returns the general information of the Software Clusters
    /// present in the platform
    /// @param[out] SwDescVectorType
    /// SwClusterDescription for the list of SoftwareClusters present in the platform.
    ::ara::core::Future<::ara::ucm::OutputGetSwClusterDescription>
    GetSwClusterDescription() override;

    ::ara::core::Future<::ara::ucm::OutputGetHistory>
    GetHistory(const uint64_t input0, const uint64_t input1) override;

    void E2EErrorHandler(::ara::com::e2e::E2EErrorCode, ::ara::com::e2e::DataID,
                         ::ara::com::e2e::MessageCounter) override;

private:
    bool valid_observer_{false};
    std::size_t observer_idx_{0U};
    std::unique_ptr<PackageManagerAra> pkgmgr_;  ///

private:
    void notify_current_status(StateObserver::state_type state);

    /// \brief Method to get the curret status of UCM
    /// \retval Current status
    ::ara::core::Future<::ara::ucm::PackageManagementStatusType>
    get_current_status();
};

}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_API_PACKAGE_MANAGER_2111_H_
