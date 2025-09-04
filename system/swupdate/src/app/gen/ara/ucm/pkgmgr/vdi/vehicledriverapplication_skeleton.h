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
 * \\file  vehicledriverapplication_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehicleDriverApplication
 *
 */
#ifndef ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
#define ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED


#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_common.h"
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
namespace vdi 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassCancelCampaign = ara::com::SkeletonMethod<OutputCancelCampaign,bool>;
     using ExecuterClassAllowCampaign = ara::com::SkeletonMethod<OutputAllowCampaign>;
     using ExecuterClassDriverApproval = ara::com::SkeletonMethod<OutputDriverApproval,bool,SafetyStatesVectorType>;
     using ExecuterClassGetCampaignHistory = ara::com::SkeletonMethod<OutputGetCampaignHistory,uint64_t,uint64_t>;
     using ExecuterClassGetSwClusterDescription = ara::com::SkeletonMethod<OutputGetSwClusterDescription>;
     using ExecuterClassGetSwPackageDescription = ara::com::SkeletonMethod<OutputGetSwPackageDescription>;
     using ExecuterClassGetSwProcessProgress = ara::com::SkeletonMethod<OutputGetSwProcessProgress>;
     using ExecuterClassGetSwTransferProgress = ara::com::SkeletonMethod<OutputGetSwTransferProgress>;
} // namespace methods


/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using ApprovalRequired = ara::com::SkeletonField<bool, true, false, true>;
     using ApprovalRequired = ara::com::SkeletonField<bool>;
     // using CampaignState = ara::com::SkeletonField<CampaignStateType, true, false, true>;
     using CampaignState = ara::com::SkeletonField<CampaignStateType>;
     // using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType, true, false, true>;
     using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType>;
     // using SafetyState = ara::com::SkeletonField<SafetyStatesVectorType, true, false, true>;
     using SafetyState = ara::com::SkeletonField<SafetyStatesVectorType>;
     
} // namespace fields


class VehicleDriverApplicationSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using CancelCampaignOutput = OutputCancelCampaign;
    using AllowCampaignOutput = OutputAllowCampaign;
    using DriverApprovalOutput = OutputDriverApproval;
    using GetCampaignHistoryOutput = OutputGetCampaignHistory;
    using GetSwClusterDescriptionOutput = OutputGetSwClusterDescription;
    using GetSwPackageDescriptionOutput = OutputGetSwPackageDescription;
    using GetSwProcessProgressOutput = OutputGetSwProcessProgress;
    using GetSwTransferProgressOutput = OutputGetSwTransferProgress;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    VehicleDriverApplicationSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~VehicleDriverApplicationSkeleton();
            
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
      virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool input0) = 0;
      virtual ara::core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
      virtual ara::core::Future<OutputDriverApproval> DriverApproval(const bool input0, const SafetyStatesVectorType input1) = 0;
      virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) = 0;
      virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) = 0;
      virtual ara::core::Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) = 0;
      virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) = 0;
      virtual ara::core::Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) = 0;

    /* Fields */
    fields::ApprovalRequired ApprovalRequired{};  
    fields::CampaignState CampaignState{};  
    fields::SafetyConditions SafetyConditions{};  
    fields::SafetyState SafetyState{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassCancelCampaign executerInstanceCancelCampaign{};
    methods::ExecuterClassAllowCampaign executerInstanceAllowCampaign{};
    methods::ExecuterClassDriverApproval executerInstanceDriverApproval{};
    methods::ExecuterClassGetCampaignHistory executerInstanceGetCampaignHistory{};
    methods::ExecuterClassGetSwClusterDescription executerInstanceGetSwClusterDescription{};
    methods::ExecuterClassGetSwPackageDescription executerInstanceGetSwPackageDescription{};
    methods::ExecuterClassGetSwProcessProgress executerInstanceGetSwProcessProgress{};
    methods::ExecuterClassGetSwTransferProgress executerInstanceGetSwTransferProgress{};
};

} // namespace skeleton
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
#endif
