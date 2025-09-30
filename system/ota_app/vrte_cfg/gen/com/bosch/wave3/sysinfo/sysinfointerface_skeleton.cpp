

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
#include "com/bosch/wave3/sysinfo/sysinfointerface_skeleton.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_mapping.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_serializer.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace sysinfo 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetSysInfoInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance SysInfoInterface_ProvidedImplicitServiceInstances
    {
        &(GetSysInfoInterfaceServiceIntfCfg()),
        0U
    };
    return SysInfoInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for GetSysInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSysInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSparePartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSparePartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetSparePartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetSparePartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSoftwarePartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSoftwarePartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetSoftwarePartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetSoftwarePartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetEcuSerialNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetEcuSerialNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetEcuSerialNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetEcuSerialNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetVinDataIdentifier
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetVinDataIdentifier(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetVinDataIdentifier
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetVinDataIdentifier(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetProductPartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetProductPartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetProductPartNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetProductPartNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetProductSerialNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetProductSerialNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetProductSerialNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetProductSerialNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetHardwareNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetHardwareNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetHardwareNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetHardwareNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetByDID
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetByDID(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetByDID
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetByDID(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetUpdateInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetUpdateInfo(ara::core::ErrorCode code){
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


SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

SysInfoInterfaceSkeleton::SysInfoInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void SysInfoInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetSysInfoInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for SysInfoInterface Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->SysInfoEvent, 
                "SysInfoEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_SysInfoEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SysInfo>>(::com::InstanceId)>(getS2SEventSerializer_SysInfoInterface_SysInfoEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetSysInfo,
            "GetSysInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSysInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSysInfo));
        factory.createObject(this->executerInstanceGetSparePartNumber,
            "GetSparePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSparePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSparePartNumber_sparePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSparePartNumber,
            "SetSparePartNumber",
            methodQueue_,
            std::move(adc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSparePartNumber));
        factory.createObject(this->executerInstanceGetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSoftwarePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSoftwarePartNumber,
            "SetSoftwarePartNumber",
            methodQueue_,
            std::move(adc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSoftwarePartNumber));
        factory.createObject(this->executerInstanceGetEcuSerialNumber,
            "GetEcuSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEcuSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetEcuSerialNumber,
            "SetEcuSerialNumber",
            methodQueue_,
            std::move(adc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetEcuSerialNumber));
        factory.createObject(this->executerInstanceGetVinDataIdentifier,
            "GetVinDataIdentifier",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetVinDataIdentifier));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVinDataIdentifier,
            "SetVinDataIdentifier",
            methodQueue_,
            std::move(adc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVinDataIdentifier));
        factory.createObject(this->executerInstanceGetProductPartNumber,
            "GetProductPartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductPartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductPartNumber_productPartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductPartNumber,
            "SetProductPartNumber",
            methodQueue_,
            std::move(adc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductPartNumber));
        factory.createObject(this->executerInstanceGetProductSerialNumber,
            "GetProductSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductSerialNumber,
            "SetProductSerialNumber",
            methodQueue_,
            std::move(adc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductSerialNumber));
        factory.createObject(this->executerInstanceGetHardwareNumber,
            "GetHardwareNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetHardwareNumber_hardwareNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetHardwareNumber,
            "SetHardwareNumber",
            methodQueue_,
            std::move(adc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_GetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_GetByDID_DID>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetByDID,
            "GetByDID",
            methodQueue_,
            std::move(adc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetByDID));
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>> adc1p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_dataUnion>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>> adc2p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_DID>(settings), std::move(adc1p_SetByDID)));
        factory.createObject(this->executerInstanceSetByDID,
            "SetByDID",
            methodQueue_,
            std::move(adc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetByDID));
        factory.createObject(this->executerInstanceGetUpdateInfo,
            "GetUpdateInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetUpdateInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpdateInfo));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->SysInfoEvent, 
                "SysInfoEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_SysInfoEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SysInfo>>(::com::InstanceId)>(getS2SEventSerializer_SysInfoInterface_SysInfoEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetSysInfo,
            "GetSysInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSysInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSysInfo));
        factory.createObject(this->executerInstanceGetSparePartNumber,
            "GetSparePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSparePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSparePartNumber_sparePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSparePartNumber,
            "SetSparePartNumber",
            methodQueue_,
            std::move(adc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSparePartNumber));
        factory.createObject(this->executerInstanceGetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSoftwarePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSoftwarePartNumber,
            "SetSoftwarePartNumber",
            methodQueue_,
            std::move(adc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSoftwarePartNumber));
        factory.createObject(this->executerInstanceGetEcuSerialNumber,
            "GetEcuSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEcuSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetEcuSerialNumber,
            "SetEcuSerialNumber",
            methodQueue_,
            std::move(adc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetEcuSerialNumber));
        factory.createObject(this->executerInstanceGetVinDataIdentifier,
            "GetVinDataIdentifier",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetVinDataIdentifier));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVinDataIdentifier,
            "SetVinDataIdentifier",
            methodQueue_,
            std::move(adc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVinDataIdentifier));
        factory.createObject(this->executerInstanceGetProductPartNumber,
            "GetProductPartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductPartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductPartNumber_productPartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductPartNumber,
            "SetProductPartNumber",
            methodQueue_,
            std::move(adc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductPartNumber));
        factory.createObject(this->executerInstanceGetProductSerialNumber,
            "GetProductSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductSerialNumber,
            "SetProductSerialNumber",
            methodQueue_,
            std::move(adc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductSerialNumber));
        factory.createObject(this->executerInstanceGetHardwareNumber,
            "GetHardwareNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetHardwareNumber_hardwareNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetHardwareNumber,
            "SetHardwareNumber",
            methodQueue_,
            std::move(adc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_GetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_GetByDID_DID>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetByDID,
            "GetByDID",
            methodQueue_,
            std::move(adc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetByDID));
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>> adc1p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_dataUnion>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>> adc2p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_DID>(settings), std::move(adc1p_SetByDID)));
        factory.createObject(this->executerInstanceSetByDID,
            "SetByDID",
            methodQueue_,
            std::move(adc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetByDID));
        factory.createObject(this->executerInstanceGetUpdateInfo,
            "GetUpdateInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetUpdateInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpdateInfo));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = sysinfointerface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->SysInfoEvent, 
                "SysInfoEvent", 
                ara::com::UniquePtr<::com::serializer::ISerializer<SysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_SysInfoEvent>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<SysInfo>>(::com::InstanceId)>(getS2SEventSerializer_SysInfoInterface_SysInfoEvent));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetSysInfo,
            "GetSysInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSysInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSysInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSysInfo));
        factory.createObject(this->executerInstanceGetSparePartNumber,
            "GetSparePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSparePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSparePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSparePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSparePartNumber_sparePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSparePartNumber,
            "SetSparePartNumber",
            methodQueue_,
            std::move(adc1p_SetSparePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSparePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSparePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSparePartNumber));
        factory.createObject(this->executerInstanceGetSoftwarePartNumber,
            "GetSoftwarePartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSoftwarePartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetSoftwarePartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetSoftwarePartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetSoftwarePartNumber_softwarePartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetSoftwarePartNumber,
            "SetSoftwarePartNumber",
            methodQueue_,
            std::move(adc1p_SetSoftwarePartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetSoftwarePartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetSoftwarePartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetSoftwarePartNumber));
        factory.createObject(this->executerInstanceGetEcuSerialNumber,
            "GetEcuSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEcuSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetEcuSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetEcuSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetEcuSerialNumber_ecuSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetEcuSerialNumber,
            "SetEcuSerialNumber",
            methodQueue_,
            std::move(adc1p_SetEcuSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetEcuSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetEcuSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetEcuSerialNumber));
        factory.createObject(this->executerInstanceGetVinDataIdentifier,
            "GetVinDataIdentifier",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetVinDataIdentifier));
        // (de-)serializers and carriers for SysInfoInterface SetVinDataIdentifier
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVinDataIdentifier(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetVinDataIdentifier_vinDataIdentifier>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVinDataIdentifier,
            "SetVinDataIdentifier",
            methodQueue_,
            std::move(adc1p_SetVinDataIdentifier),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVinDataIdentifier>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetVinDataIdentifier>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVinDataIdentifier));
        factory.createObject(this->executerInstanceGetProductPartNumber,
            "GetProductPartNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductPartNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductPartNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductPartNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductPartNumber_productPartNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductPartNumber,
            "SetProductPartNumber",
            methodQueue_,
            std::move(adc1p_SetProductPartNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductPartNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductPartNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductPartNumber));
        factory.createObject(this->executerInstanceGetProductSerialNumber,
            "GetProductSerialNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetProductSerialNumber));
        // (de-)serializers and carriers for SysInfoInterface SetProductSerialNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetProductSerialNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetProductSerialNumber_productSerialNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetProductSerialNumber,
            "SetProductSerialNumber",
            methodQueue_,
            std::move(adc1p_SetProductSerialNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetProductSerialNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetProductSerialNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetProductSerialNumber));
        factory.createObject(this->executerInstanceGetHardwareNumber,
            "GetHardwareNumber",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface SetHardwareNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetHardwareNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_SetHardwareNumber_hardwareNumber>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetHardwareNumber,
            "SetHardwareNumber",
            methodQueue_,
            std::move(adc1p_SetHardwareNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetHardwareNumber>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetHardwareNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetHardwareNumber));
        // (de-)serializers and carriers for SysInfoInterface GetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_GetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<sysinfointerface_SD::Deserializer_GetByDID_DID>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetByDID,
            "GetByDID",
            methodQueue_,
            std::move(adc1p_GetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetByDID));
        // (de-)serializers and carriers for SysInfoInterface SetByDID
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>> adc1p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_dataUnion>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>> adc2p_SetByDID(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, UNION_Type>>(std::make_unique<sysinfointerface_SD::Deserializer_SetByDID_DID>(settings), std::move(adc1p_SetByDID)));
        factory.createObject(this->executerInstanceSetByDID,
            "SetByDID",
            methodQueue_,
            std::move(adc2p_SetByDID),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetByDID>>(std::make_unique<sysinfointerface_SD::Serializer_Output_SetByDID>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetByDID));
        factory.createObject(this->executerInstanceGetUpdateInfo,
            "GetUpdateInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpdateInfo>>(std::make_unique<sysinfointerface_SD::Serializer_Output_GetUpdateInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpdateInfo));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceGetSysInfo.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSysInfo, this));
    executerInstanceGetSparePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSparePartNumber, this));
    executerInstanceSetSparePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetSparePartNumber, this, std::placeholders::_1));
    executerInstanceGetSoftwarePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetSoftwarePartNumber, this));
    executerInstanceSetSoftwarePartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetSoftwarePartNumber, this, std::placeholders::_1));
    executerInstanceGetEcuSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetEcuSerialNumber, this));
    executerInstanceSetEcuSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetEcuSerialNumber, this, std::placeholders::_1));
    executerInstanceGetVinDataIdentifier.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetVinDataIdentifier, this));
    executerInstanceSetVinDataIdentifier.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetVinDataIdentifier, this, std::placeholders::_1));
    executerInstanceGetProductPartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetProductPartNumber, this));
    executerInstanceSetProductPartNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetProductPartNumber, this, std::placeholders::_1));
    executerInstanceGetProductSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetProductSerialNumber, this));
    executerInstanceSetProductSerialNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetProductSerialNumber, this, std::placeholders::_1));
    executerInstanceGetHardwareNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetHardwareNumber, this));
    executerInstanceSetHardwareNumber.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetHardwareNumber, this, std::placeholders::_1));
    executerInstanceGetByDID.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetByDID, this, std::placeholders::_1));
    executerInstanceSetByDID.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::SetByDID, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetUpdateInfo.RegisterProcessingFunction(std::bind(&SysInfoInterfaceSkeleton::GetUpdateInfo, this));

    // Initialize all components
    BaseClass::initComponent(this->SysInfoEvent);
    BaseClass::initComponent(this->executerInstanceGetSysInfo);
    BaseClass::initComponent(this->executerInstanceGetSparePartNumber);
    BaseClass::initComponent(this->executerInstanceSetSparePartNumber);
    BaseClass::initComponent(this->executerInstanceGetSoftwarePartNumber);
    BaseClass::initComponent(this->executerInstanceSetSoftwarePartNumber);
    BaseClass::initComponent(this->executerInstanceGetEcuSerialNumber);
    BaseClass::initComponent(this->executerInstanceSetEcuSerialNumber);
    BaseClass::initComponent(this->executerInstanceGetVinDataIdentifier);
    BaseClass::initComponent(this->executerInstanceSetVinDataIdentifier);
    BaseClass::initComponent(this->executerInstanceGetProductPartNumber);
    BaseClass::initComponent(this->executerInstanceSetProductPartNumber);
    BaseClass::initComponent(this->executerInstanceGetProductSerialNumber);
    BaseClass::initComponent(this->executerInstanceSetProductSerialNumber);
    BaseClass::initComponent(this->executerInstanceGetHardwareNumber);
    BaseClass::initComponent(this->executerInstanceSetHardwareNumber);
    BaseClass::initComponent(this->executerInstanceGetByDID);
    BaseClass::initComponent(this->executerInstanceSetByDID);
    BaseClass::initComponent(this->executerInstanceGetUpdateInfo);
}

