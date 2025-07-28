

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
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
using ExecuterClassPrepareUpdate = ara::com::SkeletonMethod<OutputPrepareUpdate, ara::sm::FunctionGroupList>;
using ExecuterClassVerifyUpdate = ara::com::SkeletonMethod<OutputVerifyUpdate, ara::sm::FunctionGroupList>;
using ExecuterClassPrepareRollback = ara::com::SkeletonMethod<OutputPrepareRollback, ara::sm::FunctionGroupList>;
} // namespace methods



class UpdateRequestSkeleton : private ::com::service_deployment::SkeletonWithMethods<6> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<6>;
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
    UpdateRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    UpdateRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    UpdateRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~UpdateRequestSkeleton() override;
            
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
      virtual ara::core::Future<OutputResetMachine> ResetMachine() = 0;
      virtual ara::core::Future<OutputStopUpdateSession> StopUpdateSession() = 0;
      virtual ara::core::Future<OutputRequestUpdateSession> RequestUpdateSession() = 0;
      virtual ara::core::Future<OutputPrepareUpdate> PrepareUpdate(const ara::sm::FunctionGroupList FunctionGroupList) = 0;
      virtual ara::core::Future<OutputVerifyUpdate> VerifyUpdate(const ara::sm::FunctionGroupList FunctionGroupList) = 0;
      virtual ara::core::Future<OutputPrepareRollback> PrepareRollback(const ara::sm::FunctionGroupList FunctionGroupList) = 0;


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
