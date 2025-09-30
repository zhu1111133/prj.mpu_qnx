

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
 * \\file  tbox_systeminfo_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for TBOX_SystemInfo
 *
 */
#ifndef RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_SKELETON_H_INCLUDED
#define RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_SKELETON_H_INCLUDED


#include "rb/camera/service/tbox_systeminfo_common.h"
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
     
     using EventEvent_NetworkStatus = ara::com::SkeletonEvent<Struct_NetworkStatus>;
     using EventEvent_VehicleDiagStatus = ara::com::SkeletonEvent<Struct_VehicleDiagStatus>;
     using EventEvent_SimCardRegistraionSts = ara::com::SkeletonEvent<Enum_SimCardRegistraionStatus>;
     
} // namespace events

/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassRR_TBoxVersionInfo = ara::com::SkeletonMethod<OutputRR_TBoxVersionInfo>;
using ExecuterClassRR_BleModuleInfo = ara::com::SkeletonMethod<OutputRR_BleModuleInfo>;
using ExecuterClassRR_VIN = ara::com::SkeletonMethod<OutputRR_VIN>;
using ExecuterClassRR_SIMCardinfo = ara::com::SkeletonMethod<OutputRR_SIMCardinfo>;
using ExecuterClassRR_IMEIInfo = ara::com::SkeletonMethod<OutputRR_IMEIInfo>;
using ExecuterClassRR_CallNumberList = ara::com::SkeletonMethod<OutputRR_CallNumberList>;
using ExecuterClassRR_WorkModel = ara::com::SkeletonMethod<OutputRR_WorkModel>;
using ExecuterClassRR_CertificateIssuedMark = ara::com::SkeletonMethod<OutputRR_CertificateIssuedMark>;
using ExecuterClassRR_SetCallNumber = ara::com::SkeletonMethod<OutputRR_SetCallNumber, Struct_SetCallNumber1>;
using ExecuterClassRR_Cellinfo = ara::com::SkeletonMethod<OutputRR_Cellinfo>;
using ExecuterClassRR_VehicleDiag = ara::com::SkeletonMethod<OutputRR_VehicleDiag>;
using ExecuterClassRR_CurrenMonthTalkTime = ara::com::SkeletonMethod<OutputRR_CurrenMonthTalkTime>;
using ExecuterClassRR_TSPConnectionState = ara::com::SkeletonMethod<OutputRR_TSPConnectionState>;
using ExecuterClassRR_MicState = ara::com::SkeletonMethod<OutputRR_MicState>;
using ExecuterClassRR_ECUVersion = ara::com::SkeletonMethod<OutputRR_ECUVersion>;
using ExecuterClassRR_CanConfig = ara::com::SkeletonMethod<OutputRR_CanConfig>;
using ExecuterClassRR_KL15State = ara::com::SkeletonMethod<OutputRR_KL15State>;
using ExecuterClassRR_SPKState = ara::com::SkeletonMethod<OutputRR_SPKState>;
using ExecuterClassRR_AntState = ara::com::SkeletonMethod<OutputRR_AntState>;
using ExecuterClassRR_SimCardRegistraionSts = ara::com::SkeletonMethod<OutputRR_SimCardRegistraionSts>;
} // namespace methods



