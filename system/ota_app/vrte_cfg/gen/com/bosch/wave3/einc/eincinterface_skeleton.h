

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
 * \\file  eincinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EincInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/einc/eincinterface_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace einc 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using EventIncData = ara::com::SkeletonEvent<IncData>;
     using EventIncStatus = ara::com::SkeletonEvent<IncStatus>;
     using EventIncStatusMasterMcuInd = ara::com::SkeletonEvent<IncStatusMasterMcuInd>;
     using EventIncStatusSlaveMcuInd = ara::com::SkeletonEvent<IncStatusSlaveMcuInd>;
     using EventCyclicMsgTimeoutInd = ara::com::SkeletonEvent<CyclicMsgTimeoutInd>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassMethodSendIncDataAsync = ara::com::SkeletonMethod<OutputMethodSendIncDataAsync, uint8_t, string, uint8_t, vector_uint8_t>;
using ExecuterClassMethodSendIncDataSync = ara::com::SkeletonMethod<OutputMethodSendIncDataSync, uint8_t, string, uint8_t, vector_uint8_t>;
} // namespace methods



class EincInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<2> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<2>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using MethodSendIncDataSyncOutput = OutputMethodSendIncDataSync;
    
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
    EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EincInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EincInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~EincInterfaceSkeleton() override;
            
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
 
    /* Events */
    events::EventIncData EventIncData{};
    events::EventIncStatus EventIncStatus{};
    events::EventIncStatusMasterMcuInd EventIncStatusMasterMcuInd{};
    events::EventIncStatusSlaveMcuInd EventIncStatusSlaveMcuInd{};
    events::EventCyclicMsgTimeoutInd EventCyclicMsgTimeoutInd{};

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
      virtual ara::core::Future<OutputMethodSendIncDataAsync> MethodSendIncDataAsync(const uint8_t dest,  const string channel,  const uint8_t msg_id,  const vector_uint8_t msg_data) = 0;
      virtual ara::core::Future<OutputMethodSendIncDataSync> MethodSendIncDataSync(const uint8_t dest,  const string channel,  const uint8_t msg_id,  const vector_uint8_t msg_data) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassMethodSendIncDataAsync executerInstanceMethodSendIncDataAsync{};
    methods::ExecuterClassMethodSendIncDataSync executerInstanceMethodSendIncDataSync{};
};

} // namespace skeleton
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
