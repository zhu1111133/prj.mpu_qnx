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
 * \\file  vehiclestatemanager_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for VehicleStateManager
 *
 */
#ifndef ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_SKELETON_H_INCLUDED
#define ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_SKELETON_H_INCLUDED


#include "ara/ucm/pkgmgr/vehiclestatemanager_common.h"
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
     using ExecuterClassSafetyState = ara::com::SkeletonMethod<OutputSafetyState,SafetyStatesVectorType>;
     using ExecuterClassVehicleCheck = ara::com::SkeletonMethod<OutputVehicleCheck,bool>;
} // namespace methods


/** 
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
     // using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType, true, false, true>;
     using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType>;
     
} // namespace fields


class VehicleStateManagerSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using SafetyStateOutput = OutputSafetyState;
    using VehicleCheckOutput = OutputVehicleCheck;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    VehicleStateManagerSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    VehicleStateManagerSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    VehicleStateManagerSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~VehicleStateManagerSkeleton();
            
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
      virtual ara::core::Future<OutputSafetyState> SafetyState(const SafetyStatesVectorType input0) = 0;
      virtual ara::core::Future<OutputVehicleCheck> VehicleCheck(const bool input0) = 0;

    /* Fields */
    fields::SafetyConditions SafetyConditions{};  

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassSafetyState executerInstanceSafetyState{};
    methods::ExecuterClassVehicleCheck executerInstanceVehicleCheck{};
};

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
#endif
