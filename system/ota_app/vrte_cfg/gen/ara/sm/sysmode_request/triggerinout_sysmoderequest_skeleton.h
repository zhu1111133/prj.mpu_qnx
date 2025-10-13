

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
 * \\file  triggerinout_sysmoderequest_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TriggerInOut_SysModeRequest
 *
 */
#ifndef ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_SKELETON_H_INCLUDED
#define ARA_SM_SYSMODE_REQUEST_TRIGGERINOUT_SYSMODEREQUEST_SKELETON_H_INCLUDED


#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonField.hpp"

namespace ara 
{
namespace sm 
{
namespace sysmode_request 
{
namespace skeleton {



/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using SysModeRequest = ara::com::SkeletonField<ara::sm::SysModeType, false, true, false>;
     
       
     using SysModeRequest = ara::com::SkeletonField<ara::sm::SysModeType>;
     // using SysModeRequestResult = ara::com::SkeletonField<ara::sm::SysModeInfo, true, false, true>;
       
     
     using SysModeRequestResult = ara::com::SkeletonField<ara::sm::SysModeInfo>;
     
} // namespace fields


class TriggerInOut_SysModeRequestSkeleton : private ::com::service_deployment::SkeletonWithMethods<2> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<2>;
public:
    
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
    TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    TriggerInOut_SysModeRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~TriggerInOut_SysModeRequestSkeleton() override;
            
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
 


    /* Fields */
    fields::SysModeRequest SysModeRequest{};  
    fields::SysModeRequestResult SysModeRequestResult{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
};

} // namespace skeleton
} // namespace sysmode_request
} // namespace sm
} // namespace ara
#endif
