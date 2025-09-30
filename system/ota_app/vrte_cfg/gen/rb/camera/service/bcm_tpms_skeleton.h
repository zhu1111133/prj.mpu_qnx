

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
 * \\file  bcm_tpms_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for BCM_TPMS
 *
 */
#ifndef RB_CAMERA_SERVICE_BCM_TPMS_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_BCM_TPMS_SKELETON_H_INCLUDED


#include "rb/camera/service/bcm_tpms_common.h"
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
     
     using EventNotifySysErr = ara::com::SkeletonEvent<TPMS_SysErr>;
     using EventNotifyWarnLampSts = ara::com::SkeletonEvent<TPMS_WarnLampSts>;
     using EventNotifyFLWarnStuc = ara::com::SkeletonEvent<TPMS_Warn_S>;
     using EventNotifyFRWarnStuc = ara::com::SkeletonEvent<TPMS_Warn_S>;
     using EventNotifyRLWarnStuc = ara::com::SkeletonEvent<TPMS_Warn_S>;
     using EventNotifyRRWarnStuc = ara::com::SkeletonEvent<TPMS_Warn_S>;
     using EventNotifyFLWarnCANEnum = ara::com::SkeletonEvent<TPMS_WarnCAN_E>;
     using EventNotifyFRWarnCANEnum = ara::com::SkeletonEvent<TPMS_WarnCAN_E>;
     using EventNotifyRLWarnCANEnum = ara::com::SkeletonEvent<TPMS_WarnCAN_E>;
     using EventNotifyRRWarnCANEnum = ara::com::SkeletonEvent<TPMS_WarnCAN_E>;
     using EventNotifyFLTempCANCelcius = ara::com::SkeletonEvent<TPMS_TemVal>;
     using EventNotifyFRTempCANCelcius = ara::com::SkeletonEvent<TPMS_TemVal>;
     using EventNotifyRLTempCANCelcius = ara::com::SkeletonEvent<TPMS_TemVal>;
     using EventNotifyRRTempCANCelcius = ara::com::SkeletonEvent<TPMS_TemVal>;
     using EventNotifyFLPresCANKPa = ara::com::SkeletonEvent<TPMS_PreVal>;
     using EventNotifyFRPresCANKPa = ara::com::SkeletonEvent<TPMS_PreVal>;
     using EventNotifyRLPresCANKPa = ara::com::SkeletonEvent<TPMS_PreVal>;
     using EventNotifyRRPresCANKPa = ara::com::SkeletonEvent<TPMS_PreVal>;
     using EventNotifyTestModeSts = ara::com::SkeletonEvent<TPMS_TestModeSts>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassgetSysErr = ara::com::SkeletonMethod<OutputgetSysErr>;
using ExecuterClassgetWarnLampSts = ara::com::SkeletonMethod<OutputgetWarnLampSts>;
using ExecuterClassgetFLWarnStuc = ara::com::SkeletonMethod<OutputgetFLWarnStuc>;
using ExecuterClassgetFRWarnStuc = ara::com::SkeletonMethod<OutputgetFRWarnStuc>;
using ExecuterClassgetRLWarnStuc = ara::com::SkeletonMethod<OutputgetRLWarnStuc>;
using ExecuterClassgetRRWarnStuc = ara::com::SkeletonMethod<OutputgetRRWarnStuc>;
using ExecuterClassgetFLWarnCANEnum = ara::com::SkeletonMethod<OutputgetFLWarnCANEnum>;
using ExecuterClassgetFRWarnCANEnum = ara::com::SkeletonMethod<OutputgetFRWarnCANEnum>;
using ExecuterClassgetRLWarnCANEnum = ara::com::SkeletonMethod<OutputgetRLWarnCANEnum>;
using ExecuterClassgetRRWarnCANEnum = ara::com::SkeletonMethod<OutputgetRRWarnCANEnum>;
using ExecuterClassgetFLTempCANCelcius = ara::com::SkeletonMethod<OutputgetFLTempCANCelcius>;
using ExecuterClassgetFRTempCANCelcius = ara::com::SkeletonMethod<OutputgetFRTempCANCelcius>;
using ExecuterClassgetRLTempCANCelcius = ara::com::SkeletonMethod<OutputgetRLTempCANCelcius>;
using ExecuterClassgetRRTempCANCelcius = ara::com::SkeletonMethod<OutputgetRRTempCANCelcius>;
using ExecuterClassgetFLPresCANKPa = ara::com::SkeletonMethod<OutputgetFLPresCANKPa>;
using ExecuterClassgetFRPresCANKPa = ara::com::SkeletonMethod<OutputgetFRPresCANKPa>;
using ExecuterClassgetRLPresCANKPa = ara::com::SkeletonMethod<OutputgetRLPresCANKPa>;
using ExecuterClassgetRRPresCANKPa = ara::com::SkeletonMethod<OutputgetRRPresCANKPa>;
} // namespace methods



