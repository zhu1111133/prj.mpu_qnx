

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
 * \\file   gnssdiaginfo_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for GnssDiagInfo
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/gnss/gnssdiaginfo_proxy.h"
#include "com/bosch/gnss/gnssdiaginfo_serializer.h"
#include "com/bosch/gnss/gnssdiaginfo_mapping.h"
#include "com/bosch/gnss/gnssdiaginfo_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace gnss 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetGnssDiagInfoRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance GnssDiagInfo_RequiredImplicitServiceInstances
    {
        &(GetGnssDiagInfoServiceIntfCfg()),
        0U
    };
    return GnssDiagInfo_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getGnssInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getINSInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getImuInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getImubiasInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getImuCorrectionInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getImuRbvCalibInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getGnssLBandInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode getGnssMEDataInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
GnssDiagInfoProxy::GnssDiagInfoProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetGnssDiagInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = gnssdiaginfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getGnssInfo,
            "getGnssInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssInfo_ResolveErrorCode));
        factory.createObject(this->getINSInfo,
            "getINSInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetINSInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getINSInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getINSInfo_ResolveErrorCode));
        factory.createObject(this->getImuInfo,
            "getImuInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuInfo_ResolveErrorCode));
        factory.createObject(this->getImubiasInfo,
            "getImubiasInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImubiasInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImubiasInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImubiasInfo_ResolveErrorCode));
        factory.createObject(this->getImuCorrectionInfo,
            "getImuCorrectionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuCorrectionInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuCorrectionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuCorrectionInfo_ResolveErrorCode));
        factory.createObject(this->getImuRbvCalibInfo,
            "getImuRbvCalibInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuRbvCalibInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuRbvCalibInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuRbvCalibInfo_ResolveErrorCode));
        factory.createObject(this->getGnssLBandInfo,
            "getGnssLBandInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssLBandInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssLBandInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssLBandInfo_ResolveErrorCode));
        factory.createObject(this->getGnssMEDataInfo,
            "getGnssMEDataInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssMEDataInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssMEDataInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssMEDataInfo_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = gnssdiaginfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getGnssInfo,
            "getGnssInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssInfo_ResolveErrorCode));
        factory.createObject(this->getINSInfo,
            "getINSInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetINSInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getINSInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getINSInfo_ResolveErrorCode));
        factory.createObject(this->getImuInfo,
            "getImuInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuInfo_ResolveErrorCode));
        factory.createObject(this->getImubiasInfo,
            "getImubiasInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImubiasInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImubiasInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImubiasInfo_ResolveErrorCode));
        factory.createObject(this->getImuCorrectionInfo,
            "getImuCorrectionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuCorrectionInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuCorrectionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuCorrectionInfo_ResolveErrorCode));
        factory.createObject(this->getImuRbvCalibInfo,
            "getImuRbvCalibInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuRbvCalibInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuRbvCalibInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuRbvCalibInfo_ResolveErrorCode));
        factory.createObject(this->getGnssLBandInfo,
            "getGnssLBandInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssLBandInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssLBandInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssLBandInfo_ResolveErrorCode));
        factory.createObject(this->getGnssMEDataInfo,
            "getGnssMEDataInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssMEDataInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssMEDataInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssMEDataInfo_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = gnssdiaginfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->getGnssInfo,
            "getGnssInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssInfo_ResolveErrorCode));
        factory.createObject(this->getINSInfo,
            "getINSInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetINSInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getINSInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getINSInfo_ResolveErrorCode));
        factory.createObject(this->getImuInfo,
            "getImuInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuInfo_ResolveErrorCode));
        factory.createObject(this->getImubiasInfo,
            "getImubiasInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImubiasInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImubiasInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImubiasInfo_ResolveErrorCode));
        factory.createObject(this->getImuCorrectionInfo,
            "getImuCorrectionInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuCorrectionInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuCorrectionInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuCorrectionInfo_ResolveErrorCode));
        factory.createObject(this->getImuRbvCalibInfo,
            "getImuRbvCalibInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetImuRbvCalibInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getImuRbvCalibInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getImuRbvCalibInfo_ResolveErrorCode));
        factory.createObject(this->getGnssLBandInfo,
            "getGnssLBandInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssLBandInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssLBandInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssLBandInfo_ResolveErrorCode));
        factory.createObject(this->getGnssMEDataInfo,
            "getGnssMEDataInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetGnssMEDataInfo>>(std::make_unique<gnssdiaginfo_SD::Deserializer_Output_getGnssMEDataInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getGnssMEDataInfo_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->getGnssInfo);
    BaseClass::initComponent(this->getINSInfo);
    BaseClass::initComponent(this->getImuInfo);
    BaseClass::initComponent(this->getImubiasInfo);
    BaseClass::initComponent(this->getImuCorrectionInfo);
    BaseClass::initComponent(this->getImuRbvCalibInfo);
    BaseClass::initComponent(this->getGnssLBandInfo);
    BaseClass::initComponent(this->getGnssMEDataInfo);
}

GnssDiagInfoProxy::~GnssDiagInfoProxy()
{
    BaseClass::deinitComponent(this->getGnssInfo);
    BaseClass::deinitComponent(this->getINSInfo);
    BaseClass::deinitComponent(this->getImuInfo);
    BaseClass::deinitComponent(this->getImubiasInfo);
    BaseClass::deinitComponent(this->getImuCorrectionInfo);
    BaseClass::deinitComponent(this->getImuRbvCalibInfo);
    BaseClass::deinitComponent(this->getGnssLBandInfo);
    BaseClass::deinitComponent(this->getGnssMEDataInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<GnssDiagInfoProxy::HandleType>>
GnssDiagInfoProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetGnssDiagInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<GnssDiagInfoProxy::HandleType>>
GnssDiagInfoProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.gnss.GnssDiagInfo");
}

ara::core::Result<ara::com::FindServiceHandle> GnssDiagInfoProxy::StartFindService(
    ara::com::FindServiceHandler<GnssDiagInfoProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetGnssDiagInfoRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> GnssDiagInfoProxy::StartFindService(
    ara::com::FindServiceHandler<GnssDiagInfoProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.gnss.GnssDiagInfo");
}

} // namespace proxy
} // namespace gnss
} // namespace bosch
} // namespace com
