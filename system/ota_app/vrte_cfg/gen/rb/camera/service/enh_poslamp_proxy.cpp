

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
 * \\file   enh_poslamp_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Enh_PosLamp
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "rb/camera/service/enh_poslamp_proxy.h"
#include "rb/camera/service/enh_poslamp_serializer.h"
#include "rb/camera/service/enh_poslamp_mapping.h"
#include "rb/camera/service/enh_poslamp_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetEnh_PosLampRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Enh_PosLamp_RequiredImplicitServiceInstances
    {
        &(GetEnh_PosLampServiceIntfCfg()),
        0U
    };
    return Enh_PosLamp_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode RR_Req_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode get_PosLampSts_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode setPosLampEnable_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getPosLampEnableStatus_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode getPosLampFaults_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Enh_PosLampProxy::Enh_PosLampProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_PosLampRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->EventNtf_PosLampSt,
          "EventNtf_PosLampSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNtf_PosLampSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNtf_PosLampSt));
      factory.createObject(this->EventNotifyPosLampEnableStatus,
          "EventNotifyPosLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
      factory.createObject(this->EventNotifyPosLampFaults,
          "EventNotifyPosLampFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampFaults));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_PosLampSts,
            "get_PosLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_get_PosLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_PosLampSts_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>> asc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_setPosLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPosLampEnable,
            "setPosLampEnable", 
            std::move(asc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_setPosLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPosLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getPosLampEnableStatus,
            "getPosLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->getPosLampFaults,
            "getPosLampFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampFaults_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->EventNtf_PosLampSt,
          "EventNtf_PosLampSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNtf_PosLampSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNtf_PosLampSt));
      factory.createObject(this->EventNotifyPosLampEnableStatus,
          "EventNotifyPosLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
      factory.createObject(this->EventNotifyPosLampFaults,
          "EventNotifyPosLampFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampFaults));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_PosLampSts,
            "get_PosLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_get_PosLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_PosLampSts_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>> asc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_setPosLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPosLampEnable,
            "setPosLampEnable", 
            std::move(asc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_setPosLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPosLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getPosLampEnableStatus,
            "getPosLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->getPosLampFaults,
            "getPosLampFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampFaults_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = enh_poslamp_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->EventNtf_PosLampSt,
          "EventNtf_PosLampSt",
          ara::com::UniquePtr<::com::serializer::IDeserializer<SwitchSts_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNtf_PosLampSt>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNtf_PosLampSt));
      factory.createObject(this->EventNotifyPosLampEnableStatus,
          "EventNotifyPosLampEnableStatus",
          ara::com::UniquePtr<::com::serializer::IDeserializer<PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampEnableStatus>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PosLampEnableStatus>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampEnableStatus));
      factory.createObject(this->EventNotifyPosLampFaults,
          "EventNotifyPosLampFaults",
          ara::com::UniquePtr<::com::serializer::IDeserializer<LightFaults_E>>(std::make_unique<enh_poslamp_SD::Deserializer_EventNotifyPosLampFaults>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(::com::InstanceId)>(getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampFaults));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Enh_PosLamp RR_Req
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>> asc1p_RR_Req(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampReq_S>>(std::make_unique<enh_poslamp_SD::Serializer_RR_Req_param>(settings), std::move(asc0up)));
        factory.createObject(this->RR_Req,
            "RR_Req", 
            std::move(asc1p_RR_Req),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRR_Req>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_RR_Req>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RR_Req_ResolveErrorCode),
            false);
        factory.createObject(this->get_PosLampSts,
            "get_PosLampSts",
            ara::com::UniquePtr<::com::serializer::IDeserializer<Outputget_PosLampSts>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_get_PosLampSts>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(get_PosLampSts_ResolveErrorCode));
        // (de-)serializers and carriers for Enh_PosLamp setPosLampEnable
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>> asc1p_setPosLampEnable(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Serializer_setPosLampEnable_param>(settings), std::move(asc0up)));
        factory.createObject(this->setPosLampEnable,
            "setPosLampEnable", 
            std::move(asc1p_setPosLampEnable),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputsetPosLampEnable>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_setPosLampEnable>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(setPosLampEnable_ResolveErrorCode),
            false);
        factory.createObject(this->getPosLampEnableStatus,
            "getPosLampEnableStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampEnableStatus>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampEnableStatus>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampEnableStatus_ResolveErrorCode));
        factory.createObject(this->getPosLampFaults,
            "getPosLampFaults",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputgetPosLampFaults>>(std::make_unique<enh_poslamp_SD::Deserializer_Output_getPosLampFaults>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(getPosLampFaults_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->EventNtf_PosLampSt);
    BaseClass::initComponent(this->EventNotifyPosLampEnableStatus);
    BaseClass::initComponent(this->EventNotifyPosLampFaults);
    BaseClass::initComponent(this->RR_Req);
    BaseClass::initComponent(this->get_PosLampSts);
    BaseClass::initComponent(this->setPosLampEnable);
    BaseClass::initComponent(this->getPosLampEnableStatus);
    BaseClass::initComponent(this->getPosLampFaults);
}

Enh_PosLampProxy::~Enh_PosLampProxy()
{
    BaseClass::deinitComponent(this->EventNtf_PosLampSt);
    BaseClass::deinitComponent(this->EventNotifyPosLampEnableStatus);
    BaseClass::deinitComponent(this->EventNotifyPosLampFaults);
    BaseClass::deinitComponent(this->RR_Req);
    BaseClass::deinitComponent(this->get_PosLampSts);
    BaseClass::deinitComponent(this->setPosLampEnable);
    BaseClass::deinitComponent(this->getPosLampEnableStatus);
    BaseClass::deinitComponent(this->getPosLampFaults);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Enh_PosLampProxy::HandleType>>
Enh_PosLampProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_PosLampRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Enh_PosLampProxy::HandleType>>
Enh_PosLampProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "rb.camera.service.Enh_PosLamp");
}

ara::core::Result<ara::com::FindServiceHandle> Enh_PosLampProxy::StartFindService(
    ara::com::FindServiceHandler<Enh_PosLampProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetEnh_PosLampRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Enh_PosLampProxy::StartFindService(
    ara::com::FindServiceHandler<Enh_PosLampProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "rb.camera.service.Enh_PosLamp");
}

} // namespace proxy
} // namespace service
} // namespace camera
} // namespace rb