class BCM_TPMSSkeleton : private ::com::service_deployment::SkeletonWithMethods<18> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<18>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using getSysErrOutput = OutputgetSysErr;
    using getWarnLampStsOutput = OutputgetWarnLampSts;
    using getFLWarnStucOutput = OutputgetFLWarnStuc;
    using getFRWarnStucOutput = OutputgetFRWarnStuc;
    using getRLWarnStucOutput = OutputgetRLWarnStuc;
    using getRRWarnStucOutput = OutputgetRRWarnStuc;
    using getFLWarnCANEnumOutput = OutputgetFLWarnCANEnum;
    using getFRWarnCANEnumOutput = OutputgetFRWarnCANEnum;
    using getRLWarnCANEnumOutput = OutputgetRLWarnCANEnum;
    using getRRWarnCANEnumOutput = OutputgetRRWarnCANEnum;
    using getFLTempCANCelciusOutput = OutputgetFLTempCANCelcius;
    using getFRTempCANCelciusOutput = OutputgetFRTempCANCelcius;
    using getRLTempCANCelciusOutput = OutputgetRLTempCANCelcius;
    using getRRTempCANCelciusOutput = OutputgetRRTempCANCelcius;
    using getFLPresCANKPaOutput = OutputgetFLPresCANKPa;
    using getFRPresCANKPaOutput = OutputgetFRPresCANKPa;
    using getRLPresCANKPaOutput = OutputgetRLPresCANKPa;
    using getRRPresCANKPaOutput = OutputgetRRPresCANKPa;
    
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
    BCM_TPMSSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    BCM_TPMSSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    BCM_TPMSSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~BCM_TPMSSkeleton() override;
            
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
    events::EventNotifySysErr EventNotifySysErr{};
    events::EventNotifyWarnLampSts EventNotifyWarnLampSts{};
    events::EventNotifyFLWarnStuc EventNotifyFLWarnStuc{};
    events::EventNotifyFRWarnStuc EventNotifyFRWarnStuc{};
    events::EventNotifyRLWarnStuc EventNotifyRLWarnStuc{};
    events::EventNotifyRRWarnStuc EventNotifyRRWarnStuc{};
    events::EventNotifyFLWarnCANEnum EventNotifyFLWarnCANEnum{};
    events::EventNotifyFRWarnCANEnum EventNotifyFRWarnCANEnum{};
    events::EventNotifyRLWarnCANEnum EventNotifyRLWarnCANEnum{};
    events::EventNotifyRRWarnCANEnum EventNotifyRRWarnCANEnum{};
    events::EventNotifyFLTempCANCelcius EventNotifyFLTempCANCelcius{};
    events::EventNotifyFRTempCANCelcius EventNotifyFRTempCANCelcius{};
    events::EventNotifyRLTempCANCelcius EventNotifyRLTempCANCelcius{};
    events::EventNotifyRRTempCANCelcius EventNotifyRRTempCANCelcius{};
    events::EventNotifyFLPresCANKPa EventNotifyFLPresCANKPa{};
    events::EventNotifyFRPresCANKPa EventNotifyFRPresCANKPa{};
    events::EventNotifyRLPresCANKPa EventNotifyRLPresCANKPa{};
    events::EventNotifyRRPresCANKPa EventNotifyRRPresCANKPa{};
    events::EventNotifyTestModeSts EventNotifyTestModeSts{};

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
      virtual ara::core::Future<OutputgetSysErr> getSysErr() = 0;
      virtual ara::core::Future<OutputgetWarnLampSts> getWarnLampSts() = 0;
      virtual ara::core::Future<OutputgetFLWarnStuc> getFLWarnStuc() = 0;
      virtual ara::core::Future<OutputgetFRWarnStuc> getFRWarnStuc() = 0;
      virtual ara::core::Future<OutputgetRLWarnStuc> getRLWarnStuc() = 0;
      virtual ara::core::Future<OutputgetRRWarnStuc> getRRWarnStuc() = 0;
      virtual ara::core::Future<OutputgetFLWarnCANEnum> getFLWarnCANEnum() = 0;
      virtual ara::core::Future<OutputgetFRWarnCANEnum> getFRWarnCANEnum() = 0;
      virtual ara::core::Future<OutputgetRLWarnCANEnum> getRLWarnCANEnum() = 0;
      virtual ara::core::Future<OutputgetRRWarnCANEnum> getRRWarnCANEnum() = 0;
      virtual ara::core::Future<OutputgetFLTempCANCelcius> getFLTempCANCelcius() = 0;
      virtual ara::core::Future<OutputgetFRTempCANCelcius> getFRTempCANCelcius() = 0;
      virtual ara::core::Future<OutputgetRLTempCANCelcius> getRLTempCANCelcius() = 0;
      virtual ara::core::Future<OutputgetRRTempCANCelcius> getRRTempCANCelcius() = 0;
      virtual ara::core::Future<OutputgetFLPresCANKPa> getFLPresCANKPa() = 0;
      virtual ara::core::Future<OutputgetFRPresCANKPa> getFRPresCANKPa() = 0;
      virtual ara::core::Future<OutputgetRLPresCANKPa> getRLPresCANKPa() = 0;
      virtual ara::core::Future<OutputgetRRPresCANKPa> getRRPresCANKPa() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassgetSysErr executerInstancegetSysErr{};
    methods::ExecuterClassgetWarnLampSts executerInstancegetWarnLampSts{};
    methods::ExecuterClassgetFLWarnStuc executerInstancegetFLWarnStuc{};
    methods::ExecuterClassgetFRWarnStuc executerInstancegetFRWarnStuc{};
    methods::ExecuterClassgetRLWarnStuc executerInstancegetRLWarnStuc{};
    methods::ExecuterClassgetRRWarnStuc executerInstancegetRRWarnStuc{};
    methods::ExecuterClassgetFLWarnCANEnum executerInstancegetFLWarnCANEnum{};
    methods::ExecuterClassgetFRWarnCANEnum executerInstancegetFRWarnCANEnum{};
    methods::ExecuterClassgetRLWarnCANEnum executerInstancegetRLWarnCANEnum{};
    methods::ExecuterClassgetRRWarnCANEnum executerInstancegetRRWarnCANEnum{};
    methods::ExecuterClassgetFLTempCANCelcius executerInstancegetFLTempCANCelcius{};
    methods::ExecuterClassgetFRTempCANCelcius executerInstancegetFRTempCANCelcius{};
    methods::ExecuterClassgetRLTempCANCelcius executerInstancegetRLTempCANCelcius{};
    methods::ExecuterClassgetRRTempCANCelcius executerInstancegetRRTempCANCelcius{};
    methods::ExecuterClassgetFLPresCANKPa executerInstancegetFLPresCANKPa{};
    methods::ExecuterClassgetFRPresCANKPa executerInstancegetFRPresCANKPa{};
    methods::ExecuterClassgetRLPresCANKPa executerInstancegetRLPresCANKPa{};
    methods::ExecuterClassgetRRPresCANKPa executerInstancegetRRPresCANKPa{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
