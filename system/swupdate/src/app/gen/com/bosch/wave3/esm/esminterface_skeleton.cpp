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
 * \\file   esminterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EsmInterface
 *
 */
#include "com/bosch/wave3/esm/esminterface_factory.h"
#include "com/bosch/wave3/esm/esminterface_skeleton.h"
#include "com/bosch/wave3/esm/esminterface_mapping.h"
#include "com/bosch/wave3/esm/esminterface_serializer.h"
#include "com/bosch/wave3/esm/esminterface_e2econfig.h"
#include "com/bosch/wave3/esm/esminterface_s2smapping.h"
#include "com/bosch/wave3/esm/esminterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
using Logger = ::com::utils::Logger;

namespace bosch 
{
using Logger = ::com::utils::Logger;

namespace wave3 
{
using Logger = ::com::utils::Logger;

namespace esm 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    EsmInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void EsmInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (EsmInterfaceCfg.getIpcProvidedServiceInstance() == nullptr)
    {
       Logger::GetInstance().LogError()
            << "Failed to get configuration when initializing skeleton with instance ID "
            << static_cast<uint32_t>(instanceIdContainer_[0])
            << ".";
        ara::com::ComErrorDomain ComErr;
        ComErr.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
    }
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent)
    {
        std::string processName = ::pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
        for (auto itr = instanceIdContainer_.begin(); itr != instanceIdContainer_.end(); ++itr)
        {
            if (EsmInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
            {
                ara::com::ComErrorDomain ComErr;
                ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
            }
        }
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
    // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortLinkStatus_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortLinkStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortLinkStatus_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortCurSqiValue_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortCurSqiValue_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortCurSqiValue_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortMinSqiValue_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortMinSqiValue_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortMinSqiValue_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortPolarityStatus_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortPolarityStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortPolarityStatus_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortMode
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortMode_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortMode_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortMode
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_SetPortMode_portNo(std::make_unique<esminterface_SD::Deserializer_SetPortMode_portNo>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_PortMode>> dp_SetPortMode_mode(std::make_unique<esminterface_SD::Deserializer_SetPortMode_mode>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>> adc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>>(std::move(dp_SetPortMode_mode), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>> adc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::move(dp_SetPortMode_portNo), std::move( adc1p_SetPortMode)));
    // (de-)serializers and carriers for EsmInterface GetPortSpeed
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortSpeed_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortSpeed_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortSpeed_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortSpeed
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_SetPortSpeed_portNo(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_portNo>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_PortSpeed>> dp_SetPortSpeed_speed(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_speed>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>> adc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>>(std::move(dp_SetPortSpeed_speed), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>> adc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::move(dp_SetPortSpeed_portNo), std::move( adc1p_SetPortSpeed)));
    // (de-)serializers and carriers for EsmInterface GetPortTestMode
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortTestMode_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortTestMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortTestMode_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortTestMode
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_SetPortTestMode_portNo(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_portNo>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_SetPortTestMode_mode(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_mode>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_SetPortTestMode_mode), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::move(dp_SetPortTestMode_portNo), std::move( adc1p_SetPortTestMode)));
    // (de-)serializers and carriers for EsmInterface GetPortLineStatus
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortLineStatus_portNo(std::make_unique<esminterface_SD::Deserializer_GetPortLineStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortLineStatus_portNo), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_GetPortDropPktNum_port(std::make_unique<esminterface_SD::Deserializer_GetPortDropPktNum_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_GetPortDropPktNum_port), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface EnableTcpdump
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_EnableTcpdump_dumpPort(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_dumpPort>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_EnableTcpdump_time(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_time>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::move(dp_EnableTcpdump_time), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::move(dp_EnableTcpdump_dumpPort), std::move( adc1p_EnableTcpdump)));
    // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_EnableSwitchPortMirror_dstPort(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_dstPort>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_EnableSwitchPortMirror_srcPortMask(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_srcPortMask>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_EnableSwitchPortMirror_time(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_time>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::move(dp_EnableSwitchPortMirror_time), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>> adc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>>(std::move(dp_EnableSwitchPortMirror_srcPortMask), std::move( adc1p_EnableSwitchPortMirror)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>> adc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::move(dp_EnableSwitchPortMirror_dstPort), std::move( adc2p_EnableSwitchPortMirror)));
    // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_GetPortMibStatistics_port(std::make_unique<esminterface_SD::Deserializer_GetPortMibStatistics_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::move(dp_GetPortMibStatistics_port), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface ReadSwitchReg
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_ReadSwitchReg_port(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_port>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_ReadSwitchReg_regAddr(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::move(dp_ReadSwitchReg_regAddr), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::move(dp_ReadSwitchReg_port), std::move( adc1p_ReadSwitchReg)));
    // (de-)serializers and carriers for EsmInterface WriteSwitchReg
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_WriteSwitchReg_port(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_port>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_WriteSwitchReg_regAddr(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint32_t>> dp_WriteSwitchReg_regVal(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regVal>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::move(dp_WriteSwitchReg_regVal), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::move(dp_WriteSwitchReg_regAddr), std::move( adc1p_WriteSwitchReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::move(dp_WriteSwitchReg_port), std::move( adc2p_WriteSwitchReg)));
    // (de-)serializers and carriers for EsmInterface ReadPhyReg
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_ReadPhyReg_port(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_port>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_ReadPhyReg_devAddr(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_devAddr>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_ReadPhyReg_regAddr(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::move(dp_ReadPhyReg_regAddr), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::move(dp_ReadPhyReg_devAddr), std::move( adc1p_ReadPhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>> adc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::move(dp_ReadPhyReg_port), std::move( adc2p_ReadPhyReg)));
    // (de-)serializers and carriers for EsmInterface WritePhyReg
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_WritePhyReg_port(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_port>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint8_t>> dp_WritePhyReg_devAddr(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_devAddr>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint16_t>> dp_WritePhyReg_regAddr(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<uint32_t>> dp_WritePhyReg_regVal(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regVal>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::move(dp_WritePhyReg_regVal), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::move(dp_WritePhyReg_regAddr), std::move( adc1p_WritePhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::move(dp_WritePhyReg_devAddr), std::move( adc2p_WritePhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> adc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::move(dp_WritePhyReg_port), std::move( adc3p_WritePhyReg)));
    // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<vector_uint8_t>> dp_ReadPortFramLoseRate_port(std::make_unique<esminterface_SD::Deserializer_ReadPortFramLoseRate_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::move(dp_ReadPortFramLoseRate_port), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface EthWildcardCmd
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_EthWildcardCmd_reqCmd(std::make_unique<esminterface_SD::Deserializer_EthWildcardCmd_reqCmd>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_EthWildcardCmd_reqCmd), std::move( adc0up)));
    // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SwitchFwUpdate_FwFileName(std::make_unique<esminterface_SD::Deserializer_SwitchFwUpdate_FwFileName>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SwitchFwUpdate_FwFileName), std::move( adc0up)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, EsmInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(EsmInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(EsmInterfaceCfg,
        this->executerInstanceGetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Serializer_Output_GetEsmSwitchFwVersion>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchEfuseStatus>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortLinkStatus,
            "GetPortLinkStatus",
            methodQueue_,
            std::move(adc1p_GetPortLinkStatus),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLinkStatus>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortCurSqiValue,
            "GetPortCurSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortCurSqiValue),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortCurSqiValue>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortMinSqiValue,
            "GetPortMinSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortMinSqiValue),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMinSqiValue>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortPolarityStatus,
            "GetPortPolarityStatus",
            methodQueue_,
            std::move(adc1p_GetPortPolarityStatus),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortPolarityStatus>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortMode,
            "GetPortMode",
            methodQueue_,
            std::move(adc1p_GetPortMode),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMode>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetPortMode,
            "SetPortMode",
            methodQueue_,
            std::move(adc2p_SetPortMode),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortMode>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortSpeed,
            "GetPortSpeed",
            methodQueue_,
            std::move(adc1p_GetPortSpeed),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortSpeed>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetPortSpeed,
            "SetPortSpeed",
            methodQueue_,
            std::move(adc2p_SetPortSpeed),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortSpeed>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortTestMode,
            "GetPortTestMode",
            methodQueue_,
            std::move(adc1p_GetPortTestMode),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortTestMode>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetPortTestMode,
            "SetPortTestMode",
            methodQueue_,
            std::move(adc2p_SetPortTestMode),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortTestMode>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortLineStatus,
            "GetPortLineStatus",
            methodQueue_,
            std::move(adc1p_GetPortLineStatus),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLineStatus>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortDropPktNum,
            "GetPortDropPktNum",
            methodQueue_,
            std::move(adc1p_GetPortDropPktNum),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortDropPktNum>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceEnableTcpdump,
            "EnableTcpdump",
            methodQueue_,
            std::move(adc2p_EnableTcpdump),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Serializer_Output_EnableTcpdump>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceDisableTcpDump,
            "DisableTcpDump",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Serializer_Output_DisableTcpDump>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceEnableSwitchPortMirror,
            "EnableSwitchPortMirror",
            methodQueue_,
            std::move(adc3p_EnableSwitchPortMirror),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_EnableSwitchPortMirror>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceDisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_DisableSwitchPortMirror>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetPortMibStatistics,
            "GetPortMibStatistics",
            methodQueue_,
            std::move(adc1p_GetPortMibStatistics),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMibStatistics>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSwitchATU,
            "GetSwitchATU",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchATU>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Serializer_Output_GetMgbe0_0WorkState>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceReadSwitchReg,
            "ReadSwitchReg",
            methodQueue_,
            std::move(adc2p_ReadSwitchReg),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadSwitchReg>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceWriteSwitchReg,
            "WriteSwitchReg",
            methodQueue_,
            std::move(adc3p_WriteSwitchReg),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_WriteSwitchReg>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceReadPhyReg,
            "ReadPhyReg",
            methodQueue_,
            std::move(adc3p_ReadPhyReg),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPhyReg>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceWritePhyReg,
            "WritePhyReg",
            methodQueue_,
            std::move(adc4p_WritePhyReg),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_WritePhyReg>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceReadPortFramLoseRate,
            "ReadPortFramLoseRate",
            methodQueue_,
            std::move(adc1p_ReadPortFramLoseRate),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPortFramLoseRate>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceEthWildcardCmd,
            "EthWildcardCmd",
            methodQueue_,
            std::move(adc1p_EthWildcardCmd),
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Serializer_Output_EthWildcardCmd>()),
            EsmInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSwitchFwUpdate,
            "SwitchFwUpdate",
            methodQueue_,
            std::move(adc1p_SwitchFwUpdate),
            EsmInterfaceE2EConfig::getMethodChecker,
        this->executerInstanceGetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            methodQueue_,
            EsmInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchFwUpdateState>()),
            EsmInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceGetEsmSwitchFwVersion.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetEsmSwitchFwVersion, this ));
    executerInstanceGetSwitchEfuseStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchEfuseStatus, this ));
    executerInstanceGetPortLinkStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortLinkStatus, this, std::placeholders::_1  ));
    executerInstanceGetPortCurSqiValue.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortCurSqiValue, this, std::placeholders::_1  ));
    executerInstanceGetPortMinSqiValue.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMinSqiValue, this, std::placeholders::_1  ));
    executerInstanceGetPortPolarityStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortPolarityStatus, this, std::placeholders::_1  ));
    executerInstanceGetPortMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMode, this, std::placeholders::_1  ));
    executerInstanceSetPortMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortMode, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetPortSpeed.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortSpeed, this, std::placeholders::_1  ));
    executerInstanceSetPortSpeed.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortSpeed, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetPortTestMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortTestMode, this, std::placeholders::_1  ));
    executerInstanceSetPortTestMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortTestMode, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetPortLineStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortLineStatus, this, std::placeholders::_1  ));
    executerInstanceGetPortDropPktNum.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortDropPktNum, this, std::placeholders::_1  ));
    executerInstanceEnableTcpdump.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EnableTcpdump, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceDisableTcpDump.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::DisableTcpDump, this ));
    executerInstanceEnableSwitchPortMirror.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EnableSwitchPortMirror, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3  ));
    executerInstanceDisableSwitchPortMirror.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::DisableSwitchPortMirror, this ));
    executerInstanceGetPortMibStatistics.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMibStatistics, this, std::placeholders::_1  ));
    executerInstanceGetSwitchATU.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchATU, this ));
    executerInstanceGetMgbe0_0WorkState.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetMgbe0_0WorkState, this ));
    executerInstanceReadSwitchReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadSwitchReg, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceWriteSwitchReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::WriteSwitchReg, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3  ));
    executerInstanceReadPhyReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadPhyReg, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3  ));
    executerInstanceWritePhyReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::WritePhyReg, this, std::placeholders::_1 , std::placeholders::_2 , std::placeholders::_3 , std::placeholders::_4  ));
    executerInstanceReadPortFramLoseRate.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadPortFramLoseRate, this, std::placeholders::_1  ));
    executerInstanceEthWildcardCmd.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EthWildcardCmd, this, std::placeholders::_1  ));
    executerInstanceSwitchFwUpdate.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SwitchFwUpdate, this, std::placeholders::_1  ));
    executerInstanceGetSwitchFwUpdateState.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchFwUpdateState, this ));

    // Initialize all components
    BaseClass::init(this->executerInstanceGetEsmSwitchFwVersion, this->executerInstanceGetSwitchEfuseStatus, this->executerInstanceGetPortLinkStatus, this->executerInstanceGetPortCurSqiValue, this->executerInstanceGetPortMinSqiValue, this->executerInstanceGetPortPolarityStatus, this->executerInstanceGetPortMode, this->executerInstanceSetPortMode, this->executerInstanceGetPortSpeed, this->executerInstanceSetPortSpeed, this->executerInstanceGetPortTestMode, this->executerInstanceSetPortTestMode, this->executerInstanceGetPortLineStatus, this->executerInstanceGetPortDropPktNum, this->executerInstanceEnableTcpdump, this->executerInstanceDisableTcpDump, this->executerInstanceEnableSwitchPortMirror, this->executerInstanceDisableSwitchPortMirror, this->executerInstanceGetPortMibStatistics, this->executerInstanceGetSwitchATU, this->executerInstanceGetMgbe0_0WorkState, this->executerInstanceReadSwitchReg, this->executerInstanceWriteSwitchReg, this->executerInstanceReadPhyReg, this->executerInstanceWritePhyReg, this->executerInstanceReadPortFramLoseRate, this->executerInstanceEthWildcardCmd, this->executerInstanceSwitchFwUpdate, this->executerInstanceGetSwitchFwUpdateState);
}

