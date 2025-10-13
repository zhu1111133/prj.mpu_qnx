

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
 * \\file  esminterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EsmInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_ESM_ESMINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_ESM_ESMINTERFACE_SKELETON_H_INCLUDED


#include "com/bosch/wave3/esm/esminterface_common.h"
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
namespace esm 
{
namespace skeleton {


/** 
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
using ExecuterClassGetEsmSwitchFwVersion = ara::com::SkeletonMethod<OutputGetEsmSwitchFwVersion>;
using ExecuterClassGetSwitchEfuseStatus = ara::com::SkeletonMethod<OutputGetSwitchEfuseStatus>;
using ExecuterClassGetPortLinkStatus = ara::com::SkeletonMethod<OutputGetPortLinkStatus, vector_uint8_t>;
using ExecuterClassGetPortCurSqiValue = ara::com::SkeletonMethod<OutputGetPortCurSqiValue, vector_uint8_t>;
using ExecuterClassGetPortMinSqiValue = ara::com::SkeletonMethod<OutputGetPortMinSqiValue, vector_uint8_t>;
using ExecuterClassGetPortPolarityStatus = ara::com::SkeletonMethod<OutputGetPortPolarityStatus, vector_uint8_t>;
using ExecuterClassGetPortMode = ara::com::SkeletonMethod<OutputGetPortMode, vector_uint8_t>;
using ExecuterClassSetPortMode = ara::com::SkeletonMethod<OutputSetPortMode, vector_uint8_t, vector_PortMode>;
using ExecuterClassGetPortSpeed = ara::com::SkeletonMethod<OutputGetPortSpeed, vector_uint8_t>;
using ExecuterClassSetPortSpeed = ara::com::SkeletonMethod<OutputSetPortSpeed, vector_uint8_t, vector_PortSpeed>;
using ExecuterClassGetPortTestMode = ara::com::SkeletonMethod<OutputGetPortTestMode, vector_uint8_t>;
using ExecuterClassSetPortTestMode = ara::com::SkeletonMethod<OutputSetPortTestMode, vector_uint8_t, vector_uint8_t>;
using ExecuterClassGetPortLineStatus = ara::com::SkeletonMethod<OutputGetPortLineStatus, vector_uint8_t>;
using ExecuterClassGetPortDropPktNum = ara::com::SkeletonMethod<OutputGetPortDropPktNum, vector_uint8_t>;
using ExecuterClassEnableTcpdump = ara::com::SkeletonMethod<OutputEnableTcpdump, uint8_t, uint16_t>;
using ExecuterClassDisableTcpDump = ara::com::SkeletonMethod<OutputDisableTcpDump>;
using ExecuterClassEnableSwitchPortMirror = ara::com::SkeletonMethod<OutputEnableSwitchPortMirror, uint8_t, uint16_t, uint16_t>;
using ExecuterClassDisableSwitchPortMirror = ara::com::SkeletonMethod<OutputDisableSwitchPortMirror>;
using ExecuterClassGetPortMibStatistics = ara::com::SkeletonMethod<OutputGetPortMibStatistics, uint8_t>;
using ExecuterClassGetSwitchATU = ara::com::SkeletonMethod<OutputGetSwitchATU>;
using ExecuterClassGetMgbe0_0WorkState = ara::com::SkeletonMethod<OutputGetMgbe0_0WorkState>;
using ExecuterClassReadSwitchReg = ara::com::SkeletonMethod<OutputReadSwitchReg, uint8_t, uint16_t>;
using ExecuterClassWriteSwitchReg = ara::com::SkeletonMethod<OutputWriteSwitchReg, uint8_t, uint16_t, uint32_t>;
using ExecuterClassReadPhyReg = ara::com::SkeletonMethod<OutputReadPhyReg, uint8_t, uint8_t, uint16_t>;
using ExecuterClassWritePhyReg = ara::com::SkeletonMethod<OutputWritePhyReg, uint8_t, uint8_t, uint16_t, uint32_t>;
using ExecuterClassReadPortFramLoseRate = ara::com::SkeletonMethod<OutputReadPortFramLoseRate, vector_uint8_t>;
using ExecuterClassEthWildcardCmd = ara::com::SkeletonMethod<OutputEthWildcardCmd, string>;
using ExecuterClassSwitchFwUpdate = ara::com::SkeletonMethod<OutputSwitchFwUpdate, string>;
using ExecuterClassGetSwitchFwUpdateState = ara::com::SkeletonMethod<OutputGetSwitchFwUpdateState>;
} // namespace methods



class EsmInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods<29> {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods<29>;
public:
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    using GetEsmSwitchFwVersionOutput = OutputGetEsmSwitchFwVersion;
    using GetSwitchEfuseStatusOutput = OutputGetSwitchEfuseStatus;
    using GetPortLinkStatusOutput = OutputGetPortLinkStatus;
    using GetPortCurSqiValueOutput = OutputGetPortCurSqiValue;
    using GetPortMinSqiValueOutput = OutputGetPortMinSqiValue;
    using GetPortPolarityStatusOutput = OutputGetPortPolarityStatus;
    using GetPortModeOutput = OutputGetPortMode;
    using SetPortModeOutput = OutputSetPortMode;
    using GetPortSpeedOutput = OutputGetPortSpeed;
    using SetPortSpeedOutput = OutputSetPortSpeed;
    using GetPortTestModeOutput = OutputGetPortTestMode;
    using SetPortTestModeOutput = OutputSetPortTestMode;
    using GetPortLineStatusOutput = OutputGetPortLineStatus;
    using GetPortDropPktNumOutput = OutputGetPortDropPktNum;
    using EnableTcpdumpOutput = OutputEnableTcpdump;
    using DisableTcpDumpOutput = OutputDisableTcpDump;
    using EnableSwitchPortMirrorOutput = OutputEnableSwitchPortMirror;
    using DisableSwitchPortMirrorOutput = OutputDisableSwitchPortMirror;
    using GetPortMibStatisticsOutput = OutputGetPortMibStatistics;
    using GetSwitchATUOutput = OutputGetSwitchATU;
    using GetMgbe0_0WorkStateOutput = OutputGetMgbe0_0WorkState;
    using ReadSwitchRegOutput = OutputReadSwitchReg;
    using WriteSwitchRegOutput = OutputWriteSwitchReg;
    using ReadPhyRegOutput = OutputReadPhyReg;
    using WritePhyRegOutput = OutputWritePhyReg;
    using ReadPortFramLoseRateOutput = OutputReadPortFramLoseRate;
    using EthWildcardCmdOutput = OutputEthWildcardCmd;
    using GetSwitchFwUpdateStateOutput = OutputGetSwitchFwUpdateState;
    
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
    EsmInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EsmInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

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
    EsmInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~EsmInterfaceSkeleton() override;
            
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
      virtual ara::core::Future<OutputGetEsmSwitchFwVersion> GetEsmSwitchFwVersion() = 0;
      virtual ara::core::Future<OutputGetSwitchEfuseStatus> GetSwitchEfuseStatus() = 0;
      virtual ara::core::Future<OutputGetPortLinkStatus> GetPortLinkStatus(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputGetPortCurSqiValue> GetPortCurSqiValue(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputGetPortMinSqiValue> GetPortMinSqiValue(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputGetPortPolarityStatus> GetPortPolarityStatus(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputGetPortMode> GetPortMode(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputSetPortMode> SetPortMode(const vector_uint8_t portNo,  const vector_PortMode mode) = 0;
      virtual ara::core::Future<OutputGetPortSpeed> GetPortSpeed(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputSetPortSpeed> SetPortSpeed(const vector_uint8_t portNo,  const vector_PortSpeed speed) = 0;
      virtual ara::core::Future<OutputGetPortTestMode> GetPortTestMode(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputSetPortTestMode> SetPortTestMode(const vector_uint8_t portNo,  const vector_uint8_t mode) = 0;
      virtual ara::core::Future<OutputGetPortLineStatus> GetPortLineStatus(const vector_uint8_t portNo) = 0;
      virtual ara::core::Future<OutputGetPortDropPktNum> GetPortDropPktNum(const vector_uint8_t port) = 0;
      virtual ara::core::Future<OutputEnableTcpdump> EnableTcpdump(const uint8_t dumpPort,  const uint16_t time) = 0;
      virtual ara::core::Future<OutputDisableTcpDump> DisableTcpDump() = 0;
      virtual ara::core::Future<OutputEnableSwitchPortMirror> EnableSwitchPortMirror(const uint8_t dstPort,  const uint16_t srcPortMask,  const uint16_t time) = 0;
      virtual ara::core::Future<OutputDisableSwitchPortMirror> DisableSwitchPortMirror() = 0;
      virtual ara::core::Future<OutputGetPortMibStatistics> GetPortMibStatistics(const uint8_t port) = 0;
      virtual ara::core::Future<OutputGetSwitchATU> GetSwitchATU() = 0;
      virtual ara::core::Future<OutputGetMgbe0_0WorkState> GetMgbe0_0WorkState() = 0;
      virtual ara::core::Future<OutputReadSwitchReg> ReadSwitchReg(const uint8_t port,  const uint16_t regAddr) = 0;
      virtual ara::core::Future<OutputWriteSwitchReg> WriteSwitchReg(const uint8_t port,  const uint16_t regAddr,  const uint32_t regVal) = 0;
      virtual ara::core::Future<OutputReadPhyReg> ReadPhyReg(const uint8_t port,  const uint8_t devAddr,  const uint16_t regAddr) = 0;
      virtual ara::core::Future<OutputWritePhyReg> WritePhyReg(const uint8_t port,  const uint8_t devAddr,  const uint16_t regAddr,  const uint32_t regVal) = 0;
      virtual ara::core::Future<OutputReadPortFramLoseRate> ReadPortFramLoseRate(const vector_uint8_t port) = 0;
      virtual ara::core::Future<OutputEthWildcardCmd> EthWildcardCmd(const string reqCmd) = 0;
      virtual ara::core::Future<OutputSwitchFwUpdate> SwitchFwUpdate(const string FwFileName) = 0;
      virtual ara::core::Future<OutputGetSwitchFwUpdateState> GetSwitchFwUpdateState() = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();
 
    /* Method executers */
    methods::ExecuterClassGetEsmSwitchFwVersion executerInstanceGetEsmSwitchFwVersion{};
    methods::ExecuterClassGetSwitchEfuseStatus executerInstanceGetSwitchEfuseStatus{};
    methods::ExecuterClassGetPortLinkStatus executerInstanceGetPortLinkStatus{};
    methods::ExecuterClassGetPortCurSqiValue executerInstanceGetPortCurSqiValue{};
    methods::ExecuterClassGetPortMinSqiValue executerInstanceGetPortMinSqiValue{};
    methods::ExecuterClassGetPortPolarityStatus executerInstanceGetPortPolarityStatus{};
    methods::ExecuterClassGetPortMode executerInstanceGetPortMode{};
    methods::ExecuterClassSetPortMode executerInstanceSetPortMode{};
    methods::ExecuterClassGetPortSpeed executerInstanceGetPortSpeed{};
    methods::ExecuterClassSetPortSpeed executerInstanceSetPortSpeed{};
    methods::ExecuterClassGetPortTestMode executerInstanceGetPortTestMode{};
    methods::ExecuterClassSetPortTestMode executerInstanceSetPortTestMode{};
    methods::ExecuterClassGetPortLineStatus executerInstanceGetPortLineStatus{};
    methods::ExecuterClassGetPortDropPktNum executerInstanceGetPortDropPktNum{};
    methods::ExecuterClassEnableTcpdump executerInstanceEnableTcpdump{};
    methods::ExecuterClassDisableTcpDump executerInstanceDisableTcpDump{};
    methods::ExecuterClassEnableSwitchPortMirror executerInstanceEnableSwitchPortMirror{};
    methods::ExecuterClassDisableSwitchPortMirror executerInstanceDisableSwitchPortMirror{};
    methods::ExecuterClassGetPortMibStatistics executerInstanceGetPortMibStatistics{};
    methods::ExecuterClassGetSwitchATU executerInstanceGetSwitchATU{};
    methods::ExecuterClassGetMgbe0_0WorkState executerInstanceGetMgbe0_0WorkState{};
    methods::ExecuterClassReadSwitchReg executerInstanceReadSwitchReg{};
    methods::ExecuterClassWriteSwitchReg executerInstanceWriteSwitchReg{};
    methods::ExecuterClassReadPhyReg executerInstanceReadPhyReg{};
    methods::ExecuterClassWritePhyReg executerInstanceWritePhyReg{};
    methods::ExecuterClassReadPortFramLoseRate executerInstanceReadPortFramLoseRate{};
    methods::ExecuterClassEthWildcardCmd executerInstanceEthWildcardCmd{};
    methods::ExecuterClassSwitchFwUpdate executerInstanceSwitchFwUpdate{};
    methods::ExecuterClassGetSwitchFwUpdateState executerInstanceGetSwitchFwUpdateState{};
};

} // namespace skeleton
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
