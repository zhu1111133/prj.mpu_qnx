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
 * \\file   sysinfointerface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for SysInfoInterface
 *
 */
#include "com/bosch/wave3/sysinfo/sysinfointerface_factory.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_skeleton.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_mapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_serializer.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_e2econfig.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2smapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2sserializer.h"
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

namespace sysinfo 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    SysInfoInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void SysInfoInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (SysInfoInterfaceCfg.getIpcProvidedServiceInstance() == nullptr)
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
            if (SysInfoInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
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
    // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetSparePartNumber_sparePartNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetSparePartNumber_sparePartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetSparePartNumber_sparePartNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetSoftwarePartNumber_softwarePartNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetSoftwarePartNumber_softwarePartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetSoftwarePartNumber_softwarePartNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetEcuSerialNumber_ecuSerialNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetEcuSerialNumber_ecuSerialNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetEcuSerialNumber_ecuSerialNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetVinDataIdentifier_vinDataIdentifier(std::make_unique<sysinfointerface_SD::Deserializer_SetVinDataIdentifier_vinDataIdentifier>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetVinDataIdentifier_vinDataIdentifier), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetProductPartNumber_productPartNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetProductPartNumber_productPartNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetProductPartNumber_productPartNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetProductSerialNumber_productSerialNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetProductSerialNumber_productSerialNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetProductSerialNumber_productSerialNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetHardwareNumber_hardwareNumber(std::make_unique<sysinfointerface_SD::Deserializer_SetHardwareNumber_hardwareNumber>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_SetHardwareNumber_hardwareNumber), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface GetByDID
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_GetByDID_DID(std::make_unique<sysinfointerface_SD::Deserializer_GetByDID_DID>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_GetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_GetByDID_DID), std::move( adc0up)));
    // (de-)serializers and carriers for SysInfoInterface SetByDID
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_SetByDID_DID(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_DID>());
    ara::com::UniquePtr<::com::serializer::IDeserializer<UNION_Type>> dp_SetByDID_dataUnion(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_dataUnion>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>> adc1p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>>(std::move(dp_SetByDID_dataUnion), std::move( adc0up)));
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>> adc2p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>>(std::move(dp_SetByDID_DID), std::move( adc1p_SetByDID)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, SysInfoInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(SysInfoInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(SysInfoInterfaceCfg,
        this->SysInfoEvent,
            "SysInfoEvent",
            ara::com::UniquePtr<::com::serializer::ISerializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_SysInfoEvent>()),
            SysInfoInterfaceE2EConfig::getProtector,
        this->executerInstanceGetSysInfo,
            "GetSysInfo",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSysInfo>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSparePartNumber,
            "GetSparePartNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSparePartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetSparePartNumber,
            "SetSparePartNumber",
            methodQueue_,
            std::move(adc1p_SetSparePartNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSparePartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSoftwarePartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetSoftwarePartNumber,
            "SetSoftwarePartNumber",
            methodQueue_,
            std::move(adc1p_SetSoftwarePartNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSoftwarePartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetEcuSerialNumber,
            "GetEcuSerialNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetEcuSerialNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetEcuSerialNumber,
            "SetEcuSerialNumber",
            methodQueue_,
            std::move(adc1p_SetEcuSerialNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetEcuSerialNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetVinDataIdentifier,
            "GetVinDataIdentifier",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetVinDataIdentifier>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetVinDataIdentifier,
            "SetVinDataIdentifier",
            methodQueue_,
            std::move(adc1p_SetVinDataIdentifier),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetVinDataIdentifier>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetProductPartNumber,
            "GetProductPartNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductPartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetProductPartNumber,
            "SetProductPartNumber",
            methodQueue_,
            std::move(adc1p_SetProductPartNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductPartNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetProductSerialNumber,
            "GetProductSerialNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductSerialNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetProductSerialNumber,
            "SetProductSerialNumber",
            methodQueue_,
            std::move(adc1p_SetProductSerialNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductSerialNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetHardwareNumber,
            "GetHardwareNumber",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetHardwareNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetHardwareNumber,
            "SetHardwareNumber",
            methodQueue_,
            std::move(adc1p_SetHardwareNumber),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetHardwareNumber>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetByDID,
            "GetByDID",
            methodQueue_,
            std::move(adc1p_GetByDID),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetByDID>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSetByDID,
            "SetByDID",
            methodQueue_,
            std::move(adc2p_SetByDID),
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetByDID>()),
            SysInfoInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceGetUpdateInfo,
            "GetUpdateInfo",
            methodQueue_,
            SysInfoInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetUpdateInfo>()),
            SysInfoInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceGetSysInfo.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSysInfo, this ));
    executerInstanceGetSparePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSparePartNumber, this ));
    executerInstanceSetSparePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetSparePartNumber, this, std::placeholders::_1  ));
    executerInstanceGetSoftwarePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSoftwarePartNumber, this ));
    executerInstanceSetSoftwarePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetSoftwarePartNumber, this, std::placeholders::_1  ));
    executerInstanceGetEcuSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetEcuSerialNumber, this ));
    executerInstanceSetEcuSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetEcuSerialNumber, this, std::placeholders::_1  ));
    executerInstanceGetVinDataIdentifier.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetVinDataIdentifier, this ));
    executerInstanceSetVinDataIdentifier.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetVinDataIdentifier, this, std::placeholders::_1  ));
    executerInstanceGetProductPartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetProductPartNumber, this ));
    executerInstanceSetProductPartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetProductPartNumber, this, std::placeholders::_1  ));
    executerInstanceGetProductSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetProductSerialNumber, this ));
    executerInstanceSetProductSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetProductSerialNumber, this, std::placeholders::_1  ));
    executerInstanceGetHardwareNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetHardwareNumber, this ));
    executerInstanceSetHardwareNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetHardwareNumber, this, std::placeholders::_1  ));
    executerInstanceGetByDID.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetByDID, this, std::placeholders::_1  ));
    executerInstanceSetByDID.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetByDID, this, std::placeholders::_1 , std::placeholders::_2  ));
    executerInstanceGetUpdateInfo.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetUpdateInfo, this ));

    // Initialize all components
    BaseClass::init(this->SysInfoEvent, this->executerInstanceGetSysInfo, this->executerInstanceGetSparePartNumber, this->executerInstanceSetSparePartNumber, this->executerInstanceGetSoftwarePartNumber, this->executerInstanceSetSoftwarePartNumber, this->executerInstanceGetEcuSerialNumber, this->executerInstanceSetEcuSerialNumber, this->executerInstanceGetVinDataIdentifier, this->executerInstanceSetVinDataIdentifier, this->executerInstanceGetProductPartNumber, this->executerInstanceSetProductPartNumber, this->executerInstanceGetProductSerialNumber, this->executerInstanceSetProductSerialNumber, this->executerInstanceGetHardwareNumber, this->executerInstanceSetHardwareNumber, this->executerInstanceGetByDID, this->executerInstanceSetByDID, this->executerInstanceGetUpdateInfo);
}