EsmInterfaceSkeleton::~EsmInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), EsmInterfaceCfg);

    BaseClass::deinit(this->executerInstanceGetEsmSwitchFwVersion, this->executerInstanceGetSwitchEfuseStatus, this->executerInstanceGetPortLinkStatus, this->executerInstanceGetPortCurSqiValue, this->executerInstanceGetPortMinSqiValue, this->executerInstanceGetPortPolarityStatus, this->executerInstanceGetPortMode, this->executerInstanceSetPortMode, this->executerInstanceGetPortSpeed, this->executerInstanceSetPortSpeed, this->executerInstanceGetPortTestMode, this->executerInstanceSetPortTestMode, this->executerInstanceGetPortLineStatus, this->executerInstanceGetPortDropPktNum, this->executerInstanceEnableTcpdump, this->executerInstanceDisableTcpDump, this->executerInstanceEnableSwitchPortMirror, this->executerInstanceDisableSwitchPortMirror, this->executerInstanceGetPortMibStatistics, this->executerInstanceGetSwitchATU, this->executerInstanceGetMgbe0_0WorkState, this->executerInstanceReadSwitchReg, this->executerInstanceWriteSwitchReg, this->executerInstanceReadPhyReg, this->executerInstanceWritePhyReg, this->executerInstanceReadPortFramLoseRate, this->executerInstanceEthWildcardCmd, this->executerInstanceSwitchFwUpdate, this->executerInstanceGetSwitchFwUpdateState);
}

