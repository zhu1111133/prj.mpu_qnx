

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
 * \\file   pdcameraitf_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for PdCameraItf
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/pdcamera/pdcameraitf_proxy.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_serializer.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_mapping.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace pdcamera 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetPdCameraItfRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance PdCameraItf_RequiredImplicitServiceInstances
    {
        &(GetPdCameraItfServiceIntfCfg()),
        0U
    };
    return PdCameraItf_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode DumpCameraYuv_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DeleteCameraYuv_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode QueryDumpResult_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode QueryPocStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode QueryGPIOStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
PdCameraItfProxy::PdCameraItfProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPdCameraItfRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::ipcSettings;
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
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Serializer_DeleteCameraYuv_path>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv", 
            std::move(asc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_QueryDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->QueryDumpResult,
            "QueryDumpResult", 
            std::move(asc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryDumpResult_ResolveErrorCode),
            false);
        factory.createObject(this->QueryPocStatus,
            "QueryPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryPocStatus_ResolveErrorCode));
        factory.createObject(this->QueryGPIOStatus,
            "QueryGPIOStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryGPIOStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryGPIOStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Serializer_DeleteCameraYuv_path>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv", 
            std::move(asc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_QueryDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->QueryDumpResult,
            "QueryDumpResult", 
            std::move(asc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryDumpResult_ResolveErrorCode),
            false);
        factory.createObject(this->QueryPocStatus,
            "QueryPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryPocStatus_ResolveErrorCode));
        factory.createObject(this->QueryGPIOStatus,
            "QueryGPIOStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryGPIOStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryGPIOStatus_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_DumpCameraYuv_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->DumpCameraYuv,
            "DumpCameraYuv", 
            std::move(asc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DumpCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DumpCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Serializer_DeleteCameraYuv_path>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteCameraYuv,
            "DeleteCameraYuv", 
            std::move(asc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_DeleteCameraYuv>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteCameraYuv_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>> asc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Serializer_QueryDumpResult_camera_id>(settings), std::move(asc0up)));
        factory.createObject(this->QueryDumpResult,
            "QueryDumpResult", 
            std::move(asc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryDumpResult>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryDumpResult_ResolveErrorCode),
            false);
        factory.createObject(this->QueryPocStatus,
            "QueryPocStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryPocStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryPocStatus_ResolveErrorCode));
        factory.createObject(this->QueryGPIOStatus,
            "QueryGPIOStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Deserializer_Output_QueryGPIOStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(QueryGPIOStatus_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->DumpCameraYuv);
    BaseClass::initComponent(this->DeleteCameraYuv);
    BaseClass::initComponent(this->QueryDumpResult);
    BaseClass::initComponent(this->QueryPocStatus);
    BaseClass::initComponent(this->QueryGPIOStatus);
}

PdCameraItfProxy::~PdCameraItfProxy()
{
    BaseClass::deinitComponent(this->DumpCameraYuv);
    BaseClass::deinitComponent(this->DeleteCameraYuv);
    BaseClass::deinitComponent(this->QueryDumpResult);
    BaseClass::deinitComponent(this->QueryPocStatus);
    BaseClass::deinitComponent(this->QueryGPIOStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<PdCameraItfProxy::HandleType>>
PdCameraItfProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPdCameraItfRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<PdCameraItfProxy::HandleType>>
PdCameraItfProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.pdcamera.PdCameraItf");
}

ara::core::Result<ara::com::FindServiceHandle> PdCameraItfProxy::StartFindService(
    ara::com::FindServiceHandler<PdCameraItfProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPdCameraItfRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> PdCameraItfProxy::StartFindService(
    ara::com::FindServiceHandler<PdCameraItfProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.pdcamera.PdCameraItf");
}

} // namespace proxy
} // namespace pdcamera
} // namespace wave3
} // namespace bosch
} // namespace com