SysInfoInterfaceSkeleton::~SysInfoInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->SysInfoEvent);
    BaseClass::deinitComponent(this->executerInstanceGetSysInfo);
    BaseClass::deinitComponent(this->executerInstanceGetSparePartNumber);
    BaseClass::deinitComponent(this->executerInstanceSetSparePartNumber);
    BaseClass::deinitComponent(this->executerInstanceGetSoftwarePartNumber);
    BaseClass::deinitComponent(this->executerInstanceSetSoftwarePartNumber);
    BaseClass::deinitComponent(this->executerInstanceGetEcuSerialNumber);
    BaseClass::deinitComponent(this->executerInstanceSetEcuSerialNumber);
    BaseClass::deinitComponent(this->executerInstanceGetVinDataIdentifier);
    BaseClass::deinitComponent(this->executerInstanceSetVinDataIdentifier);
    BaseClass::deinitComponent(this->executerInstanceGetProductPartNumber);
    BaseClass::deinitComponent(this->executerInstanceSetProductPartNumber);
    BaseClass::deinitComponent(this->executerInstanceGetProductSerialNumber);
    BaseClass::deinitComponent(this->executerInstanceSetProductSerialNumber);
    BaseClass::deinitComponent(this->executerInstanceGetHardwareNumber);
    BaseClass::deinitComponent(this->executerInstanceSetHardwareNumber);
    BaseClass::deinitComponent(this->executerInstanceGetByDID);
    BaseClass::deinitComponent(this->executerInstanceSetByDID);
    BaseClass::deinitComponent(this->executerInstanceGetUpdateInfo);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> SysInfoInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SysInfoEvent)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSysInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSparePartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetSparePartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSoftwarePartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetSoftwarePartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetEcuSerialNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetEcuSerialNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetVinDataIdentifier)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetVinDataIdentifier)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetProductPartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetProductPartNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetProductSerialNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetProductSerialNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetHardwareNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetHardwareNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetByDID)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetByDID)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetUpdateInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void SysInfoInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->SysInfoEvent);
    BaseClass::stopOfferComponent(this->executerInstanceGetSysInfo);
    BaseClass::stopOfferComponent(this->executerInstanceGetSparePartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetSparePartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetSoftwarePartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetSoftwarePartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetEcuSerialNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetEcuSerialNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetVinDataIdentifier);
    BaseClass::stopOfferComponent(this->executerInstanceSetVinDataIdentifier);
    BaseClass::stopOfferComponent(this->executerInstanceGetProductPartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetProductPartNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetProductSerialNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetProductSerialNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetHardwareNumber);
    BaseClass::stopOfferComponent(this->executerInstanceSetHardwareNumber);
    BaseClass::stopOfferComponent(this->executerInstanceGetByDID);
    BaseClass::stopOfferComponent(this->executerInstanceSetByDID);
    BaseClass::stopOfferComponent(this->executerInstanceGetUpdateInfo);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
