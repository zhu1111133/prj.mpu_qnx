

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
 * \\file   persistencyinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for PersistencyInterface
 *
 */
#include "com/bosch/wave3/persistency/persistencyinterface_skeleton.h"
#include "com/bosch/wave3/persistency/persistencyinterface_mapping.h"
#include "com/bosch/wave3/persistency/persistencyinterface_serializer.h"
#include "com/bosch/wave3/persistency/persistencyinterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace persistency 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetPersistencyInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance PersistencyInterface_ProvidedImplicitServiceInstances
    {
        &(GetPersistencyInterfaceServiceIntfCfg()),
        0U
    };
    return PersistencyInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for persistencyOperation
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_persistencyOperation(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for psisSetVal
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_psisSetVal(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for psisGetVal
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_psisGetVal(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for psisSetByteArray
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_psisSetByteArray(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for psisGetByteArray
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_psisGetByteArray(ara::core::ErrorCode code){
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


PersistencyInterfaceSkeleton::PersistencyInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

PersistencyInterfaceSkeleton::PersistencyInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

PersistencyInterfaceSkeleton::PersistencyInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void PersistencyInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetPersistencyInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for PersistencyInterface Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_persistencyOperation_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepersistencyOperation,
            "persistencyOperation",
            methodQueue_,
            std::move(adc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Serializer_Output_persistencyOperation>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_persistencyOperation));
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, string>> adc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_key>(settings), std::move(adc1p_psisSetVal)));
        factory.createObject(this->executerInstancepsisSetVal,
            "psisSetVal",
            methodQueue_,
            std::move(adc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetVal));
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetVal_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetVal,
            "psisGetVal",
            methodQueue_,
            std::move(adc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetVal));
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>> adc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_key>(settings), std::move(adc1p_psisSetByteArray)));
        factory.createObject(this->executerInstancepsisSetByteArray,
            "psisSetByteArray",
            methodQueue_,
            std::move(adc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetByteArray));
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetByteArray_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetByteArray,
            "psisGetByteArray",
            methodQueue_,
            std::move(adc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetByteArray));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_persistencyOperation_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepersistencyOperation,
            "persistencyOperation",
            methodQueue_,
            std::move(adc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Serializer_Output_persistencyOperation>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_persistencyOperation));
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, string>> adc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_key>(settings), std::move(adc1p_psisSetVal)));
        factory.createObject(this->executerInstancepsisSetVal,
            "psisSetVal",
            methodQueue_,
            std::move(adc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetVal));
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetVal_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetVal,
            "psisGetVal",
            methodQueue_,
            std::move(adc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetVal));
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>> adc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_key>(settings), std::move(adc1p_psisSetByteArray)));
        factory.createObject(this->executerInstancepsisSetByteArray,
            "psisSetByteArray",
            methodQueue_,
            std::move(adc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetByteArray));
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetByteArray_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetByteArray,
            "psisGetByteArray",
            methodQueue_,
            std::move(adc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetByteArray));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = persistencyinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PersistencyInterface persistencyOperation
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_persistencyOperation(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_persistencyOperation_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepersistencyOperation,
            "persistencyOperation",
            methodQueue_,
            std::move(adc1p_persistencyOperation),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpersistencyOperation>>(std::make_unique<persistencyinterface_SD::Serializer_Output_persistencyOperation>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_persistencyOperation));
        // (de-)serializers and carriers for PersistencyInterface psisSetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, string>> adc2p_psisSetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetVal_key>(settings), std::move(adc1p_psisSetVal)));
        factory.createObject(this->executerInstancepsisSetVal,
            "psisSetVal",
            methodQueue_,
            std::move(adc2p_psisSetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetVal));
        // (de-)serializers and carriers for PersistencyInterface psisGetVal
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetVal(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetVal_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetVal,
            "psisGetVal",
            methodQueue_,
            std::move(adc1p_psisGetVal),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetVal>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetVal>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetVal));
        // (de-)serializers and carriers for PersistencyInterface psisSetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_val>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>> adc2p_psisSetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, vector_uint8_t>>(std::make_unique<persistencyinterface_SD::Deserializer_psisSetByteArray_key>(settings), std::move(adc1p_psisSetByteArray)));
        factory.createObject(this->executerInstancepsisSetByteArray,
            "psisSetByteArray",
            methodQueue_,
            std::move(adc2p_psisSetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisSetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisSetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisSetByteArray));
        // (de-)serializers and carriers for PersistencyInterface psisGetByteArray
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_psisGetByteArray(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<persistencyinterface_SD::Deserializer_psisGetByteArray_key>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancepsisGetByteArray,
            "psisGetByteArray",
            methodQueue_,
            std::move(adc1p_psisGetByteArray),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputpsisGetByteArray>>(std::make_unique<persistencyinterface_SD::Serializer_Output_psisGetByteArray>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_psisGetByteArray));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancepersistencyOperation.RegisterProcessingFunction(std::bind(&PersistencyInterfaceSkeleton::persistencyOperation, this, std::placeholders::_1));
    executerInstancepsisSetVal.RegisterProcessingFunction(std::bind(&PersistencyInterfaceSkeleton::psisSetVal, this, std::placeholders::_1, std::placeholders::_2));
    executerInstancepsisGetVal.RegisterProcessingFunction(std::bind(&PersistencyInterfaceSkeleton::psisGetVal, this, std::placeholders::_1));
    executerInstancepsisSetByteArray.RegisterProcessingFunction(std::bind(&PersistencyInterfaceSkeleton::psisSetByteArray, this, std::placeholders::_1, std::placeholders::_2));
    executerInstancepsisGetByteArray.RegisterProcessingFunction(std::bind(&PersistencyInterfaceSkeleton::psisGetByteArray, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->executerInstancepersistencyOperation);
    BaseClass::initComponent(this->executerInstancepsisSetVal);
    BaseClass::initComponent(this->executerInstancepsisGetVal);
    BaseClass::initComponent(this->executerInstancepsisSetByteArray);
    BaseClass::initComponent(this->executerInstancepsisGetByteArray);
}

PersistencyInterfaceSkeleton::~PersistencyInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstancepersistencyOperation);
    BaseClass::deinitComponent(this->executerInstancepsisSetVal);
    BaseClass::deinitComponent(this->executerInstancepsisGetVal);
    BaseClass::deinitComponent(this->executerInstancepsisSetByteArray);
    BaseClass::deinitComponent(this->executerInstancepsisGetByteArray);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> PersistencyInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancepersistencyOperation)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancepsisSetVal)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancepsisGetVal)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancepsisSetByteArray)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancepsisGetByteArray)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void PersistencyInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstancepersistencyOperation);
    BaseClass::stopOfferComponent(this->executerInstancepsisSetVal);
    BaseClass::stopOfferComponent(this->executerInstancepsisGetVal);
    BaseClass::stopOfferComponent(this->executerInstancepsisSetByteArray);
    BaseClass::stopOfferComponent(this->executerInstancepsisGetByteArray);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace persistency
} // namespace wave3
} // namespace bosch
} // namespace com
