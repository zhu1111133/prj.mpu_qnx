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
 * \\file  vehiclepackagemanagement_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehiclePackageManagement
 *
 */
#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_SKELETON_H_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_SKELETON_H_INCLUDED


#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonField.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace ara 
{
namespace ucm 
{
namespace vpkgmgr 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassSwPackageInventory = ara::com::SkeletonMethod<OutputSwPackageInventory,SwNameVersionVectorType>;
     using ExecuterClassAllowCampaign = ara::com::SkeletonMethod<OutputAllowCampaign>;
     using ExecuterClassCancelCampaign = ara::com::SkeletonMethod<OutputCancelCampaign,bool>;
     using ExecuterClassGetSwClusterInfo = ara::com::SkeletonMethod<OutputGetSwClusterInfo>;
     using ExecuterClassGetSwPackages = ara::com::SkeletonMethod<OutputGetSwPackages>;
     using ExecuterClassTransferStart = ara::com::SkeletonMethod<OutputTransferStart,SwNameType>;
     using ExecuterClassTransferVehiclePackage = ara::com::SkeletonMethod<OutputTransferVehiclePackage,uint64_t>;
     using ExecuterClassTransferData = ara::com::SkeletonMethod<OutputTransferData,TransferIdType,ByteVectorType,uint64_t>;
     using ExecuterClassTransferExit = ara::com::SkeletonMethod<OutputTransferExit,TransferIdType>;
     using ExecuterClassDeleteTransfer = ara::com::SkeletonMethod<OutputDeleteTransfer,TransferIdType>;
     using ExecuterClassCancel = ara::com::SkeletonMethod<OutputCancel,TransferIdType>;
     using ExecuterClassGetCampaignHistory = ara::com::SkeletonMethod<OutputGetCampaignHistory,uint64_t,uint64_t>;
     using ExecuterClassGetUpgradeResult = ara::com::SkeletonMethod<OutputGetUpgradeResult>;
     using ExecuterClassActivate = ara::com::SkeletonMethod<OutputActivate>;
     using ExecuterClassRevert = ara::com::SkeletonMethod<OutputRevert>;
     using ExecuterClassRollback = ara::com::SkeletonMethod<OutputRollback>;
} // namespace methods


/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType, true, false, true>;
     using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType>;
     // using SafetyState = ara::com::SkeletonField<SafetyStatesVectorType, true, false, true>;
     using SafetyState = ara::com::SkeletonField<SafetyStatesVectorType>;
     // using TransferState = ara::com::SkeletonField<TransferStateType, true, false, true>;
     using TransferState = ara::com::SkeletonField<TransferStateType>;
     // using RequestedPackage = ara::com::SkeletonField<SwNameVersionType, true, false, true>;
     using RequestedPackage = ara::com::SkeletonField<SwNameVersionType>;
     
} // namespace fields


class VehiclePackageManagementSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using SwPackageInventoryOutput = OutputSwPackageInventory;
    using AllowCampaignOutput = OutputAllowCampaign;
    using CancelCampaignOutput = OutputCancelCampaign;
    using GetSwClusterInfoOutput = OutputGetSwClusterInfo;
    using GetSwPackagesOutput = OutputGetSwPackages;
    using TransferStartOutput = OutputTransferStart;
    using TransferVehiclePackageOutput = OutputTransferVehiclePackage;
    using TransferDataOutput = OutputTransferData;
    using TransferExitOutput = OutputTransferExit;
    using DeleteTransferOutput = OutputDeleteTransfer;
    using CancelOutput = OutputCancel;
    using GetCampaignHistoryOutput = OutputGetCampaignHistory;
    using GetUpgradeResultOutput = OutputGetUpgradeResult;
    using ActivateOutput = OutputActivate;
    using RevertOutput = OutputRevert;
    using RollbackOutput = OutputRollback;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    VehiclePackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~VehiclePackageManagementSkeleton();
            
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
      virtual ara::core::Future<OutputSwPackageInventory> SwPackageInventory(const SwNameVersionVectorType input0) = 0;
      virtual ara::core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
      virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool input0) = 0;
      virtual ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
      virtual ara::core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
      virtual ara::core::Future<OutputTransferStart> TransferStart(const SwNameType input0) = 0;
      virtual ara::core::Future<OutputTransferVehiclePackage> TransferVehiclePackage(const uint64_t input0) = 0;
      virtual ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) = 0;
      virtual ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) = 0;
      virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) = 0;
      virtual ara::core::Future<OutputGetUpgradeResult> GetUpgradeResult(void) = 0;
      virtual ara::core::Future<OutputActivate> Activate(void) = 0;
      virtual ara::core::Future<OutputRevert> Revert(void) = 0;
      virtual ara::core::Future<OutputRollback> Rollback(void) = 0;

    /* Fields */
    fields::SafetyConditions SafetyConditions{};  
    fields::SafetyState SafetyState{};  
    fields::TransferState TransferState{};  
    fields::RequestedPackage RequestedPackage{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassSwPackageInventory executerInstanceSwPackageInventory{};
    methods::ExecuterClassAllowCampaign executerInstanceAllowCampaign{};
    methods::ExecuterClassCancelCampaign executerInstanceCancelCampaign{};
    methods::ExecuterClassGetSwClusterInfo executerInstanceGetSwClusterInfo{};
    methods::ExecuterClassGetSwPackages executerInstanceGetSwPackages{};
    methods::ExecuterClassTransferStart executerInstanceTransferStart{};
    methods::ExecuterClassTransferVehiclePackage executerInstanceTransferVehiclePackage{};
    methods::ExecuterClassTransferData executerInstanceTransferData{};
    methods::ExecuterClassTransferExit executerInstanceTransferExit{};
    methods::ExecuterClassDeleteTransfer executerInstanceDeleteTransfer{};
    methods::ExecuterClassCancel executerInstanceCancel{};
    methods::ExecuterClassGetCampaignHistory executerInstanceGetCampaignHistory{};
    methods::ExecuterClassGetUpgradeResult executerInstanceGetUpgradeResult{};
    methods::ExecuterClassActivate executerInstanceActivate{};
    methods::ExecuterClassRevert executerInstanceRevert{};
    methods::ExecuterClassRollback executerInstanceRollback{};
};

} // namespace skeleton
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara
#endif
