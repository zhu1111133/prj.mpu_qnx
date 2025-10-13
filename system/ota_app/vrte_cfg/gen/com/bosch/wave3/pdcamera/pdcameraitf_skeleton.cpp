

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
 * \\file   pdcameraitf_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for PdCameraItf
 *
 */
#include "com/bosch/wave3/pdcamera/pdcameraitf_skeleton.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_mapping.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_serializer.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace pdcamera 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetPdCameraItfProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance PdCameraItf_ProvidedImplicitServiceInstances
    {
        &(GetPdCameraItfServiceIntfCfg()),
        0U
    };
    return PdCameraItf_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for DumpCameraYuv
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DumpCameraYuv(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DeleteCameraYuv
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DeleteCameraYuv(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for QueryDumpResult
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_QueryDumpResult(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for QueryPocStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_QueryPocStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for QueryGPIOStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_QueryGPIOStatus(ara::core::ErrorCode code){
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


PdCameraItfSkeleton::PdCameraItfSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

PdCameraItfSkeleton::PdCameraItfSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

PdCameraItfSkeleton::PdCameraItfSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void PdCameraItfSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetPdCameraItfProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for PdCameraItf Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Deserializer_DeleteCameraYuv_path>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            std::move(adc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_QueryDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceQueryDumpResult,
            "QueryDumpResult",
            methodQueue_,
            std::move(adc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryDumpResult));
        factory.createObject(this->executerInstanceQueryPocStatus,
            "QueryPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryPocStatus));
        factory.createObject(this->executerInstanceQueryGPIOStatus,
            "QueryGPIOStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryGPIOStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryGPIOStatus));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Deserializer_DeleteCameraYuv_path>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            std::move(adc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_QueryDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceQueryDumpResult,
            "QueryDumpResult",
            methodQueue_,
            std::move(adc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryDumpResult));
        factory.createObject(this->executerInstanceQueryPocStatus,
            "QueryPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryPocStatus));
        factory.createObject(this->executerInstanceQueryGPIOStatus,
            "QueryGPIOStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryGPIOStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryGPIOStatus));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = pdcameraitf_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for PdCameraItf DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for PdCameraItf DeleteCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_DeleteCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<pdcameraitf_SD::Deserializer_DeleteCameraYuv_path>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            std::move(adc1p_DeleteCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<pdcameraitf_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for PdCameraItf QueryDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>> adc1p_QueryDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PD_CAMERA_ID>>(std::make_unique<pdcameraitf_SD::Deserializer_QueryDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceQueryDumpResult,
            "QueryDumpResult",
            methodQueue_,
            std::move(adc1p_QueryDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryDumpResult>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryDumpResult));
        factory.createObject(this->executerInstanceQueryPocStatus,
            "QueryPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryPocStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryPocStatus));
        factory.createObject(this->executerInstanceQueryGPIOStatus,
            "QueryGPIOStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputQueryGPIOStatus>>(std::make_unique<pdcameraitf_SD::Serializer_Output_QueryGPIOStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_QueryGPIOStatus));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceDumpCameraYuv.RegisterProcessingFunction(std::bind(&PdCameraItfSkeleton::DumpCameraYuv, this, std::placeholders::_1));
    executerInstanceDeleteCameraYuv.RegisterProcessingFunction(std::bind(&PdCameraItfSkeleton::DeleteCameraYuv, this, std::placeholders::_1));
    executerInstanceQueryDumpResult.RegisterProcessingFunction(std::bind(&PdCameraItfSkeleton::QueryDumpResult, this, std::placeholders::_1));
    executerInstanceQueryPocStatus.RegisterProcessingFunction(std::bind(&PdCameraItfSkeleton::QueryPocStatus, this));
    executerInstanceQueryGPIOStatus.RegisterProcessingFunction(std::bind(&PdCameraItfSkeleton::QueryGPIOStatus, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::initComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::initComponent(this->executerInstanceQueryDumpResult);
    BaseClass::initComponent(this->executerInstanceQueryPocStatus);
    BaseClass::initComponent(this->executerInstanceQueryGPIOStatus);
}

PdCameraItfSkeleton::~PdCameraItfSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::deinitComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::deinitComponent(this->executerInstanceQueryDumpResult);
    BaseClass::deinitComponent(this->executerInstanceQueryPocStatus);
    BaseClass::deinitComponent(this->executerInstanceQueryGPIOStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> PdCameraItfSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDumpCameraYuv)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDeleteCameraYuv)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceQueryDumpResult)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceQueryPocStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceQueryGPIOStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void PdCameraItfSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::stopOfferComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::stopOfferComponent(this->executerInstanceQueryDumpResult);
    BaseClass::stopOfferComponent(this->executerInstanceQueryPocStatus);
    BaseClass::stopOfferComponent(this->executerInstanceQueryGPIOStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace pdcamera
} // namespace wave3
} // namespace bosch
} // namespace com
