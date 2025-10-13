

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
 * \\file  enh_trunlight_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_TrunLight
 *
 */
#ifndef RB_CAMERA_SERVICE_ENH_TRUNLIGHT_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TRUNLIGHT_SKELETON_H_INCLUDED


#include "rb/camera/service/enh_trunlight_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace skeleton {

/** 
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     using EventNtf_LHTrunLightSts = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNtf_RHTrunLightSts = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNtf_DirectionIndLeft = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNtf_DirectionIndRight = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNotifytFlowLampEnableStatus = ara::com::SkeletonEvent<FlowLampEnableStatus>;
     using EventNtf_TrunLightSrc = ara::com::SkeletonEvent<TrunSrc_E>;
     using EventNotifyTrunLightFaults = ara::com::SkeletonEvent<LightFaults_E>;
     using EventNotifyLHTurnLiDrvSts = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNotifyRHTurnLiDrvSts = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNotifyCPDClosedWarning = ara::com::SkeletonEvent<CPDClosedWarning>;
     using EventNotifyCPDEnableStatus = ara::com::SkeletonEvent<CPDEnableStatus>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassRR_Req = ara::com::SkeletonMethod<OutputRR_Req, TurnLightReq_S>;
using ExecuterClassget_LHTrunLightSts = ara::com::SkeletonMethod<Outputget_LHTrunLightSts>;
using ExecuterClassget_RHTrunLightSts = ara::com::SkeletonMethod<Outputget_RHTrunLightSts>;
using ExecuterClassget_DirectionIndLeft = ara::com::SkeletonMethod<Outputget_DirectionIndLeft>;
using ExecuterClassget_DirectionIndRight = ara::com::SkeletonMethod<Outputget_DirectionIndRight>;
using ExecuterClasssetFlowLampEnable = ara::com::SkeletonMethod<OutputsetFlowLampEnable, FlowLampEnableStatus>;
using ExecuterClassgetFlowLampEnableStatus = ara::com::SkeletonMethod<OutputgetFlowLampEnableStatus>;
using ExecuterClassget_TrunLightSrc = ara::com::SkeletonMethod<Outputget_TrunLightSrc>;
using ExecuterClassgetTrunLightFaults = ara::com::SkeletonMethod<OutputgetTrunLightFaults>;
using ExecuterClassgetLHTurnLiDrvSts = ara::com::SkeletonMethod<OutputgetLHTurnLiDrvSts>;
using ExecuterClassgetRHTurnLiDrvSts = ara::com::SkeletonMethod<OutputgetRHTurnLiDrvSts>;
using ExecuterClassgetCPDEnableStatus = ara::com::SkeletonMethod<OutputgetCPDEnableStatus>;
} // namespace methods



class Enh_TrunLightSkeleton : private ::com::service_deployment::SkeletonWithMethods<12> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<12>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using RR_ReqOutput = OutputRR_Req;
    using get_LHTrunLightStsOutput = Outputget_LHTrunLightSts;
    using get_RHTrunLightStsOutput = Outputget_RHTrunLightSts;
    using get_DirectionIndLeftOutput = Outputget_DirectionIndLeft;
    using get_DirectionIndRightOutput = Outputget_DirectionIndRight;
    using setFlowLampEnableOutput = OutputsetFlowLampEnable;
    using getFlowLampEnableStatusOutput = OutputgetFlowLampEnableStatus;
    using get_TrunLightSrcOutput = Outputget_TrunLightSrc;
    using getTrunLightFaultsOutput = OutputgetTrunLightFaults;
    using getLHTurnLiDrvStsOutput = OutputgetLHTurnLiDrvSts;
    using getRHTurnLiDrvStsOutput = OutputgetRHTurnLiDrvSts;
    using getCPDEnableStatusOutput = OutputgetCPDEnableStatus;
    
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
    Enh_TrunLightSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_TrunLightSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_TrunLightSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Enh_TrunLightSkeleton() override;
            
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
    events::EventNtf_LHTrunLightSts EventNtf_LHTrunLightSts{};
    events::EventNtf_RHTrunLightSts EventNtf_RHTrunLightSts{};
    events::EventNtf_DirectionIndLeft EventNtf_DirectionIndLeft{};
    events::EventNtf_DirectionIndRight EventNtf_DirectionIndRight{};
    events::EventNotifytFlowLampEnableStatus EventNotifytFlowLampEnableStatus{};
    events::EventNtf_TrunLightSrc EventNtf_TrunLightSrc{};
    events::EventNotifyTrunLightFaults EventNotifyTrunLightFaults{};
    events::EventNotifyLHTurnLiDrvSts EventNotifyLHTurnLiDrvSts{};
    events::EventNotifyRHTurnLiDrvSts EventNotifyRHTurnLiDrvSts{};
    events::EventNotifyCPDClosedWarning EventNotifyCPDClosedWarning{};
    events::EventNotifyCPDEnableStatus EventNotifyCPDEnableStatus{};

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
      virtual ara::core::Future<OutputRR_Req> RR_Req(const TurnLightReq_S param) = 0;
      virtual ara::core::Future<Outputget_LHTrunLightSts> get_LHTrunLightSts() = 0;
      virtual ara::core::Future<Outputget_RHTrunLightSts> get_RHTrunLightSts() = 0;
      virtual ara::core::Future<Outputget_DirectionIndLeft> get_DirectionIndLeft() = 0;
      virtual ara::core::Future<Outputget_DirectionIndRight> get_DirectionIndRight() = 0;
      virtual ara::core::Future<OutputsetFlowLampEnable> setFlowLampEnable(const FlowLampEnableStatus param) = 0;
      virtual ara::core::Future<OutputgetFlowLampEnableStatus> getFlowLampEnableStatus() = 0;
      virtual ara::core::Future<Outputget_TrunLightSrc> get_TrunLightSrc() = 0;
      virtual ara::core::Future<OutputgetTrunLightFaults> getTrunLightFaults() = 0;
      virtual ara::core::Future<OutputgetLHTurnLiDrvSts> getLHTurnLiDrvSts() = 0;
      virtual ara::core::Future<OutputgetRHTurnLiDrvSts> getRHTurnLiDrvSts() = 0;
      virtual ara::core::Future<OutputgetCPDEnableStatus> getCPDEnableStatus() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassRR_Req executerInstanceRR_Req{};
    methods::ExecuterClassget_LHTrunLightSts executerInstanceget_LHTrunLightSts{};
    methods::ExecuterClassget_RHTrunLightSts executerInstanceget_RHTrunLightSts{};
    methods::ExecuterClassget_DirectionIndLeft executerInstanceget_DirectionIndLeft{};
    methods::ExecuterClassget_DirectionIndRight executerInstanceget_DirectionIndRight{};
    methods::ExecuterClasssetFlowLampEnable executerInstancesetFlowLampEnable{};
    methods::ExecuterClassgetFlowLampEnableStatus executerInstancegetFlowLampEnableStatus{};
    methods::ExecuterClassget_TrunLightSrc executerInstanceget_TrunLightSrc{};
    methods::ExecuterClassgetTrunLightFaults executerInstancegetTrunLightFaults{};
    methods::ExecuterClassgetLHTurnLiDrvSts executerInstancegetLHTurnLiDrvSts{};
    methods::ExecuterClassgetRHTurnLiDrvSts executerInstancegetRHTurnLiDrvSts{};
    methods::ExecuterClassgetCPDEnableStatus executerInstancegetCPDEnableStatus{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
