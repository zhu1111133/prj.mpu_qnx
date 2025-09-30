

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
 * \\file  ems_lvbatt_2_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EMS_LVBatt_2
 *
 */
#ifndef RB_CAMERA_SERVICE_EMS_LVBATT_2_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_EMS_LVBATT_2_SKELETON_H_INCLUDED


#include "rb/camera/service/ems_lvbatt_2_common.h"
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
     
     using EventNotifySOC = ara::com::SkeletonEvent<EMS_Percent>;
     using EventNotifySOE = ara::com::SkeletonEvent<EMS_LvBattAccuStat>;
     using EventNotifySOH = ara::com::SkeletonEvent<EMS_Percent>;
     using EventNotifyAlarm = ara::com::SkeletonEvent<EMS_LvBattAlarmEvent>;
     using EventNotifyVolt = ara::com::SkeletonEvent<EMS_LvVoltage>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassgetSOC = ara::com::SkeletonMethod<OutputgetSOC, EMS_RrInpPara>;
using ExecuterClassgetSOE = ara::com::SkeletonMethod<OutputgetSOE, EMS_RrInpPara>;
using ExecuterClassgetSOH = ara::com::SkeletonMethod<OutputgetSOH, EMS_RrInpPara>;
using ExecuterClasssetLowSocThrd = ara::com::SkeletonMethod<OutputsetLowSocThrd, EMS_Percent>;
using ExecuterClassgetAccuStat = ara::com::SkeletonMethod<OutputgetAccuStat, EMS_RrInpPara>;
using ExecuterClassgetVolt = ara::com::SkeletonMethod<OutputgetVolt, EMS_RrInpPara>;
} // namespace methods



class EMS_LVBatt_2Skeleton : private ::com::service_deployment::SkeletonWithMethods<6> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<6>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using getSOCOutput = OutputgetSOC;
    using getSOEOutput = OutputgetSOE;
    using getSOHOutput = OutputgetSOH;
    using setLowSocThrdOutput = OutputsetLowSocThrd;
    using getAccuStatOutput = OutputgetAccuStat;
    using getVoltOutput = OutputgetVolt;
    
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
    EMS_LVBatt_2Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EMS_LVBatt_2Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EMS_LVBatt_2Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~EMS_LVBatt_2Skeleton() override;
            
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
    events::EventNotifySOC EventNotifySOC{};
    events::EventNotifySOE EventNotifySOE{};
    events::EventNotifySOH EventNotifySOH{};
    events::EventNotifyAlarm EventNotifyAlarm{};
    events::EventNotifyVolt EventNotifyVolt{};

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
      virtual ara::core::Future<OutputgetSOC> getSOC(const EMS_RrInpPara param) = 0;
      virtual ara::core::Future<OutputgetSOE> getSOE(const EMS_RrInpPara param) = 0;
      virtual ara::core::Future<OutputgetSOH> getSOH(const EMS_RrInpPara param) = 0;
      virtual ara::core::Future<OutputsetLowSocThrd> setLowSocThrd(const EMS_Percent param) = 0;
      virtual ara::core::Future<OutputgetAccuStat> getAccuStat(const EMS_RrInpPara param) = 0;
      virtual ara::core::Future<OutputgetVolt> getVolt(const EMS_RrInpPara param) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassgetSOC executerInstancegetSOC{};
    methods::ExecuterClassgetSOE executerInstancegetSOE{};
    methods::ExecuterClassgetSOH executerInstancegetSOH{};
    methods::ExecuterClasssetLowSocThrd executerInstancesetLowSocThrd{};
    methods::ExecuterClassgetAccuStat executerInstancegetAccuStat{};
    methods::ExecuterClassgetVolt executerInstancegetVolt{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
