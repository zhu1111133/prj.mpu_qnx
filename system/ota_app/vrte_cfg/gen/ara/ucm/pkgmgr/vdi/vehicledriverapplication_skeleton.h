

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
using ExecuterClassCancelCampaign = ara::com::SkeletonMethod<OutputCancelCampaign, bool>;
using ExecuterClassAllowCampaign = ara::com::SkeletonMethod<OutputAllowCampaign>;
using ExecuterClassDriverApproval = ara::com::SkeletonMethod<OutputDriverApproval, bool, SafetyStatesVectorType>;
using ExecuterClassGetCampaignHistory = ara::com::SkeletonMethod<OutputGetCampaignHistory, uint64_t, uint64_t>;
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


class VehicleDriverApplicationSkeleton : private ::com::service_deployment::SkeletonWithMethods<12> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<12>;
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
    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    VehicleDriverApplicationSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~VehicleDriverApplicationSkeleton() override;
            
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
      virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool DisableCampaign) = 0;
      virtual ara::core::Future<OutputAllowCampaign> AllowCampaign() = 0;
      virtual ara::core::Future<OutputDriverApproval> DriverApproval(const bool Approval,  const SafetyStatesVectorType SafetyStates) = 0;
      virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t timestampGE,  const uint64_t timestampLT) = 0;
      virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription() = 0;
      virtual ara::core::Future<OutputGetSwPackageDescription> GetSwPackageDescription() = 0;
      virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress() = 0;
      virtual ara::core::Future<OutputGetSwTransferProgress> GetSwTransferProgress() = 0;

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
