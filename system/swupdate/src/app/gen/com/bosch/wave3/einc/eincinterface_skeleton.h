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
     using ExecuterClassMethodSendIncDataAsync = ara::com::SkeletonMethodFireForget<uint8_t,string,uint8_t,vector_uint8_t>;
     using ExecuterClassMethodSendIncDataSync = ara::com::SkeletonMethod<OutputMethodSendIncDataSync,uint8_t,string,uint8_t,vector_uint8_t>;
} // namespace methods




class EincInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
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
     * @brief Ctor taking instance identifier as parameter.
     */
    EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    EincInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    EincInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~EincInterfaceSkeleton();
            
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
 
    /* Events */
    events::EventIncData EventIncData{};
    events::EventIncStatus EventIncStatus{};
    events::EventIncStatusMasterMcuInd EventIncStatusMasterMcuInd{};
    events::EventIncStatusSlaveMcuInd EventIncStatusSlaveMcuInd{};
    events::EventCyclicMsgTimeoutInd EventCyclicMsgTimeoutInd{};

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual void MethodSendIncDataAsync(const uint8_t input0, const string input1, const uint8_t input2, const vector_uint8_t input3) = 0;
      virtual ara::core::Future<OutputMethodSendIncDataSync> MethodSendIncDataSync(const uint8_t input0, const string input1, const uint8_t input2, const vector_uint8_t input3) = 0;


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
