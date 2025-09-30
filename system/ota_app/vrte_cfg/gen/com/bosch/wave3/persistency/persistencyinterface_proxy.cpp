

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
 * \\file   persistencyinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for PersistencyInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/persistency/persistencyinterface_proxy.h"
#include "com/bosch/wave3/persistency/persistencyinterface_serializer.h"
#include "com/bosch/wave3/persistency/persistencyinterface_mapping.h"
#include "com/bosch/wave3/persistency/persistencyinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace persistency 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetPersistencyInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance PersistencyInterface_RequiredImplicitServiceInstances
    {
        &(GetPersistencyInterfaceServiceIntfCfg()),
        0U
    };
    return PersistencyInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode persistencyOperation_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode psisSetVal_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode psisGetVal_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode psisSetByteArray_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode psisGetByteArray_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
PersistencyInterfaceProxy::PersistencyInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPersistencyInterfaceRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::ipcSettings;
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
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_persistencyOperation_req>(settings), std::move(asc0up)));
        factory.createObject(this->persistencyOperation,
            "persistencyOperation", 
            std::move(asc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_persistencyOperation>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(persistencyOperation_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, string>> asc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_key>(settings), std::move(asc1p_psisSetVal)));
        factory.createObject(this->psisSetVal,
            "psisSetVal", 
            std::move(asc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetVal_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetVal,
            "psisGetVal", 
            std::move(asc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>> asc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_key>(settings), std::move(asc1p_psisSetByteArray)));
        factory.createObject(this->psisSetByteArray,
            "psisSetByteArray", 
            std::move(asc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetByteArray_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetByteArray_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetByteArray,
            "psisGetByteArray", 
            std::move(asc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetByteArray_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_persistencyOperation_req>(settings), std::move(asc0up)));
        factory.createObject(this->persistencyOperation,
            "persistencyOperation", 
            std::move(asc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_persistencyOperation>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(persistencyOperation_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, string>> asc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_key>(settings), std::move(asc1p_psisSetVal)));
        factory.createObject(this->psisSetVal,
            "psisSetVal", 
            std::move(asc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetVal_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetVal,
            "psisGetVal", 
            std::move(asc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>> asc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_key>(settings), std::move(asc1p_psisSetByteArray)));
        factory.createObject(this->psisSetByteArray,
            "psisSetByteArray", 
            std::move(asc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetByteArray_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetByteArray_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetByteArray,
            "psisGetByteArray", 
            std::move(asc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetByteArray_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_persistencyOperation_req>(settings), std::move(asc0up)));
        factory.createObject(this->persistencyOperation,
            "persistencyOperation", 
            std::move(asc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_persistencyOperation>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(persistencyOperation_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, string>> asc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetVal_key>(settings), std::move(asc1p_psisSetVal)));
        factory.createObject(this->psisSetVal,
            "psisSetVal", 
            std::move(asc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetVal_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetVal,
            "psisGetVal", 
            std::move(asc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetVal>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetVal_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>> asc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_val>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>> asc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Serializer_psisSetByteArray_key>(settings), std::move(asc1p_psisSetByteArray)));
        factory.createObject(this->psisSetByteArray,
            "psisSetByteArray", 
            std::move(asc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisSetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisSetByteArray_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Serializer_psisGetByteArray_key>(settings), std::move(asc0up)));
        factory.createObject(this->psisGetByteArray,
            "psisGetByteArray", 
            std::move(asc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Deserializer_Output_psisGetByteArray>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(psisGetByteArray_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->persistencyOperation);
    BaseClass::initComponent(this->psisSetVal);
    BaseClass::initComponent(this->psisGetVal);
    BaseClass::initComponent(this->psisSetByteArray);
    BaseClass::initComponent(this->psisGetByteArray);
}

PersistencyInterfaceProxy::~PersistencyInterfaceProxy()
{
    BaseClass::deinitComponent(this->persistencyOperation);
    BaseClass::deinitComponent(this->psisSetVal);
    BaseClass::deinitComponent(this->psisGetVal);
    BaseClass::deinitComponent(this->psisSetByteArray);
    BaseClass::deinitComponent(this->psisGetByteArray);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<PersistencyInterfaceProxy::HandleType>>
PersistencyInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPersistencyInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<PersistencyInterfaceProxy::HandleType>>
PersistencyInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.persistency.PersistencyInterface");
}

ara::core::Result<ara::com::FindServiceHandle> PersistencyInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<PersistencyInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPersistencyInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> PersistencyInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<PersistencyInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.persistency.PersistencyInterface");
}

} // namespace proxy
} // namespace persistency
} // namespace wave3
} // namespace bosch
} // namespace com