class TBOX_SystemInfoSkeleton : private ::com::service_deployment::SkeletonWithMethods<20> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<20>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using RR_TBoxVersionInfoOutput = OutputRR_TBoxVersionInfo;
    using RR_BleModuleInfoOutput = OutputRR_BleModuleInfo;
    using RR_VINOutput = OutputRR_VIN;
    using RR_SIMCardinfoOutput = OutputRR_SIMCardinfo;
    using RR_IMEIInfoOutput = OutputRR_IMEIInfo;
    using RR_CallNumberListOutput = OutputRR_CallNumberList;
    using RR_WorkModelOutput = OutputRR_WorkModel;
    using RR_CertificateIssuedMarkOutput = OutputRR_CertificateIssuedMark;
    using RR_SetCallNumberOutput = OutputRR_SetCallNumber;
    using RR_CellinfoOutput = OutputRR_Cellinfo;
    using RR_VehicleDiagOutput = OutputRR_VehicleDiag;
    using RR_CurrenMonthTalkTimeOutput = OutputRR_CurrenMonthTalkTime;
    using RR_TSPConnectionStateOutput = OutputRR_TSPConnectionState;
    using RR_MicStateOutput = OutputRR_MicState;
    using RR_ECUVersionOutput = OutputRR_ECUVersion;
    using RR_CanConfigOutput = OutputRR_CanConfig;
    using RR_KL15StateOutput = OutputRR_KL15State;
    using RR_SPKStateOutput = OutputRR_SPKState;
    using RR_AntStateOutput = OutputRR_AntState;
    using RR_SimCardRegistraionStsOutput = OutputRR_SimCardRegistraionSts;
    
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
    TBOX_SystemInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    TBOX_SystemInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    TBOX_SystemInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~TBOX_SystemInfoSkeleton() override;
            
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
    events::EventEvent_NetworkStatus EventEvent_NetworkStatus{};
    events::EventEvent_VehicleDiagStatus EventEvent_VehicleDiagStatus{};
    events::EventEvent_SimCardRegistraionSts EventEvent_SimCardRegistraionSts{};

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
      virtual ara::core::Future<OutputRR_TBoxVersionInfo> RR_TBoxVersionInfo() = 0;
      virtual ara::core::Future<OutputRR_BleModuleInfo> RR_BleModuleInfo() = 0;
      virtual ara::core::Future<OutputRR_VIN> RR_VIN() = 0;
      virtual ara::core::Future<OutputRR_SIMCardinfo> RR_SIMCardinfo() = 0;
      virtual ara::core::Future<OutputRR_IMEIInfo> RR_IMEIInfo() = 0;
      virtual ara::core::Future<OutputRR_CallNumberList> RR_CallNumberList() = 0;
      virtual ara::core::Future<OutputRR_WorkModel> RR_WorkModel() = 0;
      virtual ara::core::Future<OutputRR_CertificateIssuedMark> RR_CertificateIssuedMark() = 0;
      virtual ara::core::Future<OutputRR_SetCallNumber> RR_SetCallNumber(const Struct_SetCallNumber1 param) = 0;
      virtual ara::core::Future<OutputRR_Cellinfo> RR_Cellinfo() = 0;
      virtual ara::core::Future<OutputRR_VehicleDiag> RR_VehicleDiag() = 0;
      virtual ara::core::Future<OutputRR_CurrenMonthTalkTime> RR_CurrenMonthTalkTime() = 0;
      virtual ara::core::Future<OutputRR_TSPConnectionState> RR_TSPConnectionState() = 0;
      virtual ara::core::Future<OutputRR_MicState> RR_MicState() = 0;
      virtual ara::core::Future<OutputRR_ECUVersion> RR_ECUVersion() = 0;
      virtual ara::core::Future<OutputRR_CanConfig> RR_CanConfig() = 0;
      virtual ara::core::Future<OutputRR_KL15State> RR_KL15State() = 0;
      virtual ara::core::Future<OutputRR_SPKState> RR_SPKState() = 0;
      virtual ara::core::Future<OutputRR_AntState> RR_AntState() = 0;
      virtual ara::core::Future<OutputRR_SimCardRegistraionSts> RR_SimCardRegistraionSts() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassRR_TBoxVersionInfo executerInstanceRR_TBoxVersionInfo{};
    methods::ExecuterClassRR_BleModuleInfo executerInstanceRR_BleModuleInfo{};
    methods::ExecuterClassRR_VIN executerInstanceRR_VIN{};
    methods::ExecuterClassRR_SIMCardinfo executerInstanceRR_SIMCardinfo{};
    methods::ExecuterClassRR_IMEIInfo executerInstanceRR_IMEIInfo{};
    methods::ExecuterClassRR_CallNumberList executerInstanceRR_CallNumberList{};
    methods::ExecuterClassRR_WorkModel executerInstanceRR_WorkModel{};
    methods::ExecuterClassRR_CertificateIssuedMark executerInstanceRR_CertificateIssuedMark{};
    methods::ExecuterClassRR_SetCallNumber executerInstanceRR_SetCallNumber{};
    methods::ExecuterClassRR_Cellinfo executerInstanceRR_Cellinfo{};
    methods::ExecuterClassRR_VehicleDiag executerInstanceRR_VehicleDiag{};
    methods::ExecuterClassRR_CurrenMonthTalkTime executerInstanceRR_CurrenMonthTalkTime{};
    methods::ExecuterClassRR_TSPConnectionState executerInstanceRR_TSPConnectionState{};
    methods::ExecuterClassRR_MicState executerInstanceRR_MicState{};
    methods::ExecuterClassRR_ECUVersion executerInstanceRR_ECUVersion{};
    methods::ExecuterClassRR_CanConfig executerInstanceRR_CanConfig{};
    methods::ExecuterClassRR_KL15State executerInstanceRR_KL15State{};
    methods::ExecuterClassRR_SPKState executerInstanceRR_SPKState{};
    methods::ExecuterClassRR_AntState executerInstanceRR_AntState{};
    methods::ExecuterClassRR_SimCardRegistraionSts executerInstanceRR_SimCardRegistraionSts{};
};

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
#endif