ara::core::Result<void> EsmInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->executerInstanceGetEsmSwitchFwVersion, this->executerInstanceGetSwitchEfuseStatus, this->executerInstanceGetPortLinkStatus, this->executerInstanceGetPortCurSqiValue, this->executerInstanceGetPortMinSqiValue, this->executerInstanceGetPortPolarityStatus, this->executerInstanceGetPortMode, this->executerInstanceSetPortMode, this->executerInstanceGetPortSpeed, this->executerInstanceSetPortSpeed, this->executerInstanceGetPortTestMode, this->executerInstanceSetPortTestMode, this->executerInstanceGetPortLineStatus, this->executerInstanceGetPortDropPktNum, this->executerInstanceEnableTcpdump, this->executerInstanceDisableTcpDump, this->executerInstanceEnableSwitchPortMirror, this->executerInstanceDisableSwitchPortMirror, this->executerInstanceGetPortMibStatistics, this->executerInstanceGetSwitchATU, this->executerInstanceGetMgbe0_0WorkState, this->executerInstanceReadSwitchReg, this->executerInstanceWriteSwitchReg, this->executerInstanceReadPhyReg, this->executerInstanceWritePhyReg, this->executerInstanceReadPortFramLoseRate, this->executerInstanceEthWildcardCmd, this->executerInstanceSwitchFwUpdate, this->executerInstanceGetSwitchFwUpdateState);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), EsmInterfaceCfg);

    return ara::core::Result<void>{};
}

void EsmInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), EsmInterfaceCfg);

    BaseClass::stopOffer(this->executerInstanceGetEsmSwitchFwVersion, this->executerInstanceGetSwitchEfuseStatus, this->executerInstanceGetPortLinkStatus, this->executerInstanceGetPortCurSqiValue, this->executerInstanceGetPortMinSqiValue, this->executerInstanceGetPortPolarityStatus, this->executerInstanceGetPortMode, this->executerInstanceSetPortMode, this->executerInstanceGetPortSpeed, this->executerInstanceSetPortSpeed, this->executerInstanceGetPortTestMode, this->executerInstanceSetPortTestMode, this->executerInstanceGetPortLineStatus, this->executerInstanceGetPortDropPktNum, this->executerInstanceEnableTcpdump, this->executerInstanceDisableTcpDump, this->executerInstanceEnableSwitchPortMirror, this->executerInstanceDisableSwitchPortMirror, this->executerInstanceGetPortMibStatistics, this->executerInstanceGetSwitchATU, this->executerInstanceGetMgbe0_0WorkState, this->executerInstanceReadSwitchReg, this->executerInstanceWriteSwitchReg, this->executerInstanceReadPhyReg, this->executerInstanceWritePhyReg, this->executerInstanceReadPortFramLoseRate, this->executerInstanceEthWildcardCmd, this->executerInstanceSwitchFwUpdate, this->executerInstanceGetSwitchFwUpdateState);
}

} // namespace skeleton
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
