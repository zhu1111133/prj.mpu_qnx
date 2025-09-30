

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
 * \\file  enh_highbeam_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Enh_HighBeam
 *
 */
#ifndef RB_CAMERA_SERVICE_ENH_HIGHBEAM_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_ENH_HIGHBEAM_SKELETON_H_INCLUDED


#include "rb/camera/service/enh_highbeam_common.h"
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
     
     using EventNtf_HighBeamSt = ara::com::SkeletonEvent<SwitchSts_E>;
     using EventNotifyHighBeamFaults = ara::com::SkeletonEvent<LightFaults_E>;
     using EventNotifyHMASwSts = ara::com::SkeletonEvent<HMASwSts_E>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassRR_Req = ara::com::SkeletonMethod<OutputRR_Req, HighBeamReq_S>;
using ExecuterClassget_HighBeamSts = ara::com::SkeletonMethod<Outputget_HighBeamSts>;
using ExecuterClassgetHighBeamFaults = ara::com::SkeletonMethod<OutputgetHighBeamFaults>;
using ExecuterClassgetHMASwSts = ara::com::SkeletonMethod<OutputgetHMASwSts>;
using ExecuterClassSetHMASwSts = ara::com::SkeletonMethod<OutputSetHMASwSts, HMASwSts_E>;
} // namespace methods



class Enh_HighBeamSkeleton : private ::com::service_deployment::SkeletonWithMethods<5> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<5>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using RR_ReqOutput = OutputRR_Req;
    using get_HighBeamStsOutput = Outputget_HighBeamSts;
    using getHighBeamFaultsOutput = OutputgetHighBeamFaults;
    using getHMASwStsOutput = OutputgetHMASwSts;
    using SetHMASwStsOutput = OutputSetHMASwSts;
    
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
    Enh_HighBeamSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_HighBeamSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    Enh_HighBeamSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~Enh_HighBeamSkeleton() override;
            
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
    events::EventNtf_HighBeamSt EventNtf_HighBeamSt{};
    events::EventNotifyHighBeamFaults EventNotifyHighBeamFaults{};
    events::EventNotifyHMASwSts EventNotifyHMASwSts{};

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
      virtual ara::core::Future<OutputRR_Req> RR_Req(const HighBeamReq_S param) = 0;
      virtual ara::core::Future<Outputget_HighBeamSts> get_HighBeamSts() = 0;
      virtual ara::core::Future<OutputgetHighBeamFaults> getHighBeamFaults() = 0;
      virtual ara::core::Future<OutputgetHMASwSts> getHMASwSts() = 0;
      virtual ara::core::Future<OutputSetHMASwSts> SetHMASwSts(const HMASwSts_E param) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassRR_Req executerInstanceRR_Req{};
    methods::ExecuterClassget_HighBeamSts executerInstanceget_HighBeamSts{};
    methods::ExecuterClassgetHighBeamFaults executerInstancegetHighBeamFaults{};
    methods::ExecuterClassgetHMASwSts executerInstancegetHMASwSts{};
    methods::ExecuterClassSetHMASwSts executerInstanceSetHMASwSts{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
