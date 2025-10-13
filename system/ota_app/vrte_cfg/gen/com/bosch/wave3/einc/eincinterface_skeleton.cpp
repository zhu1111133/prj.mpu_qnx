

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
 * \\file   eincinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EincInterface
 *
 */
#include "com/bosch/wave3/einc/eincinterface_skeleton.h"
#include "com/bosch/wave3/einc/eincinterface_mapping.h"
#include "com/bosch/wave3/einc/eincinterface_serializer.h"
#include "com/bosch/wave3/einc/eincinterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace einc 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetEincInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance EincInterface_ProvidedImplicitServiceInstances
    {
        &(GetEincInterfaceServiceIntfCfg()),
        0U
    };
    return EincInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for MethodSendIncDataAsync
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_MethodSendIncDataAsync(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for MethodSendIncDataSync
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_MethodSendIncDataSync(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}


EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EincInterfaceSkeleton::EincInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void EincInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEincInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for EincInterface Skeleton not configured."}
            .c_str()
        );
    }

    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    auto result{::com::sd::Runtime::GetInstance().registerSkeleton(providedInstance_)};
    if (!result.HasValue())
    {
      auto error{result.Error()};
      Logger::GetInstance().LogError() << "Error during Skeleton registration: " << error.Message();
      // keyword-check-suppress
      error.ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(providedInstance_.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = eincinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventIncData, 
                "EventIncData", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncData>>(std::make_unique<eincinterface_SD::Serializer_EventIncData>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncData>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncData));
        factory.createObject(this->EventIncStatus, 
                "EventIncStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatus>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatus>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatus));
        factory.createObject(this->EventIncStatusMasterMcuInd, 
                "EventIncStatusMasterMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusMasterMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusMasterMcuInd));
        factory.createObject(this->EventIncStatusSlaveMcuInd, 
                "EventIncStatusSlaveMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusSlaveMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusSlaveMcuInd));
        factory.createObject(this->EventCyclicMsgTimeoutInd, 
                "EventCyclicMsgTimeoutInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Serializer_EventCyclicMsgTimeoutInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventCyclicMsgTimeoutInd));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataAsync>> nps_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_id>(settings), std::move(adc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_channel>(settings), std::move(adc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_dest>(settings), std::move(adc3p_MethodSendIncDataAsync)));
        factory.createObject(this->executerInstanceMethodSendIncDataAsync,
            "MethodSendIncDataAsync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataAsync),
            std::move(nps_Output_MethodSendIncDataAsync),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataAsync));
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_id>(settings), std::move(adc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_channel>(settings), std::move(adc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_dest>(settings), std::move(adc3p_MethodSendIncDataSync)));
        factory.createObject(this->executerInstanceMethodSendIncDataSync,
            "MethodSendIncDataSync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Serializer_Output_MethodSendIncDataSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataSync));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = eincinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventIncData, 
                "EventIncData", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncData>>(std::make_unique<eincinterface_SD::Serializer_EventIncData>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncData>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncData));
        factory.createObject(this->EventIncStatus, 
                "EventIncStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatus>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatus>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatus));
        factory.createObject(this->EventIncStatusMasterMcuInd, 
                "EventIncStatusMasterMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusMasterMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusMasterMcuInd));
        factory.createObject(this->EventIncStatusSlaveMcuInd, 
                "EventIncStatusSlaveMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusSlaveMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusSlaveMcuInd));
        factory.createObject(this->EventCyclicMsgTimeoutInd, 
                "EventCyclicMsgTimeoutInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Serializer_EventCyclicMsgTimeoutInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventCyclicMsgTimeoutInd));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataAsync>> nps_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_id>(settings), std::move(adc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_channel>(settings), std::move(adc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_dest>(settings), std::move(adc3p_MethodSendIncDataAsync)));
        factory.createObject(this->executerInstanceMethodSendIncDataAsync,
            "MethodSendIncDataAsync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataAsync),
            std::move(nps_Output_MethodSendIncDataAsync),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataAsync));
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_id>(settings), std::move(adc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_channel>(settings), std::move(adc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_dest>(settings), std::move(adc3p_MethodSendIncDataSync)));
        factory.createObject(this->executerInstanceMethodSendIncDataSync,
            "MethodSendIncDataSync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Serializer_Output_MethodSendIncDataSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataSync));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = eincinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventIncData, 
                "EventIncData", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncData>>(std::make_unique<eincinterface_SD::Serializer_EventIncData>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncData>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncData));
        factory.createObject(this->EventIncStatus, 
                "EventIncStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatus>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatus>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatus));
        factory.createObject(this->EventIncStatusMasterMcuInd, 
                "EventIncStatusMasterMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusMasterMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusMasterMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusMasterMcuInd));
        factory.createObject(this->EventIncStatusSlaveMcuInd, 
                "EventIncStatusSlaveMcuInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<IncStatusSlaveMcuInd>>(std::make_unique<eincinterface_SD::Serializer_EventIncStatusSlaveMcuInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventIncStatusSlaveMcuInd));
        factory.createObject(this->EventCyclicMsgTimeoutInd, 
                "EventCyclicMsgTimeoutInd", 
                ara::com::UniquePtr<::com::serializer::ISerializer<CyclicMsgTimeoutInd>>(std::make_unique<eincinterface_SD::Serializer_EventCyclicMsgTimeoutInd>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>>(::com::InstanceId)>(getS2SEventSerializer_EincInterface_EventCyclicMsgTimeoutInd));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataAsync>> nps_Output_MethodSendIncDataAsync(nullptr);
        // (de-)serializers and carriers for EincInterface MethodSendIncDataAsync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_msg_id>(settings), std::move(adc1p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_channel>(settings), std::move(adc2p_MethodSendIncDataAsync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataAsync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataAsync_dest>(settings), std::move(adc3p_MethodSendIncDataAsync)));
        factory.createObject(this->executerInstanceMethodSendIncDataAsync,
            "MethodSendIncDataAsync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataAsync),
            std::move(nps_Output_MethodSendIncDataAsync),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataAsync));
        // (de-)serializers and carriers for EincInterface MethodSendIncDataSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>> adc2p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_msg_id>(settings), std::move(adc1p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>> adc3p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_channel>(settings), std::move(adc2p_MethodSendIncDataSync)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>> adc4p_MethodSendIncDataSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, string, uint8_t, vector_uint8_t>>(std::make_unique<eincinterface_SD::Deserializer_MethodSendIncDataSync_dest>(settings), std::move(adc3p_MethodSendIncDataSync)));
        factory.createObject(this->executerInstanceMethodSendIncDataSync,
            "MethodSendIncDataSync",
            methodQueue_,
            std::move(adc4p_MethodSendIncDataSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputMethodSendIncDataSync>>(std::make_unique<eincinterface_SD::Serializer_Output_MethodSendIncDataSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_MethodSendIncDataSync));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceMethodSendIncDataAsync.RegisterProcessingFunction(std::bind(&EincInterfaceSkeleton::MethodSendIncDataAsync, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));
    executerInstanceMethodSendIncDataSync.RegisterProcessingFunction(std::bind(&EincInterfaceSkeleton::MethodSendIncDataSync, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));

    // Initialize all components
    BaseClass::initComponent(this->EventIncData);
    BaseClass::initComponent(this->EventIncStatus);
    BaseClass::initComponent(this->EventIncStatusMasterMcuInd);
    BaseClass::initComponent(this->EventIncStatusSlaveMcuInd);
    BaseClass::initComponent(this->EventCyclicMsgTimeoutInd);
    BaseClass::initComponent(this->executerInstanceMethodSendIncDataAsync);
    BaseClass::initComponent(this->executerInstanceMethodSendIncDataSync);
}

EincInterfaceSkeleton::~EincInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventIncData);
    BaseClass::deinitComponent(this->EventIncStatus);
    BaseClass::deinitComponent(this->EventIncStatusMasterMcuInd);
    BaseClass::deinitComponent(this->EventIncStatusSlaveMcuInd);
    BaseClass::deinitComponent(this->EventCyclicMsgTimeoutInd);
    BaseClass::deinitComponent(this->executerInstanceMethodSendIncDataAsync);
    BaseClass::deinitComponent(this->executerInstanceMethodSendIncDataSync);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> EincInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventIncData)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventIncStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventIncStatusMasterMcuInd)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventIncStatusSlaveMcuInd)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventCyclicMsgTimeoutInd)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceMethodSendIncDataAsync)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceMethodSendIncDataSync)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void EincInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventIncData);
    BaseClass::stopOfferComponent(this->EventIncStatus);
    BaseClass::stopOfferComponent(this->EventIncStatusMasterMcuInd);
    BaseClass::stopOfferComponent(this->EventIncStatusSlaveMcuInd);
    BaseClass::stopOfferComponent(this->EventCyclicMsgTimeoutInd);
    BaseClass::stopOfferComponent(this->executerInstanceMethodSendIncDataAsync);
    BaseClass::stopOfferComponent(this->executerInstanceMethodSendIncDataSync);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
