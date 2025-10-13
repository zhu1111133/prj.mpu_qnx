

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
 * \\file  enh_poslamp_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_PosLamp
 *
 */
#ifndef RB_CAMERA_SERVICE_ENH_POSLAMP_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_ENH_POSLAMP_SKELETON_H_INCLUDED


#include "rb/camera/service/enh_poslamp_common.h"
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
     
     using EventNtf_PosLampSt = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNotifyPosLampEnableStatus = ara::com::SkeletonEvent<PosLampEnableStatus>;
     using EventNotifyPosLampFaults = ara::com::SkeletonEvent<LightFaults_E>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassRR_Req = ara::com::SkeletonMethod<OutputRR_Req, PosLampReq_S>;
using ExecuterClassget_PosLampSts = ara::com::SkeletonMethod<Outputget_PosLampSts>;
using ExecuterClasssetPosLampEnable = ara::com::SkeletonMethod<OutputsetPosLampEnable, PosLampEnableStatus>;
using ExecuterClassgetPosLampEnableStatus = ara::com::SkeletonMethod<OutputgetPosLampEnableStatus>;
using ExecuterClassgetPosLampFaults = ara::com::SkeletonMethod<OutputgetPosLampFaults>;
} // namespace methods



class Enh_PosLampSkeleton : private ::com::service_deployment::SkeletonWithMethods<5> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<5>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using RR_ReqOutput = OutputRR_Req;
    using get_PosLampStsOutput = Outputget_PosLampSts;
    using setPosLampEnableOutput = OutputsetPosLampEnable;
    using getPosLampEnableStatusOutput = OutputgetPosLampEnableStatus;
    using getPosLampFaultsOutput = OutputgetPosLampFaults;
    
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
    Enh_PosLampSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_PosLampSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_PosLampSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Enh_PosLampSkeleton() override;
            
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
    events::EventNtf_PosLampSt EventNtf_PosLampSt{};
    events::EventNotifyPosLampEnableStatus EventNotifyPosLampEnableStatus{};
    events::EventNotifyPosLampFaults EventNotifyPosLampFaults{};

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
      virtual ara::core::Future<OutputRR_Req> RR_Req(const PosLampReq_S param) = 0;
      virtual ara::core::Future<Outputget_PosLampSts> get_PosLampSts() = 0;
      virtual ara::core::Future<OutputsetPosLampEnable> setPosLampEnable(const PosLampEnableStatus param) = 0;
      virtual ara::core::Future<OutputgetPosLampEnableStatus> getPosLampEnableStatus() = 0;
      virtual ara::core::Future<OutputgetPosLampFaults> getPosLampFaults() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassRR_Req executerInstanceRR_Req{};
    methods::ExecuterClassget_PosLampSts executerInstanceget_PosLampSts{};
    methods::ExecuterClasssetPosLampEnable executerInstancesetPosLampEnable{};
    methods::ExecuterClassgetPosLampEnableStatus executerInstancegetPosLampEnableStatus{};
    methods::ExecuterClassgetPosLampFaults executerInstancegetPosLampFaults{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
