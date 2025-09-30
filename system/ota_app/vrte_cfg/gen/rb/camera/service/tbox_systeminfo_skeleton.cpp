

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
 * \\file   tbox_systeminfo_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TBOX_SystemInfo
 *
 */
#include "rb/camera/service/tbox_systeminfo_skeleton.h"
#include "rb/camera/service/tbox_systeminfo_mapping.h"
#include "rb/camera/service/tbox_systeminfo_serializer.h"
#include "rb/camera/service/tbox_systeminfo_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace rb 
{
namespace camera 
{
namespace service 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetTBOX_SystemInfoProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance TBOX_SystemInfo_ProvidedImplicitServiceInstances
    {
        &(GetTBOX_SystemInfoServiceIntfCfg()),
        0U
    };
    return TBOX_SystemInfo_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for RR_TBoxVersionInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_TBoxVersionInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_BleModuleInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_BleModuleInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_VIN
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_VIN(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_SIMCardinfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_SIMCardinfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_IMEIInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_IMEIInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_CallNumberList
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_CallNumberList(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_WorkModel
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_WorkModel(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_CertificateIssuedMark
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_CertificateIssuedMark(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_SetCallNumber
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_SetCallNumber(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_Cellinfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_Cellinfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_VehicleDiag
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_VehicleDiag(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_CurrenMonthTalkTime
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_CurrenMonthTalkTime(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_TSPConnectionState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_TSPConnectionState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_MicState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_MicState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_ECUVersion
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_ECUVersion(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_CanConfig
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_CanConfig(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_KL15State
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_KL15State(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_SPKState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_SPKState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_AntState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_AntState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RR_SimCardRegistraionSts
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RR_SimCardRegistraionSts(ara::core::ErrorCode code){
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


TBOX_SystemInfoSkeleton::TBOX_SystemInfoSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TBOX_SystemInfoSkeleton::TBOX_SystemInfoSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TBOX_SystemInfoSkeleton::TBOX_SystemInfoSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void TBOX_SystemInfoSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetTBOX_SystemInfoProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for TBOX_SystemInfo Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->EventEvent_NetworkStatus, 
                "EventEvent_NetworkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_NetworkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
        factory.createObject(this->EventEvent_VehicleDiagStatus, 
                "EventEvent_VehicleDiagStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_VehicleDiagStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
        factory.createObject(this->EventEvent_SimCardRegistraionSts, 
                "EventEvent_SimCardRegistraionSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_SimCardRegistraionSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceRR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TBoxVersionInfo));
        factory.createObject(this->executerInstanceRR_BleModuleInfo,
            "RR_BleModuleInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_BleModuleInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_BleModuleInfo));
        factory.createObject(this->executerInstanceRR_VIN,
            "RR_VIN",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VIN>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VIN));
        factory.createObject(this->executerInstanceRR_SIMCardinfo,
            "RR_SIMCardinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SIMCardinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SIMCardinfo));
        factory.createObject(this->executerInstanceRR_IMEIInfo,
            "RR_IMEIInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_IMEIInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_IMEIInfo));
        factory.createObject(this->executerInstanceRR_CallNumberList,
            "RR_CallNumberList",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CallNumberList>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CallNumberList));
        factory.createObject(this->executerInstanceRR_WorkModel,
            "RR_WorkModel",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_WorkModel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_WorkModel));
        factory.createObject(this->executerInstanceRR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CertificateIssuedMark));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>> adc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Deserializer_RR_SetCallNumber_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_SetCallNumber,
            "RR_SetCallNumber",
            methodQueue_,
            std::move(adc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SetCallNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SetCallNumber));
        factory.createObject(this->executerInstanceRR_Cellinfo,
            "RR_Cellinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_Cellinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Cellinfo));
        factory.createObject(this->executerInstanceRR_VehicleDiag,
            "RR_VehicleDiag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VehicleDiag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VehicleDiag));
        factory.createObject(this->executerInstanceRR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CurrenMonthTalkTime));
        factory.createObject(this->executerInstanceRR_TSPConnectionState,
            "RR_TSPConnectionState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TSPConnectionState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TSPConnectionState));
        factory.createObject(this->executerInstanceRR_MicState,
            "RR_MicState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_MicState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_MicState));
        factory.createObject(this->executerInstanceRR_ECUVersion,
            "RR_ECUVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_ECUVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_ECUVersion));
        factory.createObject(this->executerInstanceRR_CanConfig,
            "RR_CanConfig",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CanConfig>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CanConfig));
        factory.createObject(this->executerInstanceRR_KL15State,
            "RR_KL15State",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_KL15State>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_KL15State));
        factory.createObject(this->executerInstanceRR_SPKState,
            "RR_SPKState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SPKState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SPKState));
        factory.createObject(this->executerInstanceRR_AntState,
            "RR_AntState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_AntState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_AntState));
        factory.createObject(this->executerInstanceRR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SimCardRegistraionSts));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->EventEvent_NetworkStatus, 
                "EventEvent_NetworkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_NetworkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
        factory.createObject(this->EventEvent_VehicleDiagStatus, 
                "EventEvent_VehicleDiagStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_VehicleDiagStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
        factory.createObject(this->EventEvent_SimCardRegistraionSts, 
                "EventEvent_SimCardRegistraionSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_SimCardRegistraionSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceRR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TBoxVersionInfo));
        factory.createObject(this->executerInstanceRR_BleModuleInfo,
            "RR_BleModuleInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_BleModuleInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_BleModuleInfo));
        factory.createObject(this->executerInstanceRR_VIN,
            "RR_VIN",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VIN>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VIN));
        factory.createObject(this->executerInstanceRR_SIMCardinfo,
            "RR_SIMCardinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SIMCardinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SIMCardinfo));
        factory.createObject(this->executerInstanceRR_IMEIInfo,
            "RR_IMEIInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_IMEIInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_IMEIInfo));
        factory.createObject(this->executerInstanceRR_CallNumberList,
            "RR_CallNumberList",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CallNumberList>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CallNumberList));
        factory.createObject(this->executerInstanceRR_WorkModel,
            "RR_WorkModel",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_WorkModel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_WorkModel));
        factory.createObject(this->executerInstanceRR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CertificateIssuedMark));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>> adc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Deserializer_RR_SetCallNumber_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_SetCallNumber,
            "RR_SetCallNumber",
            methodQueue_,
            std::move(adc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SetCallNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SetCallNumber));
        factory.createObject(this->executerInstanceRR_Cellinfo,
            "RR_Cellinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_Cellinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Cellinfo));
        factory.createObject(this->executerInstanceRR_VehicleDiag,
            "RR_VehicleDiag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VehicleDiag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VehicleDiag));
        factory.createObject(this->executerInstanceRR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CurrenMonthTalkTime));
        factory.createObject(this->executerInstanceRR_TSPConnectionState,
            "RR_TSPConnectionState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TSPConnectionState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TSPConnectionState));
        factory.createObject(this->executerInstanceRR_MicState,
            "RR_MicState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_MicState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_MicState));
        factory.createObject(this->executerInstanceRR_ECUVersion,
            "RR_ECUVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_ECUVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_ECUVersion));
        factory.createObject(this->executerInstanceRR_CanConfig,
            "RR_CanConfig",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CanConfig>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CanConfig));
        factory.createObject(this->executerInstanceRR_KL15State,
            "RR_KL15State",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_KL15State>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_KL15State));
        factory.createObject(this->executerInstanceRR_SPKState,
            "RR_SPKState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SPKState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SPKState));
        factory.createObject(this->executerInstanceRR_AntState,
            "RR_AntState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_AntState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_AntState));
        factory.createObject(this->executerInstanceRR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SimCardRegistraionSts));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = tbox_systeminfo_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->EventEvent_NetworkStatus, 
                "EventEvent_NetworkStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_NetworkStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_NetworkStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NetworkStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_NetworkStatus));
        factory.createObject(this->EventEvent_VehicleDiagStatus, 
                "EventEvent_VehicleDiagStatus", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Struct_VehicleDiagStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_VehicleDiagStatus>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus));
        factory.createObject(this->EventEvent_SimCardRegistraionSts, 
                "EventEvent_SimCardRegistraionSts", 
                ara::com::UniquePtr<::com::serializer::ISerializer<Enum_SimCardRegistraionStatus>>(std::make_unique<tbox_systeminfo_SD::Serializer_EventEvent_SimCardRegistraionSts>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>>(::com::InstanceId)>(getS2SEventSerializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceRR_TBoxVersionInfo,
            "RR_TBoxVersionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TBoxVersionInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TBoxVersionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TBoxVersionInfo));
        factory.createObject(this->executerInstanceRR_BleModuleInfo,
            "RR_BleModuleInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_BleModuleInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_BleModuleInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_BleModuleInfo));
        factory.createObject(this->executerInstanceRR_VIN,
            "RR_VIN",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VIN>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VIN>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VIN));
        factory.createObject(this->executerInstanceRR_SIMCardinfo,
            "RR_SIMCardinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SIMCardinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SIMCardinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SIMCardinfo));
        factory.createObject(this->executerInstanceRR_IMEIInfo,
            "RR_IMEIInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_IMEIInfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_IMEIInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_IMEIInfo));
        factory.createObject(this->executerInstanceRR_CallNumberList,
            "RR_CallNumberList",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CallNumberList>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CallNumberList>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CallNumberList));
        factory.createObject(this->executerInstanceRR_WorkModel,
            "RR_WorkModel",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_WorkModel>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_WorkModel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_WorkModel));
        factory.createObject(this->executerInstanceRR_CertificateIssuedMark,
            "RR_CertificateIssuedMark",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CertificateIssuedMark>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CertificateIssuedMark>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CertificateIssuedMark));
        // (de-)serializers and carriers for TBOX_SystemInfo RR_SetCallNumber
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>> adc1p_RR_SetCallNumber(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, Struct_SetCallNumber1>>(std::make_unique<tbox_systeminfo_SD::Deserializer_RR_SetCallNumber_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRR_SetCallNumber,
            "RR_SetCallNumber",
            methodQueue_,
            std::move(adc1p_RR_SetCallNumber),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SetCallNumber>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SetCallNumber>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SetCallNumber));
        factory.createObject(this->executerInstanceRR_Cellinfo,
            "RR_Cellinfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_Cellinfo>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_Cellinfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_Cellinfo));
        factory.createObject(this->executerInstanceRR_VehicleDiag,
            "RR_VehicleDiag",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_VehicleDiag>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_VehicleDiag>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_VehicleDiag));
        factory.createObject(this->executerInstanceRR_CurrenMonthTalkTime,
            "RR_CurrenMonthTalkTime",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CurrenMonthTalkTime>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CurrenMonthTalkTime>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CurrenMonthTalkTime));
        factory.createObject(this->executerInstanceRR_TSPConnectionState,
            "RR_TSPConnectionState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_TSPConnectionState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_TSPConnectionState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_TSPConnectionState));
        factory.createObject(this->executerInstanceRR_MicState,
            "RR_MicState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_MicState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_MicState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_MicState));
        factory.createObject(this->executerInstanceRR_ECUVersion,
            "RR_ECUVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_ECUVersion>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_ECUVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_ECUVersion));
        factory.createObject(this->executerInstanceRR_CanConfig,
            "RR_CanConfig",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_CanConfig>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_CanConfig>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_CanConfig));
        factory.createObject(this->executerInstanceRR_KL15State,
            "RR_KL15State",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_KL15State>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_KL15State>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_KL15State));
        factory.createObject(this->executerInstanceRR_SPKState,
            "RR_SPKState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SPKState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SPKState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SPKState));
        factory.createObject(this->executerInstanceRR_AntState,
            "RR_AntState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_AntState>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_AntState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_AntState));
        factory.createObject(this->executerInstanceRR_SimCardRegistraionSts,
            "RR_SimCardRegistraionSts",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRR_SimCardRegistraionSts>>(std::make_unique<tbox_systeminfo_SD::Serializer_Output_RR_SimCardRegistraionSts>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RR_SimCardRegistraionSts));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceRR_TBoxVersionInfo.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_TBoxVersionInfo, this));
    executerInstanceRR_BleModuleInfo.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_BleModuleInfo, this));
    executerInstanceRR_VIN.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_VIN, this));
    executerInstanceRR_SIMCardinfo.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_SIMCardinfo, this));
    executerInstanceRR_IMEIInfo.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_IMEIInfo, this));
    executerInstanceRR_CallNumberList.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_CallNumberList, this));
    executerInstanceRR_WorkModel.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_WorkModel, this));
    executerInstanceRR_CertificateIssuedMark.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_CertificateIssuedMark, this));
    executerInstanceRR_SetCallNumber.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_SetCallNumber, this, std::placeholders::_1));
    executerInstanceRR_Cellinfo.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_Cellinfo, this));
    executerInstanceRR_VehicleDiag.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_VehicleDiag, this));
    executerInstanceRR_CurrenMonthTalkTime.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_CurrenMonthTalkTime, this));
    executerInstanceRR_TSPConnectionState.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_TSPConnectionState, this));
    executerInstanceRR_MicState.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_MicState, this));
    executerInstanceRR_ECUVersion.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_ECUVersion, this));
    executerInstanceRR_CanConfig.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_CanConfig, this));
    executerInstanceRR_KL15State.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_KL15State, this));
    executerInstanceRR_SPKState.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_SPKState, this));
    executerInstanceRR_AntState.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_AntState, this));
    executerInstanceRR_SimCardRegistraionSts.RegisterProcessingFunction(std::bind(&TBOX_SystemInfoSkeleton::RR_SimCardRegistraionSts, this));

    // Initialize all components
    BaseClass::initComponent(this->EventEvent_NetworkStatus);
    BaseClass::initComponent(this->EventEvent_VehicleDiagStatus);
    BaseClass::initComponent(this->EventEvent_SimCardRegistraionSts);
    BaseClass::initComponent(this->executerInstanceRR_TBoxVersionInfo);
    BaseClass::initComponent(this->executerInstanceRR_BleModuleInfo);
    BaseClass::initComponent(this->executerInstanceRR_VIN);
    BaseClass::initComponent(this->executerInstanceRR_SIMCardinfo);
    BaseClass::initComponent(this->executerInstanceRR_IMEIInfo);
    BaseClass::initComponent(this->executerInstanceRR_CallNumberList);
    BaseClass::initComponent(this->executerInstanceRR_WorkModel);
    BaseClass::initComponent(this->executerInstanceRR_CertificateIssuedMark);
    BaseClass::initComponent(this->executerInstanceRR_SetCallNumber);
    BaseClass::initComponent(this->executerInstanceRR_Cellinfo);
    BaseClass::initComponent(this->executerInstanceRR_VehicleDiag);
    BaseClass::initComponent(this->executerInstanceRR_CurrenMonthTalkTime);
    BaseClass::initComponent(this->executerInstanceRR_TSPConnectionState);
    BaseClass::initComponent(this->executerInstanceRR_MicState);
    BaseClass::initComponent(this->executerInstanceRR_ECUVersion);
    BaseClass::initComponent(this->executerInstanceRR_CanConfig);
    BaseClass::initComponent(this->executerInstanceRR_KL15State);
    BaseClass::initComponent(this->executerInstanceRR_SPKState);
    BaseClass::initComponent(this->executerInstanceRR_AntState);
    BaseClass::initComponent(this->executerInstanceRR_SimCardRegistraionSts);
}

