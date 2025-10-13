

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
 * \\file  dvdiagcmd_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for DvDiagCmd
 *
 */
#ifndef COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_DVDIAG_DVDIAGCMD_SKELETON_H_INCLUDED


#include "com/bosch/wave3/dvdiag/dvdiagcmd_common.h"
#include "ara/runtime.h"
#include "service_deployment/SkeletonWithMethods.hpp"
#include "ara/com/e2e/types.h"

#include "ara/com/SkeletonMethod.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace dvdiag 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassSetLedState = ara::com::SkeletonMethod<OutputSetLedState, LED_ID, STATE_OF_LED>;
using ExecuterClassGetLedState = ara::com::SkeletonMethod<OutputGetLedState, LED_ID>;
using ExecuterClassSlayCamera = ara::com::SkeletonMethod<OutputSlayCamera>;
using ExecuterClassSetCameraTestPattern = ara::com::SkeletonMethod<OutputSetCameraTestPattern, CAMERA_ID, TP_STATE>;
using ExecuterClassShowCameraOnDisplay = ara::com::SkeletonMethod<OutputShowCameraOnDisplay, CAMERA_ID, DISPLAY_ID>;
using ExecuterClassDumpCameraYuv = ara::com::SkeletonMethod<OutputDumpCameraYuv, CAMERA_ID>;
using ExecuterClassPullCameraYuv = ara::com::SkeletonMethod<OutputPullCameraYuv, string, string, string, string, uint32_t>;
using ExecuterClassDeleteCameraYuv = ara::com::SkeletonMethod<OutputDeleteCameraYuv>;
using ExecuterClassCombineAllCamerasToDisplay = ara::com::SkeletonMethod<OutputCombineAllCamerasToDisplay, DISPLAY_ID>;
using ExecuterClassCombineCameraGroupToDisplay = ara::com::SkeletonMethod<OutputCombineCameraGroupToDisplay, CAMERA_GROUP_ID, DISPLAY_ID>;
using ExecuterClassStopCameraPreview = ara::com::SkeletonMethod<OutputStopCameraPreview>;
using ExecuterClassRequestDumpResult = ara::com::SkeletonMethod<OutputRequestDumpResult, CAMERA_ID>;
using ExecuterClassSetDisplayTestPattern = ara::com::SkeletonMethod<OutputSetDisplayTestPattern, DISPLAY_ID, COLOR, TP_STATE>;
using ExecuterClassGnssPpsinStatus = ara::com::SkeletonMethod<OutputGnssPpsinStatus>;
using ExecuterClassGnssAvailableSatellites = ara::com::SkeletonMethod<OutputGnssAvailableSatellites>;
using ExecuterClassGnssBand = ara::com::SkeletonMethod<OutputGnssBand>;
using ExecuterClassGnssPositionInfo = ara::com::SkeletonMethod<OutputGnssPositionInfo>;
using ExecuterClassGnssGyro = ara::com::SkeletonMethod<OutputGnssGyro>;
using ExecuterClassGnssAccele = ara::com::SkeletonMethod<OutputGnssAccele>;
using ExecuterClassHsmStatus = ara::com::SkeletonMethod<OutputHsmStatus>;
using ExecuterClassSetVlan69Ip = ara::com::SkeletonMethod<OutputSetVlan69Ip, string>;
using ExecuterClassGetPocStatus = ara::com::SkeletonMethod<OutputGetPocStatus>;
using ExecuterClassSetCpuLoad = ara::com::SkeletonMethod<OutputSetCpuLoad, LoadVector>;
using ExecuterClassStopCpuLoad = ara::com::SkeletonMethod<OutputStopCpuLoad>;
using ExecuterClassSetGpuLoad = ara::com::SkeletonMethod<OutputSetGpuLoad, LOAD_LEVEL>;
using ExecuterClassStopGpuLoad = ara::com::SkeletonMethod<OutputStopGpuLoad>;
using ExecuterClassSetBpuLoad = ara::com::SkeletonMethod<OutputSetBpuLoad, uint8_t>;
using ExecuterClassStopBpuLoad = ara::com::SkeletonMethod<OutputStopBpuLoad>;
} // namespace methods



