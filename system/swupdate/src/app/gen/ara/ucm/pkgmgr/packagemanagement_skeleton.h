/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  packagemanagement_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PackageManagement
 *
 */
#ifndef ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_SKELETON_H_INCLUDED
#define ARA_UCM_PKGMGR_PACKAGEMANAGEMENT_SKELETON_H_INCLUDED


#include "ara/ucm/pkgmgr/packagemanagement_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonField.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassGetId = ara::com::SkeletonMethod<OutputGetId>;
     using ExecuterClassFinish = ara::com::SkeletonMethod<OutputFinish>;
     using ExecuterClassCancel = ara::com::SkeletonMethod<OutputCancel,TransferIdType>;
     using ExecuterClassRollback = ara::com::SkeletonMethod<OutputRollback>;
     using ExecuterClassActivate = ara::com::SkeletonMethod<OutputActivate>;
     using ExecuterClassTransferStart = ara::com::SkeletonMethod<OutputTransferStart,uint64_t>;
     using ExecuterClassTransferData = ara::com::SkeletonMethod<OutputTransferData,TransferIdType,ByteVectorType,uint64_t>;
     using ExecuterClassTransferExit = ara::com::SkeletonMethod<OutputTransferExit,TransferIdType>;
     using ExecuterClassProcessSwPackage = ara::com::SkeletonMethod<OutputProcessSwPackage,TransferIdType>;
     using ExecuterClassGetSwProcessProgress = ara::com::SkeletonMethod<OutputGetSwProcessProgress,TransferIdType>;
     using ExecuterClassGetSwClusterChangeInfo = ara::com::SkeletonMethod<OutputGetSwClusterChangeInfo>;
     using ExecuterClassDeleteTransfer = ara::com::SkeletonMethod<OutputDeleteTransfer,TransferIdType>;
     using ExecuterClassGetSwClusterInfo = ara::com::SkeletonMethod<OutputGetSwClusterInfo>;
     using ExecuterClassGetSwClusterDescription = ara::com::SkeletonMethod<OutputGetSwClusterDescription>;
     using ExecuterClassGetSwPackages = ara::com::SkeletonMethod<OutputGetSwPackages>;
     using ExecuterClassRevertProcessedSwPackages = ara::com::SkeletonMethod<OutputRevertProcessedSwPackages>;
     using ExecuterClassGetHistory = ara::com::SkeletonMethod<OutputGetHistory,uint64_t,uint64_t>;
} // namespace methods


/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using CurrentStatus = ara::com::SkeletonField<PackageManagerStatusType, true, false, true>;
     using CurrentStatus = ara::com::SkeletonField<PackageManagerStatusType>;
     
} // namespace fields


class PackageManagementSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using GetIdOutput = OutputGetId;
    using FinishOutput = OutputFinish;
    using CancelOutput = OutputCancel;
    using RollbackOutput = OutputRollback;
    using ActivateOutput = OutputActivate;
    using TransferStartOutput = OutputTransferStart;
    using TransferDataOutput = OutputTransferData;
    using TransferExitOutput = OutputTransferExit;
    using ProcessSwPackageOutput = OutputProcessSwPackage;
    using GetSwProcessProgressOutput = OutputGetSwProcessProgress;
    using GetSwClusterChangeInfoOutput = OutputGetSwClusterChangeInfo;
    using DeleteTransferOutput = OutputDeleteTransfer;
    using GetSwClusterInfoOutput = OutputGetSwClusterInfo;
    using GetSwClusterDescriptionOutput = OutputGetSwClusterDescription;
    using GetSwPackagesOutput = OutputGetSwPackages;
    using RevertProcessedSwPackagesOutput = OutputRevertProcessedSwPackages;
    using GetHistoryOutput = OutputGetHistory;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    PackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    PackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    PackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~PackageManagementSkeleton();
            
    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService();
 

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputGetId> GetId(void) = 0;
      virtual ara::core::Future<OutputFinish> Finish(void) = 0;
      virtual ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputRollback> Rollback(void) = 0;
      virtual ara::core::Future<OutputActivate> Activate(void) = 0;
      virtual ara::core::Future<OutputTransferStart> TransferStart(const uint64_t input0) = 0;
      virtual ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) = 0;
      virtual ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) = 0;
      virtual ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
      virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) = 0;
      virtual ara::core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
      virtual ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) = 0;
      virtual ara::core::Future<OutputGetHistory> GetHistory(const uint64_t input0, const uint64_t input1) = 0;

    /* Fields */
    fields::CurrentStatus CurrentStatus{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassGetId executerInstanceGetId{};
    methods::ExecuterClassFinish executerInstanceFinish{};
    methods::ExecuterClassCancel executerInstanceCancel{};
    methods::ExecuterClassRollback executerInstanceRollback{};
    methods::ExecuterClassActivate executerInstanceActivate{};
    methods::ExecuterClassTransferStart executerInstanceTransferStart{};
    methods::ExecuterClassTransferData executerInstanceTransferData{};
    methods::ExecuterClassTransferExit executerInstanceTransferExit{};
    methods::ExecuterClassProcessSwPackage executerInstanceProcessSwPackage{};
    methods::ExecuterClassGetSwProcessProgress executerInstanceGetSwProcessProgress{};
    methods::ExecuterClassGetSwClusterChangeInfo executerInstanceGetSwClusterChangeInfo{};
    methods::ExecuterClassDeleteTransfer executerInstanceDeleteTransfer{};
    methods::ExecuterClassGetSwClusterInfo executerInstanceGetSwClusterInfo{};
    methods::ExecuterClassGetSwClusterDescription executerInstanceGetSwClusterDescription{};
    methods::ExecuterClassGetSwPackages executerInstanceGetSwPackages{};
    methods::ExecuterClassRevertProcessedSwPackages executerInstanceRevertProcessedSwPackages{};
    methods::ExecuterClassGetHistory executerInstanceGetHistory{};
};

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
#endif
