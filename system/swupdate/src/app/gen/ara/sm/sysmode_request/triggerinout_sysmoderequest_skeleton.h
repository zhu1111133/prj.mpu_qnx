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


class TriggerInOut_SysModeRequestSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    TriggerInOut_SysModeRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~TriggerInOut_SysModeRequestSkeleton();
            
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