class DvDiagCmdSkeleton : private ::com::service_deployment::SkeletonWithMethods<28> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<28>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using SetLedStateOutput = OutputSetLedState;
    using GetLedStateOutput = OutputGetLedState;
    using SlayCameraOutput = OutputSlayCamera;
    using SetCameraTestPatternOutput = OutputSetCameraTestPattern;
    using ShowCameraOnDisplayOutput = OutputShowCameraOnDisplay;
    using DumpCameraYuvOutput = OutputDumpCameraYuv;
    using PullCameraYuvOutput = OutputPullCameraYuv;
    using DeleteCameraYuvOutput = OutputDeleteCameraYuv;
    using CombineAllCamerasToDisplayOutput = OutputCombineAllCamerasToDisplay;
    using CombineCameraGroupToDisplayOutput = OutputCombineCameraGroupToDisplay;
    using StopCameraPreviewOutput = OutputStopCameraPreview;
    using RequestDumpResultOutput = OutputRequestDumpResult;
    using SetDisplayTestPatternOutput = OutputSetDisplayTestPattern;
    using GnssPpsinStatusOutput = OutputGnssPpsinStatus;
    using GnssAvailableSatellitesOutput = OutputGnssAvailableSatellites;
    using GnssBandOutput = OutputGnssBand;
    using GnssPositionInfoOutput = OutputGnssPositionInfo;
    using GnssGyroOutput = OutputGnssGyro;
    using GnssAcceleOutput = OutputGnssAccele;
    using HsmStatusOutput = OutputHsmStatus;
    using SetVlan69IpOutput = OutputSetVlan69Ip;
    using GetPocStatusOutput = OutputGetPocStatus;
    using SetCpuLoadOutput = OutputSetCpuLoad;
    using StopCpuLoadOutput = OutputStopCpuLoad;
    using SetGpuLoadOutput = OutputSetGpuLoad;
    using StopGpuLoadOutput = OutputStopGpuLoad;
    using SetBpuLoadOutput = OutputSetBpuLoad;
    using StopBpuLoadOutput = OutputStopBpuLoad;
    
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
    DvDiagCmdSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    DvDiagCmdSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    DvDiagCmdSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~DvDiagCmdSkeleton() override;
            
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
      virtual ara::core::Future<OutputSetLedState> SetLedState(const LED_ID led_id,  const STATE_OF_LED led_state) = 0;
      virtual ara::core::Future<OutputGetLedState> GetLedState(const LED_ID led_id) = 0;
      virtual ara::core::Future<OutputSlayCamera> SlayCamera() = 0;
      virtual ara::core::Future<OutputSetCameraTestPattern> SetCameraTestPattern(const CAMERA_ID camera_id,  const TP_STATE state) = 0;
      virtual ara::core::Future<OutputShowCameraOnDisplay> ShowCameraOnDisplay(const CAMERA_ID camera_id,  const DISPLAY_ID display_id) = 0;
      virtual ara::core::Future<OutputDumpCameraYuv> DumpCameraYuv(const CAMERA_ID camera_id) = 0;
      virtual ara::core::Future<OutputPullCameraYuv> PullCameraYuv(const string path,  const string user_name,  const string pass_word,  const string sftp_ip,  const uint32_t sftp_port) = 0;
      virtual ara::core::Future<OutputDeleteCameraYuv> DeleteCameraYuv() = 0;
      virtual ara::core::Future<OutputCombineAllCamerasToDisplay> CombineAllCamerasToDisplay(const DISPLAY_ID display_id) = 0;
      virtual ara::core::Future<OutputCombineCameraGroupToDisplay> CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id,  const DISPLAY_ID display_id) = 0;
      virtual ara::core::Future<OutputStopCameraPreview> StopCameraPreview() = 0;
      virtual ara::core::Future<OutputRequestDumpResult> RequestDumpResult(const CAMERA_ID camera_id) = 0;
      virtual ara::core::Future<OutputSetDisplayTestPattern> SetDisplayTestPattern(const DISPLAY_ID display_id,  const COLOR color,  const TP_STATE state) = 0;
      virtual ara::core::Future<OutputGnssPpsinStatus> GnssPpsinStatus() = 0;
      virtual ara::core::Future<OutputGnssAvailableSatellites> GnssAvailableSatellites() = 0;
      virtual ara::core::Future<OutputGnssBand> GnssBand() = 0;
      virtual ara::core::Future<OutputGnssPositionInfo> GnssPositionInfo() = 0;
      virtual ara::core::Future<OutputGnssGyro> GnssGyro() = 0;
      virtual ara::core::Future<OutputGnssAccele> GnssAccele() = 0;
      virtual ara::core::Future<OutputHsmStatus> HsmStatus() = 0;
      virtual ara::core::Future<OutputSetVlan69Ip> SetVlan69Ip(const string ip) = 0;
      virtual ara::core::Future<OutputGetPocStatus> GetPocStatus() = 0;
      virtual ara::core::Future<OutputSetCpuLoad> SetCpuLoad(const LoadVector load) = 0;
      virtual ara::core::Future<OutputStopCpuLoad> StopCpuLoad() = 0;
      virtual ara::core::Future<OutputSetGpuLoad> SetGpuLoad(const LOAD_LEVEL load) = 0;
      virtual ara::core::Future<OutputStopGpuLoad> StopGpuLoad() = 0;
      virtual ara::core::Future<OutputSetBpuLoad> SetBpuLoad(const uint8_t level) = 0;
      virtual ara::core::Future<OutputStopBpuLoad> StopBpuLoad() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassSetLedState executerInstanceSetLedState{};
    methods::ExecuterClassGetLedState executerInstanceGetLedState{};
    methods::ExecuterClassSlayCamera executerInstanceSlayCamera{};
    methods::ExecuterClassSetCameraTestPattern executerInstanceSetCameraTestPattern{};
    methods::ExecuterClassShowCameraOnDisplay executerInstanceShowCameraOnDisplay{};
    methods::ExecuterClassDumpCameraYuv executerInstanceDumpCameraYuv{};
    methods::ExecuterClassPullCameraYuv executerInstancePullCameraYuv{};
    methods::ExecuterClassDeleteCameraYuv executerInstanceDeleteCameraYuv{};
    methods::ExecuterClassCombineAllCamerasToDisplay executerInstanceCombineAllCamerasToDisplay{};
    methods::ExecuterClassCombineCameraGroupToDisplay executerInstanceCombineCameraGroupToDisplay{};
    methods::ExecuterClassStopCameraPreview executerInstanceStopCameraPreview{};
    methods::ExecuterClassRequestDumpResult executerInstanceRequestDumpResult{};
    methods::ExecuterClassSetDisplayTestPattern executerInstanceSetDisplayTestPattern{};
    methods::ExecuterClassGnssPpsinStatus executerInstanceGnssPpsinStatus{};
    methods::ExecuterClassGnssAvailableSatellites executerInstanceGnssAvailableSatellites{};
    methods::ExecuterClassGnssBand executerInstanceGnssBand{};
    methods::ExecuterClassGnssPositionInfo executerInstanceGnssPositionInfo{};
    methods::ExecuterClassGnssGyro executerInstanceGnssGyro{};
    methods::ExecuterClassGnssAccele executerInstanceGnssAccele{};
    methods::ExecuterClassHsmStatus executerInstanceHsmStatus{};
    methods::ExecuterClassSetVlan69Ip executerInstanceSetVlan69Ip{};
    methods::ExecuterClassGetPocStatus executerInstanceGetPocStatus{};
    methods::ExecuterClassSetCpuLoad executerInstanceSetCpuLoad{};
    methods::ExecuterClassStopCpuLoad executerInstanceStopCpuLoad{};
    methods::ExecuterClassSetGpuLoad executerInstanceSetGpuLoad{};
    methods::ExecuterClassStopGpuLoad executerInstanceStopGpuLoad{};
    methods::ExecuterClassSetBpuLoad executerInstanceSetBpuLoad{};
    methods::ExecuterClassStopBpuLoad executerInstanceStopBpuLoad{};
};

} // namespace skeleton
} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
