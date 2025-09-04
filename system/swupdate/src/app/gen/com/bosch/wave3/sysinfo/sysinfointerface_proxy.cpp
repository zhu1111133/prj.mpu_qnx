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
 * \\file   sysinfointerface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for SysInfoInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/sysinfo/sysinfointerface_factory.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_serializer.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_mapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_e2econfig.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2smapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2sserializer.h"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo 
{
namespace proxy
{

SysInfoInterfaceProxy::SysInfoInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetSparePartNumber_sparePartNumber(std::make_unique<sysinfointerface_SD::Serializer_SetSparePartNumber_sparePartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetSparePartNumber_sparePartNumber), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetSoftwarePartNumber_softwarePartNumber(std::make_unique<sysinfointerface_SD::Serializer_SetSoftwarePartNumber_softwarePartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetSoftwarePartNumber_softwarePartNumber), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetEcuSerialNumber_ecuSerialNumber(std::make_unique<sysinfointerface_SD::Serializer_SetEcuSerialNumber_ecuSerialNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetEcuSerialNumber_ecuSerialNumber), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetVinDataIdentifier_vinDataIdentifier(std::make_unique<sysinfointerface_SD::Serializer_SetVinDataIdentifier_vinDataIdentifier>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetVinDataIdentifier_vinDataIdentifier), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetProductPartNumber_productPartNumber(std::make_unique<sysinfointerface_SD::Serializer_SetProductPartNumber_productPartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetProductPartNumber_productPartNumber), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetProductSerialNumber_productSerialNumber(std::make_unique<sysinfointerface_SD::Serializer_SetProductSerialNumber_productSerialNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetProductSerialNumber_productSerialNumber), std::move( asc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_SetHardwareNumber_hardwareNumber(std::make_unique<sysinfointerface_SD::Serializer_SetHardwareNumber_hardwareNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_SetHardwareNumber_hardwareNumber), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, SysInfoInterfaceCfg,
        this->SysInfoEvent,
            "SysInfoEvent",
            ara::com::UniquePtr<::com::serializer::IDeserializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_SysInfoEvent>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(SysInfoInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "SysInfoEvent")),
        this->GetSysInfo,
            "GetSysInfo", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSysInfo>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetSparePartNumber,
            "GetSparePartNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSparePartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetSparePartNumber,
            "SetSparePartNumber", std::move(asc1p_SetSparePartNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSparePartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetSoftwarePartNumber,
            "GetSoftwarePartNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetSoftwarePartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetSoftwarePartNumber,
            "SetSoftwarePartNumber", std::move(asc1p_SetSoftwarePartNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetSoftwarePartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetEcuSerialNumber,
            "GetEcuSerialNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetEcuSerialNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetEcuSerialNumber,
            "SetEcuSerialNumber", std::move(asc1p_SetEcuSerialNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetEcuSerialNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetVinDataIdentifier,
            "GetVinDataIdentifier", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetVinDataIdentifier>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetVinDataIdentifier,
            "SetVinDataIdentifier", std::move(asc1p_SetVinDataIdentifier), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetVinDataIdentifier>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetProductPartNumber,
            "GetProductPartNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductPartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetProductPartNumber,
            "SetProductPartNumber", std::move(asc1p_SetProductPartNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductPartNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetProductSerialNumber,
            "GetProductSerialNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetProductSerialNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetProductSerialNumber,
            "SetProductSerialNumber", std::move(asc1p_SetProductSerialNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetProductSerialNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetHardwareNumber,
            "GetHardwareNumber", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetHardwareNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->SetHardwareNumber,
            "SetHardwareNumber", std::move(asc1p_SetHardwareNumber), SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_SetHardwareNumber>()),SysInfoInterfaceE2EConfig::getMethodChecker,
        this->GetUpdateInfo,
            "GetUpdateInfo", SysInfoInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Deserializer_Output_GetUpdateInfo>()),SysInfoInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->SysInfoEvent, this->GetSysInfo, this->GetSparePartNumber, this->SetSparePartNumber, this->GetSoftwarePartNumber, this->SetSoftwarePartNumber, this->GetEcuSerialNumber, this->SetEcuSerialNumber, this->GetVinDataIdentifier, this->SetVinDataIdentifier, this->GetProductPartNumber, this->SetProductPartNumber, this->GetProductSerialNumber, this->SetProductSerialNumber, this->GetHardwareNumber, this->SetHardwareNumber, this->GetUpdateInfo);
}

SysInfoInterfaceProxy::~SysInfoInterfaceProxy()
{
    BaseClass::deinit(this->SysInfoEvent, this->GetSysInfo, this->GetSparePartNumber, this->SetSparePartNumber, this->GetSoftwarePartNumber, this->SetSoftwarePartNumber, this->GetEcuSerialNumber, this->SetEcuSerialNumber, this->GetVinDataIdentifier, this->SetVinDataIdentifier, this->GetProductPartNumber, this->SetProductPartNumber, this->GetProductSerialNumber, this->SetProductSerialNumber, this->GetHardwareNumber, this->SetHardwareNumber, this->GetUpdateInfo);
}

ara::core::Result<ara::com::ServiceHandleContainer<SysInfoInterfaceProxy::HandleType>>
SysInfoInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().findService(instance, SysInfoInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<SysInfoInterfaceProxy::HandleType>>
SysInfoInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    SysInfoInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, SysInfoInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> SysInfoInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::IPC);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, SysInfoInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> SysInfoInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    SysInfoInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, SysInfoInterfaceCfg);
}

} // namespace proxy
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
