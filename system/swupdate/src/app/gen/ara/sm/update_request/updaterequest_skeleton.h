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
 * \\file  updaterequest_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for UpdateRequest
 *
 */
#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_SKELETON_H_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_SKELETON_H_INCLUDED


#include "ara/sm/update_request/updaterequest_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace ara 
{
namespace sm 
{
namespace update_request 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassResetMachine = ara::com::SkeletonMethod<OutputResetMachine>;
     using ExecuterClassStopUpdateSession = ara::com::SkeletonMethod<OutputStopUpdateSession>;
     using ExecuterClassRequestUpdateSession = ara::com::SkeletonMethod<OutputRequestUpdateSession>;
     using ExecuterClassPrepareUpdate = ara::com::SkeletonMethod<OutputPrepareUpdate,ara::sm::FunctionGroupList>;
     using ExecuterClassVerifyUpdate = ara::com::SkeletonMethod<OutputVerifyUpdate,ara::sm::FunctionGroupList>;
     using ExecuterClassPrepareRollback = ara::com::SkeletonMethod<OutputPrepareRollback,ara::sm::FunctionGroupList>;
} // namespace methods




class UpdateRequestSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using ResetMachineOutput = OutputResetMachine;
    using StopUpdateSessionOutput = OutputStopUpdateSession;
    using RequestUpdateSessionOutput = OutputRequestUpdateSession;
    using PrepareUpdateOutput = OutputPrepareUpdate;
    using VerifyUpdateOutput = OutputVerifyUpdate;
    using PrepareRollbackOutput = OutputPrepareRollback;
    
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    UpdateRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    UpdateRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    UpdateRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~UpdateRequestSkeleton();
            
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
      virtual ara::core::Future<OutputResetMachine> ResetMachine(void) = 0;
      virtual ara::core::Future<OutputStopUpdateSession> StopUpdateSession(void) = 0;
      virtual ara::core::Future<OutputRequestUpdateSession> RequestUpdateSession(void) = 0;
      virtual ara::core::Future<OutputPrepareUpdate> PrepareUpdate(const ara::sm::FunctionGroupList input0) = 0;
      virtual ara::core::Future<OutputVerifyUpdate> VerifyUpdate(const ara::sm::FunctionGroupList input0) = 0;
      virtual ara::core::Future<OutputPrepareRollback> PrepareRollback(const ara::sm::FunctionGroupList input0) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassResetMachine executerInstanceResetMachine{};
    methods::ExecuterClassStopUpdateSession executerInstanceStopUpdateSession{};
    methods::ExecuterClassRequestUpdateSession executerInstanceRequestUpdateSession{};
    methods::ExecuterClassPrepareUpdate executerInstancePrepareUpdate{};
    methods::ExecuterClassVerifyUpdate executerInstanceVerifyUpdate{};
    methods::ExecuterClassPrepareRollback executerInstancePrepareRollback{};
};

} // namespace skeleton
} // namespace update_request
} // namespace sm
} // namespace ara
#endif
