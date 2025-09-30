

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
 * \\file  drivemode_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for DriveMode
 *
 */
#ifndef RB_CAMERA_SERVICE_DRIVEMODE_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_DRIVEMODE_SKELETON_H_INCLUDED


#include "rb/camera/service/drivemode_common.h"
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
     
     using EventNotifyDriveModeStatus = ara::com::SkeletonEvent<DriveMode_u8>;
     using EventNotifyFailureRemind = ara::com::SkeletonEvent<FailureRemind>;
     using EventNotifyPropulsionModeStatus = ara::com::SkeletonEvent<PropulsionMode>;
     using EventNotifySteeringModeStatus = ara::com::SkeletonEvent<SteeringMode>;
     using EventNotifySuspensionDamping = ara::com::SkeletonEvent<SuspensionDamping>;
     using EventNotifySuspensionHeight = ara::com::SkeletonEvent<SuspensionHeight>;
     using EventNotifyESPMode = ara::com::SkeletonEvent<ESPMode>;
     using EventNotifyAirconditionMode = ara::com::SkeletonEvent<AirconditionMode>;
     using EventNotifyBrakePedalFeelMode = ara::com::SkeletonEvent<BrakePedalFeel>;
     using EventNotifySetBrakePedalFeelMode = ara::com::SkeletonEvent<BrakePedalFeel>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassgetDriveModetStatus = ara::com::SkeletonMethod<OutputgetDriveModetStatus>;
using ExecuterClassgetFailureRemind = ara::com::SkeletonMethod<OutputgetFailureRemind>;
using ExecuterClassgetPropulsionMode = ara::com::SkeletonMethod<OutputgetPropulsionMode>;
using ExecuterClassgetSteeringModeMode = ara::com::SkeletonMethod<OutputgetSteeringModeMode>;
using ExecuterClassgetSuspensionDamping = ara::com::SkeletonMethod<OutputgetSuspensionDamping>;
using ExecuterClassgetSuspensionHeight = ara::com::SkeletonMethod<OutputgetSuspensionHeight>;
using ExecuterClassgetESPMode = ara::com::SkeletonMethod<OutputgetESPMode>;
using ExecuterClassgetAirconditionMode = ara::com::SkeletonMethod<OutputgetAirconditionMode>;
using ExecuterClassgetBrakePedalFeelMode = ara::com::SkeletonMethod<OutputgetBrakePedalFeelMode>;
} // namespace methods



class DriveModeSkeleton : private ::com::service_deployment::SkeletonWithMethods<9> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<9>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using getDriveModetStatusOutput = OutputgetDriveModetStatus;
    using getFailureRemindOutput = OutputgetFailureRemind;
    using getPropulsionModeOutput = OutputgetPropulsionMode;
    using getSteeringModeModeOutput = OutputgetSteeringModeMode;
    using getSuspensionDampingOutput = OutputgetSuspensionDamping;
    using getSuspensionHeightOutput = OutputgetSuspensionHeight;
    using getESPModeOutput = OutputgetESPMode;
    using getAirconditionModeOutput = OutputgetAirconditionMode;
    using getBrakePedalFeelModeOutput = OutputgetBrakePedalFeelMode;
    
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
    DriveModeSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    DriveModeSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    DriveModeSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~DriveModeSkeleton() override;
            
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
    events::EventNotifyDriveModeStatus EventNotifyDriveModeStatus{};
    events::EventNotifyFailureRemind EventNotifyFailureRemind{};
    events::EventNotifyPropulsionModeStatus EventNotifyPropulsionModeStatus{};
    events::EventNotifySteeringModeStatus EventNotifySteeringModeStatus{};
    events::EventNotifySuspensionDamping EventNotifySuspensionDamping{};
    events::EventNotifySuspensionHeight EventNotifySuspensionHeight{};
    events::EventNotifyESPMode EventNotifyESPMode{};
    events::EventNotifyAirconditionMode EventNotifyAirconditionMode{};
    events::EventNotifyBrakePedalFeelMode EventNotifyBrakePedalFeelMode{};
    events::EventNotifySetBrakePedalFeelMode EventNotifySetBrakePedalFeelMode{};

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
      virtual ara::core::Future<OutputgetDriveModetStatus> getDriveModetStatus() = 0;
      virtual ara::core::Future<OutputgetFailureRemind> getFailureRemind() = 0;
      virtual ara::core::Future<OutputgetPropulsionMode> getPropulsionMode() = 0;
      virtual ara::core::Future<OutputgetSteeringModeMode> getSteeringModeMode() = 0;
      virtual ara::core::Future<OutputgetSuspensionDamping> getSuspensionDamping() = 0;
      virtual ara::core::Future<OutputgetSuspensionHeight> getSuspensionHeight() = 0;
      virtual ara::core::Future<OutputgetESPMode> getESPMode() = 0;
      virtual ara::core::Future<OutputgetAirconditionMode> getAirconditionMode() = 0;
      virtual ara::core::Future<OutputgetBrakePedalFeelMode> getBrakePedalFeelMode() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassgetDriveModetStatus executerInstancegetDriveModetStatus{};
    methods::ExecuterClassgetFailureRemind executerInstancegetFailureRemind{};
    methods::ExecuterClassgetPropulsionMode executerInstancegetPropulsionMode{};
    methods::ExecuterClassgetSteeringModeMode executerInstancegetSteeringModeMode{};
    methods::ExecuterClassgetSuspensionDamping executerInstancegetSuspensionDamping{};
    methods::ExecuterClassgetSuspensionHeight executerInstancegetSuspensionHeight{};
    methods::ExecuterClassgetESPMode executerInstancegetESPMode{};
    methods::ExecuterClassgetAirconditionMode executerInstancegetAirconditionMode{};
    methods::ExecuterClassgetBrakePedalFeelMode executerInstancegetBrakePedalFeelMode{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
