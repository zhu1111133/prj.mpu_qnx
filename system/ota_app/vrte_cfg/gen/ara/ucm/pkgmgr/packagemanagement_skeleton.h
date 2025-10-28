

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
using ExecuterClassCancel = ara::com::SkeletonMethod<OutputCancel, TransferIdType>;
using ExecuterClassRollback = ara::com::SkeletonMethod<OutputRollback>;
using ExecuterClassActivate = ara::com::SkeletonMethod<OutputActivate>;
using ExecuterClassTransferStart = ara::com::SkeletonMethod<OutputTransferStart, uint64_t>;
using ExecuterClassTransferData = ara::com::SkeletonMethod<OutputTransferData, TransferIdType, ByteVectorType, uint64_t>;
using ExecuterClassTransferExit = ara::com::SkeletonMethod<OutputTransferExit, TransferIdType>;
using ExecuterClassProcessSwPackage = ara::com::SkeletonMethod<OutputProcessSwPackage, TransferIdType>;
using ExecuterClassGetSwProcessProgress = ara::com::SkeletonMethod<OutputGetSwProcessProgress, TransferIdType>;
using ExecuterClassGetSwClusterChangeInfo = ara::com::SkeletonMethod<OutputGetSwClusterChangeInfo>;
using ExecuterClassDeleteTransfer = ara::com::SkeletonMethod<OutputDeleteTransfer, TransferIdType>;
using ExecuterClassGetSwClusterInfo = ara::com::SkeletonMethod<OutputGetSwClusterInfo>;
using ExecuterClassGetSwClusterDescription = ara::com::SkeletonMethod<OutputGetSwClusterDescription>;
using ExecuterClassGetSwPackages = ara::com::SkeletonMethod<OutputGetSwPackages>;
using ExecuterClassRevertProcessedSwPackages = ara::com::SkeletonMethod<OutputRevertProcessedSwPackages>;
using ExecuterClassGetHistory = ara::com::SkeletonMethod<OutputGetHistory, uint64_t, uint64_t>;
} // namespace methods

/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using CurrentStatus = ara::com::SkeletonField<PackageManagerStatusType, true, false, true>;
       
     
     using CurrentStatus = ara::com::SkeletonField<PackageManagerStatusType>;
     
} // namespace fields


class PackageManagementSkeleton : private ::com::service_deployment::SkeletonWithMethods<18> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<18>;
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
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifier
     *
     * @param instanceID Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00130]}
     */
    PackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceSpecifier
     *
     * @param instanceSpec Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00152]}
     */
    PackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifierContainer
     *
     * @param instanceIDs The container holds a list of InstanceIdentifier. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00153]}
     */
    PackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~PackageManagementSkeleton() override;
            
    /**
     * @brief Offer the service instance.
     *
     * Offers a service to the applications. Method is idempotent - could be called repeatedly.
     *
     * @return A ComErrc::kFieldValueIsNotValid error is returned if the offered service contains a Field, and the field value is not valid.
     * Additionally, the service shall not be offered.
     *
     * @ID{[SWS_CM_00101]}
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Stops offering a service to the applications. Method is idempotent - could be called repeatedly.
      *
      * @ID{[SWS_CM_00111]}
      */
    void StopOfferService();
 

    /**
     * @brief Method functions.
     *
     * A pure virtual method shall be defined inside the specific ServiceSkeleton class for each provided method of the service.
     * The name of this method and its parameters are derived from the signature of the provided service method.
     * The service method input parameters shall become input parameters of the respective method defined inside the ServiceSkeleton class.
     * An Output type combining the possible output parameters shall be provided inside the ServiceSkeleton class.
     *
     * @return The method shall return an ara::core::Future object wrapping the output parameters as result.
     * 
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputGetId> GetId() = 0;
      virtual ara::core::Future<OutputFinish> Finish() = 0;
      virtual ara::core::Future<OutputCancel> Cancel(const TransferIdType transfer_id) = 0;
      virtual ara::core::Future<OutputRollback> Rollback() = 0;
      virtual ara::core::Future<OutputActivate> Activate() = 0;
      virtual ara::core::Future<OutputTransferStart> TransferStart(const uint64_t size) = 0;
      virtual ara::core::Future<OutputTransferData> TransferData(const TransferIdType transfer_id,  const ByteVectorType transfer_data,  const uint64_t block_counter) = 0;
      virtual ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType transfer_id) = 0;
      virtual ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType transfer_id) = 0;
      virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType transfer_id) = 0;
      virtual ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo() = 0;
      virtual ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType transfer_id) = 0;
      virtual ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo() = 0;
      virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription() = 0;
      virtual ara::core::Future<OutputGetSwPackages> GetSwPackages() = 0;
      virtual ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages() = 0;
      virtual ara::core::Future<OutputGetHistory> GetHistory(const uint64_t timestampGE,  const uint64_t timestampLT) = 0;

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