TBOX_SystemInfoSkeleton::~TBOX_SystemInfoSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->EventEvent_NetworkStatus);
    BaseClass::deinitComponent(this->EventEvent_VehicleDiagStatus);
    BaseClass::deinitComponent(this->EventEvent_SimCardRegistraionSts);
    BaseClass::deinitComponent(this->executerInstanceRR_TBoxVersionInfo);
    BaseClass::deinitComponent(this->executerInstanceRR_BleModuleInfo);
    BaseClass::deinitComponent(this->executerInstanceRR_VIN);
    BaseClass::deinitComponent(this->executerInstanceRR_SIMCardinfo);
    BaseClass::deinitComponent(this->executerInstanceRR_IMEIInfo);
    BaseClass::deinitComponent(this->executerInstanceRR_CallNumberList);
    BaseClass::deinitComponent(this->executerInstanceRR_WorkModel);
    BaseClass::deinitComponent(this->executerInstanceRR_CertificateIssuedMark);
    BaseClass::deinitComponent(this->executerInstanceRR_SetCallNumber);
    BaseClass::deinitComponent(this->executerInstanceRR_Cellinfo);
    BaseClass::deinitComponent(this->executerInstanceRR_VehicleDiag);
    BaseClass::deinitComponent(this->executerInstanceRR_CurrenMonthTalkTime);
    BaseClass::deinitComponent(this->executerInstanceRR_TSPConnectionState);
    BaseClass::deinitComponent(this->executerInstanceRR_MicState);
    BaseClass::deinitComponent(this->executerInstanceRR_ECUVersion);
    BaseClass::deinitComponent(this->executerInstanceRR_CanConfig);
    BaseClass::deinitComponent(this->executerInstanceRR_KL15State);
    BaseClass::deinitComponent(this->executerInstanceRR_SPKState);
    BaseClass::deinitComponent(this->executerInstanceRR_AntState);
    BaseClass::deinitComponent(this->executerInstanceRR_SimCardRegistraionSts);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> TBOX_SystemInfoSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventEvent_NetworkStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventEvent_VehicleDiagStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->EventEvent_SimCardRegistraionSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_TBoxVersionInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_BleModuleInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_VIN)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_SIMCardinfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_IMEIInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_CallNumberList)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_WorkModel)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_CertificateIssuedMark)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_SetCallNumber)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_Cellinfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_VehicleDiag)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_CurrenMonthTalkTime)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_TSPConnectionState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_MicState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_ECUVersion)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_CanConfig)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_KL15State)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_SPKState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_AntState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRR_SimCardRegistraionSts)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void TBOX_SystemInfoSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->EventEvent_NetworkStatus);
    BaseClass::stopOfferComponent(this->EventEvent_VehicleDiagStatus);
    BaseClass::stopOfferComponent(this->EventEvent_SimCardRegistraionSts);
    BaseClass::stopOfferComponent(this->executerInstanceRR_TBoxVersionInfo);
    BaseClass::stopOfferComponent(this->executerInstanceRR_BleModuleInfo);
    BaseClass::stopOfferComponent(this->executerInstanceRR_VIN);
    BaseClass::stopOfferComponent(this->executerInstanceRR_SIMCardinfo);
    BaseClass::stopOfferComponent(this->executerInstanceRR_IMEIInfo);
    BaseClass::stopOfferComponent(this->executerInstanceRR_CallNumberList);
    BaseClass::stopOfferComponent(this->executerInstanceRR_WorkModel);
    BaseClass::stopOfferComponent(this->executerInstanceRR_CertificateIssuedMark);
    BaseClass::stopOfferComponent(this->executerInstanceRR_SetCallNumber);
    BaseClass::stopOfferComponent(this->executerInstanceRR_Cellinfo);
    BaseClass::stopOfferComponent(this->executerInstanceRR_VehicleDiag);
    BaseClass::stopOfferComponent(this->executerInstanceRR_CurrenMonthTalkTime);
    BaseClass::stopOfferComponent(this->executerInstanceRR_TSPConnectionState);
    BaseClass::stopOfferComponent(this->executerInstanceRR_MicState);
    BaseClass::stopOfferComponent(this->executerInstanceRR_ECUVersion);
    BaseClass::stopOfferComponent(this->executerInstanceRR_CanConfig);
    BaseClass::stopOfferComponent(this->executerInstanceRR_KL15State);
    BaseClass::stopOfferComponent(this->executerInstanceRR_SPKState);
    BaseClass::stopOfferComponent(this->executerInstanceRR_AntState);
    BaseClass::stopOfferComponent(this->executerInstanceRR_SimCardRegistraionSts);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
