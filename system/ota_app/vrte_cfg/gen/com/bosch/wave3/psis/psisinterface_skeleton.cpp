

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
 * \\file   psisinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for PsisInterface
 *
 */
#include "com/bosch/wave3/psis/psisinterface_skeleton.h"
#include "com/bosch/wave3/psis/psisinterface_mapping.h"
#include "com/bosch/wave3/psis/psisinterface_serializer.h"
#include "com/bosch/wave3/psis/psisinterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace psis 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetPsisInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance PsisInterface_ProvidedImplicitServiceInstances
    {
        &(GetPsisInterfaceServiceIntfCfg()),
        0U
    };
    return PsisInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for PsisWriteKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisWriteKey(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisReadKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisReadKey(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisResetKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisResetKey(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisResetModule
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisResetModule(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisResetLevel
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisResetLevel(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisProgKey
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisProgKey(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisOpenFile
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisOpenFile(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisDeleteFile
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisDeleteFile(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisResetFile
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisResetFile(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileExists
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileExists(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisGetFilePosition
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisGetFilePosition(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisGetFileSize
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisGetFileSize(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileWriteText
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileWriteText(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileReadText
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileReadText(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileWriteBinary
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileWriteBinary(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileReadBinary
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileReadBinary(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PsisFileSync
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PsisFileSync(ara::core::ErrorCode code){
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


PsisInterfaceSkeleton::PsisInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

PsisInterfaceSkeleton::PsisInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

PsisInterfaceSkeleton::PsisInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void PsisInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetPsisInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for PsisInterface Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = psisinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->KeyUpdateEvent, 
                "KeyUpdateEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Serializer_KeyUpdateEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventSerializer_PsisInterface_KeyUpdateEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisWriteKey_key_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisWriteKey,
            "PsisWriteKey",
            methodQueue_,
            std::move(adc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisWriteKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisWriteKey));
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>> adc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisReadKey_key_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisReadKey,
            "PsisReadKey",
            methodQueue_,
            std::move(adc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisReadKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisReadKey));
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>> adc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetKey_key_reset_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetKey,
            "PsisResetKey",
            methodQueue_,
            std::move(adc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetKey));
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetModule_module_name>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetModule,
            "PsisResetModule",
            methodQueue_,
            std::move(adc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetModule>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetModule));
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>> adc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetLevel_reset_type>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetLevel,
            "PsisResetLevel",
            methodQueue_,
            std::move(adc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetLevel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetLevel));
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisProgKey_key_prog_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisProgKey,
            "PsisProgKey",
            methodQueue_,
            std::move(adc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisProgKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisProgKey));
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>> adc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisOpenFile_file_open_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisOpenFile,
            "PsisOpenFile",
            methodQueue_,
            std::move(adc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisOpenFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisOpenFile));
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisDeleteFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisDeleteFile,
            "PsisDeleteFile",
            methodQueue_,
            std::move(adc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisDeleteFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisDeleteFile));
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetFile,
            "PsisResetFile",
            methodQueue_,
            std::move(adc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetFile));
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileExists_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileExists,
            "PsisFileExists",
            methodQueue_,
            std::move(adc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileExists>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileExists));
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFilePosition_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFilePosition,
            "PsisGetFilePosition",
            methodQueue_,
            std::move(adc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFilePosition>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFilePosition));
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFileSize_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFileSize,
            "PsisGetFileSize",
            methodQueue_,
            std::move(adc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFileSize>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFileSize));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>> adc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteText,
            "PsisFileWriteText",
            methodQueue_,
            std::move(adc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteText));
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadText_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadText,
            "PsisFileReadText",
            methodQueue_,
            std::move(adc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadText));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>> adc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteBinary_file_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteBinary,
            "PsisFileWriteBinary",
            methodQueue_,
            std::move(adc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadBinary_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadBinary,
            "PsisFileReadBinary",
            methodQueue_,
            std::move(adc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileSync_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileSync,
            "PsisFileSync",
            methodQueue_,
            std::move(adc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileSync));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = psisinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->KeyUpdateEvent, 
                "KeyUpdateEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Serializer_KeyUpdateEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventSerializer_PsisInterface_KeyUpdateEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisWriteKey_key_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisWriteKey,
            "PsisWriteKey",
            methodQueue_,
            std::move(adc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisWriteKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisWriteKey));
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>> adc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisReadKey_key_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisReadKey,
            "PsisReadKey",
            methodQueue_,
            std::move(adc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisReadKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisReadKey));
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>> adc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetKey_key_reset_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetKey,
            "PsisResetKey",
            methodQueue_,
            std::move(adc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetKey));
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetModule_module_name>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetModule,
            "PsisResetModule",
            methodQueue_,
            std::move(adc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetModule>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetModule));
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>> adc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetLevel_reset_type>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetLevel,
            "PsisResetLevel",
            methodQueue_,
            std::move(adc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetLevel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetLevel));
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisProgKey_key_prog_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisProgKey,
            "PsisProgKey",
            methodQueue_,
            std::move(adc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisProgKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisProgKey));
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>> adc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisOpenFile_file_open_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisOpenFile,
            "PsisOpenFile",
            methodQueue_,
            std::move(adc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisOpenFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisOpenFile));
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisDeleteFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisDeleteFile,
            "PsisDeleteFile",
            methodQueue_,
            std::move(adc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisDeleteFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisDeleteFile));
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetFile,
            "PsisResetFile",
            methodQueue_,
            std::move(adc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetFile));
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileExists_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileExists,
            "PsisFileExists",
            methodQueue_,
            std::move(adc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileExists>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileExists));
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFilePosition_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFilePosition,
            "PsisGetFilePosition",
            methodQueue_,
            std::move(adc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFilePosition>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFilePosition));
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFileSize_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFileSize,
            "PsisGetFileSize",
            methodQueue_,
            std::move(adc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFileSize>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFileSize));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>> adc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteText,
            "PsisFileWriteText",
            methodQueue_,
            std::move(adc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteText));
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadText_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadText,
            "PsisFileReadText",
            methodQueue_,
            std::move(adc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadText));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>> adc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteBinary_file_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteBinary,
            "PsisFileWriteBinary",
            methodQueue_,
            std::move(adc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadBinary_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadBinary,
            "PsisFileReadBinary",
            methodQueue_,
            std::move(adc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileSync_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileSync,
            "PsisFileSync",
            methodQueue_,
            std::move(adc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileSync));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = psisinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->KeyUpdateEvent, 
                "KeyUpdateEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<PsisKeyUpdate>>(std::make_unique<psisinterface_SD::Serializer_KeyUpdateEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<PsisKeyUpdate>>(::com::InstanceId)>(getS2SEventSerializer_PsisInterface_KeyUpdateEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PsisInterface PsisWriteKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisWriteKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisWriteKey_key_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisWriteKey,
            "PsisWriteKey",
            methodQueue_,
            std::move(adc1p_PsisWriteKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisWriteKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisWriteKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisWriteKey));
        // (de-)serializers and carriers for PsisInterface PsisReadKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>> adc1p_PsisReadKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisReadKey_key_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisReadKey,
            "PsisReadKey",
            methodQueue_,
            std::move(adc1p_PsisReadKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisReadKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisReadKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisReadKey));
        // (de-)serializers and carriers for PsisInterface PsisResetKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>> adc1p_PsisResetKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyResetReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetKey_key_reset_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetKey,
            "PsisResetKey",
            methodQueue_,
            std::move(adc1p_PsisResetKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetKey));
        // (de-)serializers and carriers for PsisInterface PsisResetModule
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_PsisResetModule(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetModule_module_name>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetModule,
            "PsisResetModule",
            methodQueue_,
            std::move(adc1p_PsisResetModule),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetModule>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetModule>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetModule));
        // (de-)serializers and carriers for PsisInterface PsisResetLevel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>> adc1p_PsisResetLevel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisResetType>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetLevel_reset_type>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetLevel,
            "PsisResetLevel",
            methodQueue_,
            std::move(adc1p_PsisResetLevel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetLevel>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetLevel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetLevel));
        // (de-)serializers and carriers for PsisInterface PsisProgKey
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>> adc1p_PsisProgKey(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisKeyWriteReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisProgKey_key_prog_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisProgKey,
            "PsisProgKey",
            methodQueue_,
            std::move(adc1p_PsisProgKey),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisProgKey>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisProgKey>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisProgKey));
        // (de-)serializers and carriers for PsisInterface PsisOpenFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>> adc1p_PsisOpenFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileOpenReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisOpenFile_file_open_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisOpenFile,
            "PsisOpenFile",
            methodQueue_,
            std::move(adc1p_PsisOpenFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisOpenFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisOpenFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisOpenFile));
        // (de-)serializers and carriers for PsisInterface PsisDeleteFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisDeleteFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisDeleteFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisDeleteFile,
            "PsisDeleteFile",
            methodQueue_,
            std::move(adc1p_PsisDeleteFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisDeleteFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisDeleteFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisDeleteFile));
        // (de-)serializers and carriers for PsisInterface PsisResetFile
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisResetFile(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisResetFile_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisResetFile,
            "PsisResetFile",
            methodQueue_,
            std::move(adc1p_PsisResetFile),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisResetFile>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisResetFile>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisResetFile));
        // (de-)serializers and carriers for PsisInterface PsisFileExists
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileExists(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileExists_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileExists,
            "PsisFileExists",
            methodQueue_,
            std::move(adc1p_PsisFileExists),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileExists>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileExists>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileExists));
        // (de-)serializers and carriers for PsisInterface PsisGetFilePosition
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFilePosition(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFilePosition_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFilePosition,
            "PsisGetFilePosition",
            methodQueue_,
            std::move(adc1p_PsisGetFilePosition),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFilePosition>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFilePosition>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFilePosition));
        // (de-)serializers and carriers for PsisInterface PsisGetFileSize
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisGetFileSize(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisGetFileSize_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisGetFileSize,
            "PsisGetFileSize",
            methodQueue_,
            std::move(adc1p_PsisGetFileSize),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisGetFileSize>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisGetFileSize>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisGetFileSize));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>> adc1p_PsisFileWriteText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteTextReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteText_file_w_txt_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteText,
            "PsisFileWriteText",
            methodQueue_,
            std::move(adc1p_PsisFileWriteText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteText));
        // (de-)serializers and carriers for PsisInterface PsisFileReadText
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadText(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadText_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadText,
            "PsisFileReadText",
            methodQueue_,
            std::move(adc1p_PsisFileReadText),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadText>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadText>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadText));
        // (de-)serializers and carriers for PsisInterface PsisFileWriteBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>> adc1p_PsisFileWriteBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileWriteBinaryReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileWriteBinary_file_write_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileWriteBinary,
            "PsisFileWriteBinary",
            methodQueue_,
            std::move(adc1p_PsisFileWriteBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileWriteBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileWriteBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileWriteBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileReadBinary
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>> adc1p_PsisFileReadBinary(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileReadReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileReadBinary_file_read_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileReadBinary,
            "PsisFileReadBinary",
            methodQueue_,
            std::move(adc1p_PsisFileReadBinary),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileReadBinary>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileReadBinary>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileReadBinary));
        // (de-)serializers and carriers for PsisInterface PsisFileSync
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>> adc1p_PsisFileSync(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PsisFileCommonReq>>(std::make_unique<psisinterface_SD::Deserializer_PsisFileSync_common_req>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancePsisFileSync,
            "PsisFileSync",
            methodQueue_,
            std::move(adc1p_PsisFileSync),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPsisFileSync>>(std::make_unique<psisinterface_SD::Serializer_Output_PsisFileSync>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PsisFileSync));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstancePsisWriteKey.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisWriteKey, this, std::placeholders::_1));
    executerInstancePsisReadKey.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisReadKey, this, std::placeholders::_1));
    executerInstancePsisResetKey.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisResetKey, this, std::placeholders::_1));
    executerInstancePsisResetModule.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisResetModule, this, std::placeholders::_1));
    executerInstancePsisResetLevel.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisResetLevel, this, std::placeholders::_1));
    executerInstancePsisProgKey.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisProgKey, this, std::placeholders::_1));
    executerInstancePsisOpenFile.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisOpenFile, this, std::placeholders::_1));
    executerInstancePsisDeleteFile.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisDeleteFile, this, std::placeholders::_1));
    executerInstancePsisResetFile.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisResetFile, this, std::placeholders::_1));
    executerInstancePsisFileExists.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileExists, this, std::placeholders::_1));
    executerInstancePsisGetFilePosition.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisGetFilePosition, this, std::placeholders::_1));
    executerInstancePsisGetFileSize.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisGetFileSize, this, std::placeholders::_1));
    executerInstancePsisFileWriteText.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileWriteText, this, std::placeholders::_1));
    executerInstancePsisFileReadText.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileReadText, this, std::placeholders::_1));
    executerInstancePsisFileWriteBinary.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileWriteBinary, this, std::placeholders::_1));
    executerInstancePsisFileReadBinary.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileReadBinary, this, std::placeholders::_1));
    executerInstancePsisFileSync.RegisterProcessingFunction(std::bind(&PsisInterfaceSkeleton::PsisFileSync, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->KeyUpdateEvent);
    BaseClass::initComponent(this->executerInstancePsisWriteKey);
    BaseClass::initComponent(this->executerInstancePsisReadKey);
    BaseClass::initComponent(this->executerInstancePsisResetKey);
    BaseClass::initComponent(this->executerInstancePsisResetModule);
    BaseClass::initComponent(this->executerInstancePsisResetLevel);
    BaseClass::initComponent(this->executerInstancePsisProgKey);
    BaseClass::initComponent(this->executerInstancePsisOpenFile);
    BaseClass::initComponent(this->executerInstancePsisDeleteFile);
    BaseClass::initComponent(this->executerInstancePsisResetFile);
    BaseClass::initComponent(this->executerInstancePsisFileExists);
    BaseClass::initComponent(this->executerInstancePsisGetFilePosition);
    BaseClass::initComponent(this->executerInstancePsisGetFileSize);
    BaseClass::initComponent(this->executerInstancePsisFileWriteText);
    BaseClass::initComponent(this->executerInstancePsisFileReadText);
    BaseClass::initComponent(this->executerInstancePsisFileWriteBinary);
    BaseClass::initComponent(this->executerInstancePsisFileReadBinary);
    BaseClass::initComponent(this->executerInstancePsisFileSync);
}