SysInfoInterfaceSkeleton::~SysInfoInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), SysInfoInterfaceCfg);

    BaseClass::deinit(this->SysInfoEvent, this->executerInstanceGetSysInfo, this->executerInstanceGetSparePartNumber, this->executerInstanceSetSparePartNumber, this->executerInstanceGetSoftwarePartNumber, this->executerInstanceSetSoftwarePartNumber, this->executerInstanceGetEcuSerialNumber, this->executerInstanceSetEcuSerialNumber, this->executerInstanceGetVinDataIdentifier, this->executerInstanceSetVinDataIdentifier, this->executerInstanceGetProductPartNumber, this->executerInstanceSetProductPartNumber, this->executerInstanceGetProductSerialNumber, this->executerInstanceSetProductSerialNumber, this->executerInstanceGetHardwareNumber, this->executerInstanceSetHardwareNumber, this->executerInstanceGetByDID, this->executerInstanceSetByDID, this->executerInstanceGetUpdateInfo);
}

ara::core::Result<void> SysInfoInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->SysInfoEvent, this->executerInstanceGetSysInfo, this->executerInstanceGetSparePartNumber, this->executerInstanceSetSparePartNumber, this->executerInstanceGetSoftwarePartNumber, this->executerInstanceSetSoftwarePartNumber, this->executerInstanceGetEcuSerialNumber, this->executerInstanceSetEcuSerialNumber, this->executerInstanceGetVinDataIdentifier, this->executerInstanceSetVinDataIdentifier, this->executerInstanceGetProductPartNumber, this->executerInstanceSetProductPartNumber, this->executerInstanceGetProductSerialNumber, this->executerInstanceSetProductSerialNumber, this->executerInstanceGetHardwareNumber, this->executerInstanceSetHardwareNumber, this->executerInstanceGetByDID, this->executerInstanceSetByDID, this->executerInstanceGetUpdateInfo);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), SysInfoInterfaceCfg);

    return ara::core::Result<void>{};
}

void SysInfoInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), SysInfoInterfaceCfg);

    BaseClass::stopOffer(this->SysInfoEvent, this->executerInstanceGetSysInfo, this->executerInstanceGetSparePartNumber, this->executerInstanceSetSparePartNumber, this->executerInstanceGetSoftwarePartNumber, this->executerInstanceSetSoftwarePartNumber, this->executerInstanceGetEcuSerialNumber, this->executerInstanceSetEcuSerialNumber, this->executerInstanceGetVinDataIdentifier, this->executerInstanceSetVinDataIdentifier, this->executerInstanceGetProductPartNumber, this->executerInstanceSetProductPartNumber, this->executerInstanceGetProductSerialNumber, this->executerInstanceSetProductSerialNumber, this->executerInstanceGetHardwareNumber, this->executerInstanceSetHardwareNumber, this->executerInstanceGetByDID, this->executerInstanceSetByDID, this->executerInstanceGetUpdateInfo);
}

} // namespace skeleton
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
