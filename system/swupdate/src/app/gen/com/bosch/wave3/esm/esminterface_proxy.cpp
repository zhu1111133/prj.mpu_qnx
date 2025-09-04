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
 * \\file   esminterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for EsmInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/esm/esminterface_factory.h"
#include "com/bosch/wave3/esm/esminterface_proxy.h"
#include "com/bosch/wave3/esm/esminterface_serializer.h"
#include "com/bosch/wave3/esm/esminterface_mapping.h"
#include "com/bosch/wave3/esm/esminterface_e2econfig.h"
#include "com/bosch/wave3/esm/esminterface_s2smapping.h"
#include "com/bosch/wave3/esm/esminterface_s2sserializer.h"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace esm 
{
namespace proxy
{

EsmInterfaceProxy::EsmInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortLinkStatus_portNo(std::make_unique<esminterface_SD::Serializer_GetPortLinkStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortLinkStatus_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortCurSqiValue_portNo(std::make_unique<esminterface_SD::Serializer_GetPortCurSqiValue_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortCurSqiValue_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortMinSqiValue_portNo(std::make_unique<esminterface_SD::Serializer_GetPortMinSqiValue_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortMinSqiValue_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortPolarityStatus_portNo(std::make_unique<esminterface_SD::Serializer_GetPortPolarityStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortPolarityStatus_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortMode
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortMode_portNo(std::make_unique<esminterface_SD::Serializer_GetPortMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortMode_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortMode
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_SetPortMode_portNo(std::make_unique<esminterface_SD::Serializer_SetPortMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_PortMode>> sp_SetPortMode_mode(std::make_unique<esminterface_SD::Serializer_SetPortMode_mode>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>> asc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortMode>>(std::move(sp_SetPortMode_mode), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>> asc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::move(sp_SetPortMode_portNo), std::move( asc1p_SetPortMode)));
    // (de-)serializers and carriers for EsmInterface GetPortSpeed
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortSpeed_portNo(std::make_unique<esminterface_SD::Serializer_GetPortSpeed_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortSpeed_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortSpeed
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_SetPortSpeed_portNo(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_portNo>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_PortSpeed>> sp_SetPortSpeed_speed(std::make_unique<esminterface_SD::Serializer_SetPortSpeed_speed>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>> asc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_PortSpeed>>(std::move(sp_SetPortSpeed_speed), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>> asc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::move(sp_SetPortSpeed_portNo), std::move( asc1p_SetPortSpeed)));
    // (de-)serializers and carriers for EsmInterface GetPortTestMode
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortTestMode_portNo(std::make_unique<esminterface_SD::Serializer_GetPortTestMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortTestMode_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface SetPortTestMode
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_SetPortTestMode_portNo(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_portNo>());
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_SetPortTestMode_mode(std::make_unique<esminterface_SD::Serializer_SetPortTestMode_mode>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_SetPortTestMode_mode), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>> asc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::move(sp_SetPortTestMode_portNo), std::move( asc1p_SetPortTestMode)));
    // (de-)serializers and carriers for EsmInterface GetPortLineStatus
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortLineStatus_portNo(std::make_unique<esminterface_SD::Serializer_GetPortLineStatus_portNo>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortLineStatus_portNo), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_GetPortDropPktNum_port(std::make_unique<esminterface_SD::Serializer_GetPortDropPktNum_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_GetPortDropPktNum_port), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface EnableTcpdump
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_EnableTcpdump_dumpPort(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_dumpPort>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_EnableTcpdump_time(std::make_unique<esminterface_SD::Serializer_EnableTcpdump_time>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::move(sp_EnableTcpdump_time), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::move(sp_EnableTcpdump_dumpPort), std::move( asc1p_EnableTcpdump)));
    // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_EnableSwitchPortMirror_dstPort(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_dstPort>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_EnableSwitchPortMirror_srcPortMask(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_srcPortMask>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_EnableSwitchPortMirror_time(std::make_unique<esminterface_SD::Serializer_EnableSwitchPortMirror_time>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::move(sp_EnableSwitchPortMirror_time), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>> asc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint16_t>>(std::move(sp_EnableSwitchPortMirror_srcPortMask), std::move( asc1p_EnableSwitchPortMirror)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>> asc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::move(sp_EnableSwitchPortMirror_dstPort), std::move( asc2p_EnableSwitchPortMirror)));
    // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_GetPortMibStatistics_port(std::make_unique<esminterface_SD::Serializer_GetPortMibStatistics_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>> asc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint8_t>>(std::move(sp_GetPortMibStatistics_port), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface ReadSwitchReg
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_ReadSwitchReg_port(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_port>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_ReadSwitchReg_regAddr(std::make_unique<esminterface_SD::Serializer_ReadSwitchReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::move(sp_ReadSwitchReg_regAddr), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::move(sp_ReadSwitchReg_port), std::move( asc1p_ReadSwitchReg)));
    // (de-)serializers and carriers for EsmInterface WriteSwitchReg
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_WriteSwitchReg_port(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_port>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_WriteSwitchReg_regAddr(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint32_t>> sp_WriteSwitchReg_regVal(std::make_unique<esminterface_SD::Serializer_WriteSwitchReg_regVal>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::move(sp_WriteSwitchReg_regVal), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::move(sp_WriteSwitchReg_regAddr), std::move( asc1p_WriteSwitchReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::move(sp_WriteSwitchReg_port), std::move( asc2p_WriteSwitchReg)));
    // (de-)serializers and carriers for EsmInterface ReadPhyReg
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_ReadPhyReg_port(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_port>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_ReadPhyReg_devAddr(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_devAddr>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_ReadPhyReg_regAddr(std::make_unique<esminterface_SD::Serializer_ReadPhyReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::move(sp_ReadPhyReg_regAddr), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>> asc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, uint16_t>>(std::move(sp_ReadPhyReg_devAddr), std::move( asc1p_ReadPhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>> asc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::move(sp_ReadPhyReg_port), std::move( asc2p_ReadPhyReg)));
    // (de-)serializers and carriers for EsmInterface WritePhyReg
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_WritePhyReg_port(std::make_unique<esminterface_SD::Serializer_WritePhyReg_port>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>> sp_WritePhyReg_devAddr(std::make_unique<esminterface_SD::Serializer_WritePhyReg_devAddr>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint16_t>> sp_WritePhyReg_regAddr(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regAddr>());
    ara::com::UniquePtr<::com::serializer::ISerializer<uint32_t>> sp_WritePhyReg_regVal(std::make_unique<esminterface_SD::Serializer_WritePhyReg_regVal>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>> asc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint32_t>>(std::move(sp_WritePhyReg_regVal), std::move( asc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>> asc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, uint32_t>>(std::move(sp_WritePhyReg_regAddr), std::move( asc1p_WritePhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>> asc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::move(sp_WritePhyReg_devAddr), std::move( asc2p_WritePhyReg)));
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> asc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentSerializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::move(sp_WritePhyReg_port), std::move( asc3p_WritePhyReg)));
    // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<vector_uint8_t>> sp_ReadPortFramLoseRate_port(std::make_unique<esminterface_SD::Serializer_ReadPortFramLoseRate_port>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::move(sp_ReadPortFramLoseRate_port), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface EthWildcardCmd
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_EthWildcardCmd_reqCmd(std::make_unique<esminterface_SD::Serializer_EthWildcardCmd_reqCmd>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_EthWildcardCmd_reqCmd), std::move( asc0up)));
    // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SwitchFwUpdate_FwFileName(std::make_unique<esminterface_SD::Serializer_SwitchFwUpdate_FwFileName>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SwitchFwUpdate_FwFileName), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, EsmInterfaceCfg,
        this->GetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Deserializer_Output_GetEsmSwitchFwVersion>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetSwitchEfuseStatus,
            "GetSwitchEfuseStatus", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchEfuseStatus>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortLinkStatus,
            "GetPortLinkStatus", std::move(asc1p_GetPortLinkStatus), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLinkStatus>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortCurSqiValue,
            "GetPortCurSqiValue", std::move(asc1p_GetPortCurSqiValue), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortCurSqiValue>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortMinSqiValue,
            "GetPortMinSqiValue", std::move(asc1p_GetPortMinSqiValue), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMinSqiValue>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortPolarityStatus,
            "GetPortPolarityStatus", std::move(asc1p_GetPortPolarityStatus), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortPolarityStatus>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortMode,
            "GetPortMode", std::move(asc1p_GetPortMode), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMode>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->SetPortMode,
            "SetPortMode", std::move(asc2p_SetPortMode), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortMode>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortSpeed,
            "GetPortSpeed", std::move(asc1p_GetPortSpeed), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortSpeed>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->SetPortSpeed,
            "SetPortSpeed", std::move(asc2p_SetPortSpeed), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortSpeed>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortTestMode,
            "GetPortTestMode", std::move(asc1p_GetPortTestMode), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortTestMode>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->SetPortTestMode,
            "SetPortTestMode", std::move(asc2p_SetPortTestMode), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Deserializer_Output_SetPortTestMode>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortLineStatus,
            "GetPortLineStatus", std::move(asc1p_GetPortLineStatus), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortLineStatus>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortDropPktNum,
            "GetPortDropPktNum", std::move(asc1p_GetPortDropPktNum), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortDropPktNum>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->EnableTcpdump,
            "EnableTcpdump", std::move(asc2p_EnableTcpdump), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableTcpdump>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->DisableTcpDump,
            "DisableTcpDump", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableTcpDump>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->EnableSwitchPortMirror,
            "EnableSwitchPortMirror", std::move(asc3p_EnableSwitchPortMirror), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_EnableSwitchPortMirror>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->DisableSwitchPortMirror,
            "DisableSwitchPortMirror", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Deserializer_Output_DisableSwitchPortMirror>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetPortMibStatistics,
            "GetPortMibStatistics", std::move(asc1p_GetPortMibStatistics), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Deserializer_Output_GetPortMibStatistics>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetSwitchATU,
            "GetSwitchATU", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchATU>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->GetMgbe0_0WorkState,
            "GetMgbe0_0WorkState", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetMgbe0_0WorkState>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->ReadSwitchReg,
            "ReadSwitchReg", std::move(asc2p_ReadSwitchReg), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadSwitchReg>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->WriteSwitchReg,
            "WriteSwitchReg", std::move(asc3p_WriteSwitchReg), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WriteSwitchReg>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->ReadPhyReg,
            "ReadPhyReg", std::move(asc3p_ReadPhyReg), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPhyReg>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->WritePhyReg,
            "WritePhyReg", std::move(asc4p_WritePhyReg), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Deserializer_Output_WritePhyReg>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->ReadPortFramLoseRate,
            "ReadPortFramLoseRate", std::move(asc1p_ReadPortFramLoseRate), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Deserializer_Output_ReadPortFramLoseRate>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->EthWildcardCmd,
            "EthWildcardCmd", std::move(asc1p_EthWildcardCmd), EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Deserializer_Output_EthWildcardCmd>()),EsmInterfaceE2EConfig::getMethodChecker,
        this->SwitchFwUpdate,
            "SwitchFwUpdate", std::move(asc1p_SwitchFwUpdate), EsmInterfaceE2EConfig::getMethodProtector,
        this->GetSwitchFwUpdateState,
            "GetSwitchFwUpdateState", EsmInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Deserializer_Output_GetSwitchFwUpdateState>()),EsmInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->GetEsmSwitchFwVersion, this->GetSwitchEfuseStatus, this->GetPortLinkStatus, this->GetPortCurSqiValue, this->GetPortMinSqiValue, this->GetPortPolarityStatus, this->GetPortMode, this->SetPortMode, this->GetPortSpeed, this->SetPortSpeed, this->GetPortTestMode, this->SetPortTestMode, this->GetPortLineStatus, this->GetPortDropPktNum, this->EnableTcpdump, this->DisableTcpDump, this->EnableSwitchPortMirror, this->DisableSwitchPortMirror, this->GetPortMibStatistics, this->GetSwitchATU, this->GetMgbe0_0WorkState, this->ReadSwitchReg, this->WriteSwitchReg, this->ReadPhyReg, this->WritePhyReg, this->ReadPortFramLoseRate, this->EthWildcardCmd, this->SwitchFwUpdate, this->GetSwitchFwUpdateState);
}

EsmInterfaceProxy::~EsmInterfaceProxy()
{
    BaseClass::deinit(this->GetEsmSwitchFwVersion, this->GetSwitchEfuseStatus, this->GetPortLinkStatus, this->GetPortCurSqiValue, this->GetPortMinSqiValue, this->GetPortPolarityStatus, this->GetPortMode, this->SetPortMode, this->GetPortSpeed, this->SetPortSpeed, this->GetPortTestMode, this->SetPortTestMode, this->GetPortLineStatus, this->GetPortDropPktNum, this->EnableTcpdump, this->DisableTcpDump, this->EnableSwitchPortMirror, this->DisableSwitchPortMirror, this->GetPortMibStatistics, this->GetSwitchATU, this->GetMgbe0_0WorkState, this->ReadSwitchReg, this->WriteSwitchReg, this->ReadPhyReg, this->WritePhyReg, this->ReadPortFramLoseRate, this->EthWildcardCmd, this->SwitchFwUpdate, this->GetSwitchFwUpdateState);
}

ara::core::Result<ara::com::ServiceHandleContainer<EsmInterfaceProxy::HandleType>>
EsmInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, EsmInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<EsmInterfaceProxy::HandleType>>
EsmInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    EsmInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, EsmInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> EsmInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, EsmInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> EsmInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<EsmInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    EsmInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, EsmInterfaceCfg);
}

} // namespace proxy
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