PsisInterfaceSkeleton::~PsisInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->KeyUpdateEvent);
    BaseClass::deinitComponent(this->executerInstancePsisWriteKey);
    BaseClass::deinitComponent(this->executerInstancePsisReadKey);
    BaseClass::deinitComponent(this->executerInstancePsisResetKey);
    BaseClass::deinitComponent(this->executerInstancePsisResetModule);
    BaseClass::deinitComponent(this->executerInstancePsisResetLevel);
    BaseClass::deinitComponent(this->executerInstancePsisProgKey);
    BaseClass::deinitComponent(this->executerInstancePsisOpenFile);
    BaseClass::deinitComponent(this->executerInstancePsisDeleteFile);
    BaseClass::deinitComponent(this->executerInstancePsisResetFile);
    BaseClass::deinitComponent(this->executerInstancePsisFileExists);
    BaseClass::deinitComponent(this->executerInstancePsisGetFilePosition);
    BaseClass::deinitComponent(this->executerInstancePsisGetFileSize);
    BaseClass::deinitComponent(this->executerInstancePsisFileWriteText);
    BaseClass::deinitComponent(this->executerInstancePsisFileReadText);
    BaseClass::deinitComponent(this->executerInstancePsisFileWriteBinary);
    BaseClass::deinitComponent(this->executerInstancePsisFileReadBinary);
    BaseClass::deinitComponent(this->executerInstancePsisFileSync);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> PsisInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->KeyUpdateEvent)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisWriteKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisReadKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisResetKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisResetModule)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisResetLevel)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisProgKey)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisOpenFile)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisDeleteFile)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisResetFile)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileExists)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisGetFilePosition)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisGetFileSize)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileWriteText)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileReadText)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileWriteBinary)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileReadBinary)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePsisFileSync)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void PsisInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->KeyUpdateEvent);
    BaseClass::stopOfferComponent(this->executerInstancePsisWriteKey);
    BaseClass::stopOfferComponent(this->executerInstancePsisReadKey);
    BaseClass::stopOfferComponent(this->executerInstancePsisResetKey);
    BaseClass::stopOfferComponent(this->executerInstancePsisResetModule);
    BaseClass::stopOfferComponent(this->executerInstancePsisResetLevel);
    BaseClass::stopOfferComponent(this->executerInstancePsisProgKey);
    BaseClass::stopOfferComponent(this->executerInstancePsisOpenFile);
    BaseClass::stopOfferComponent(this->executerInstancePsisDeleteFile);
    BaseClass::stopOfferComponent(this->executerInstancePsisResetFile);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileExists);
    BaseClass::stopOfferComponent(this->executerInstancePsisGetFilePosition);
    BaseClass::stopOfferComponent(this->executerInstancePsisGetFileSize);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileWriteText);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileReadText);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileWriteBinary);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileReadBinary);
    BaseClass::stopOfferComponent(this->executerInstancePsisFileSync);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com
