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
     using ExecuterClassGetPortLinkStatus = ara::com::SkeletonMethod<OutputGetPortLinkStatus,vector_uint8_t>;
     using ExecuterClassGetPortCurSqiValue = ara::com::SkeletonMethod<OutputGetPortCurSqiValue,vector_uint8_t>;
     using ExecuterClassGetPortMinSqiValue = ara::com::SkeletonMethod<OutputGetPortMinSqiValue,vector_uint8_t>;
     using ExecuterClassGetPortPolarityStatus = ara::com::SkeletonMethod<OutputGetPortPolarityStatus,vector_uint8_t>;
     using ExecuterClassGetPortMode = ara::com::SkeletonMethod<OutputGetPortMode,vector_uint8_t>;
     using ExecuterClassSetPortMode = ara::com::SkeletonMethod<OutputSetPortMode,vector_uint8_t,vector_PortMode>;
     using ExecuterClassGetPortSpeed = ara::com::SkeletonMethod<OutputGetPortSpeed,vector_uint8_t>;
     using ExecuterClassSetPortSpeed = ara::com::SkeletonMethod<OutputSetPortSpeed,vector_uint8_t,vector_PortSpeed>;
     using ExecuterClassGetPortTestMode = ara::com::SkeletonMethod<OutputGetPortTestMode,vector_uint8_t>;
     using ExecuterClassSetPortTestMode = ara::com::SkeletonMethod<OutputSetPortTestMode,vector_uint8_t,vector_uint8_t>;
     using ExecuterClassGetPortLineStatus = ara::com::SkeletonMethod<OutputGetPortLineStatus,vector_uint8_t>;
     using ExecuterClassGetPortDropPktNum = ara::com::SkeletonMethod<OutputGetPortDropPktNum,vector_uint8_t>;
     using ExecuterClassEnableTcpdump = ara::com::SkeletonMethod<OutputEnableTcpdump,uint8_t,uint16_t>;
     using ExecuterClassDisableTcpDump = ara::com::SkeletonMethod<OutputDisableTcpDump>;
     using ExecuterClassEnableSwitchPortMirror = ara::com::SkeletonMethod<OutputEnableSwitchPortMirror,uint8_t,uint16_t,uint16_t>;
     using ExecuterClassDisableSwitchPortMirror = ara::com::SkeletonMethod<OutputDisableSwitchPortMirror>;
     using ExecuterClassGetPortMibStatistics = ara::com::SkeletonMethod<OutputGetPortMibStatistics,uint8_t>;
     using ExecuterClassGetSwitchATU = ara::com::SkeletonMethod<OutputGetSwitchATU>;
     using ExecuterClassGetMgbe0_0WorkState = ara::com::SkeletonMethod<OutputGetMgbe0_0WorkState>;
     using ExecuterClassReadSwitchReg = ara::com::SkeletonMethod<OutputReadSwitchReg,uint8_t,uint16_t>;
     using ExecuterClassWriteSwitchReg = ara::com::SkeletonMethod<OutputWriteSwitchReg,uint8_t,uint16_t,uint32_t>;
     using ExecuterClassReadPhyReg = ara::com::SkeletonMethod<OutputReadPhyReg,uint8_t,uint8_t,uint16_t>;
     using ExecuterClassWritePhyReg = ara::com::SkeletonMethod<OutputWritePhyReg,uint8_t,uint8_t,uint16_t,uint32_t>;
     using ExecuterClassReadPortFramLoseRate = ara::com::SkeletonMethod<OutputReadPortFramLoseRate,vector_uint8_t>;
     using ExecuterClassEthWildcardCmd = ara::com::SkeletonMethod<OutputEthWildcardCmd,string>;
     using ExecuterClassSwitchFwUpdate = ara::com::SkeletonMethodFireForget<string>;
     using ExecuterClassGetSwitchFwUpdateState = ara::com::SkeletonMethod<OutputGetSwitchFwUpdateState>;
} // namespace methods




class EsmInterfaceSkeleton : private ::com::service_deployment::SkeletonWithMethods {
    using BaseClass = ::com::service_deployment::SkeletonWithMethods;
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
     * @brief Ctor taking instance identifier as parameter.
     */
    EsmInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    EsmInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    EsmInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~EsmInterfaceSkeleton();
            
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
 

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputGetEsmSwitchFwVersion> GetEsmSwitchFwVersion(void) = 0;
      virtual ara::core::Future<OutputGetSwitchEfuseStatus> GetSwitchEfuseStatus(void) = 0;
      virtual ara::core::Future<OutputGetPortLinkStatus> GetPortLinkStatus(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetPortCurSqiValue> GetPortCurSqiValue(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetPortMinSqiValue> GetPortMinSqiValue(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetPortPolarityStatus> GetPortPolarityStatus(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetPortMode> GetPortMode(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputSetPortMode> SetPortMode(const vector_uint8_t input0, const vector_PortMode input1) = 0;
      virtual ara::core::Future<OutputGetPortSpeed> GetPortSpeed(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputSetPortSpeed> SetPortSpeed(const vector_uint8_t input0, const vector_PortSpeed input1) = 0;
      virtual ara::core::Future<OutputGetPortTestMode> GetPortTestMode(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputSetPortTestMode> SetPortTestMode(const vector_uint8_t input0, const vector_uint8_t input1) = 0;
      virtual ara::core::Future<OutputGetPortLineStatus> GetPortLineStatus(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetPortDropPktNum> GetPortDropPktNum(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputEnableTcpdump> EnableTcpdump(const uint8_t input0, const uint16_t input1) = 0;
      virtual ara::core::Future<OutputDisableTcpDump> DisableTcpDump(void) = 0;
      virtual ara::core::Future<OutputEnableSwitchPortMirror> EnableSwitchPortMirror(const uint8_t input0, const uint16_t input1, const uint16_t input2) = 0;
      virtual ara::core::Future<OutputDisableSwitchPortMirror> DisableSwitchPortMirror(void) = 0;
      virtual ara::core::Future<OutputGetPortMibStatistics> GetPortMibStatistics(const uint8_t input0) = 0;
      virtual ara::core::Future<OutputGetSwitchATU> GetSwitchATU(void) = 0;
      virtual ara::core::Future<OutputGetMgbe0_0WorkState> GetMgbe0_0WorkState(void) = 0;
      virtual ara::core::Future<OutputReadSwitchReg> ReadSwitchReg(const uint8_t input0, const uint16_t input1) = 0;
      virtual ara::core::Future<OutputWriteSwitchReg> WriteSwitchReg(const uint8_t input0, const uint16_t input1, const uint32_t input2) = 0;
      virtual ara::core::Future<OutputReadPhyReg> ReadPhyReg(const uint8_t input0, const uint8_t input1, const uint16_t input2) = 0;
      virtual ara::core::Future<OutputWritePhyReg> WritePhyReg(const uint8_t input0, const uint8_t input1, const uint16_t input2, const uint32_t input3) = 0;
      virtual ara::core::Future<OutputReadPortFramLoseRate> ReadPortFramLoseRate(const vector_uint8_t input0) = 0;
      virtual ara::core::Future<OutputEthWildcardCmd> EthWildcardCmd(const string input0) = 0;
      virtual void SwitchFwUpdate(const string input0) = 0;
      virtual ara::core::Future<OutputGetSwitchFwUpdateState> GetSwitchFwUpdateState(void) = 0;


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
