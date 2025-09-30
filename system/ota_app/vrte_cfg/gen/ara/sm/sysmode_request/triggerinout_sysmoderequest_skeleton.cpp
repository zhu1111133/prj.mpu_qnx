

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
 * \\file   triggerinout_sysmoderequest_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for TriggerInOut_SysModeRequest
 *
 */
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_skeleton.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_mapping.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_serializer.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace sm 
{
namespace sysmode_request 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetTriggerInOut_SysModeRequestProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance TriggerInOut_SysModeRequest_ProvidedImplicitServiceInstances
    {
        &(GetTriggerInOut_SysModeRequestServiceIntfCfg()),
        0U
    };
    return TriggerInOut_SysModeRequest_ProvidedImplicitServiceInstances;
}




TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

TriggerInOut_SysModeRequestSkeleton::TriggerInOut_SysModeRequestSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void TriggerInOut_SysModeRequestSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetTriggerInOut_SysModeRequestProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for TriggerInOut_SysModeRequest Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
          factory.createObject(this->SysModeRequest,
              "SysModeRequest",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SysModeRequestResult,
              "SysModeRequestResult",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
          factory.createObject(this->SysModeRequest,
              "SysModeRequest",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SysModeRequestResult,
              "SysModeRequestResult",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = triggerinout_sysmoderequest_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
          factory.createObject(this->SysModeRequest,
              "SysModeRequest",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequest>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeType>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequest>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SysModeRequestResult,
              "SysModeRequestResult",
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Serializer_SysModeRequestResult>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, ara::sm::SysModeInfo>>(ara::com::UniquePtr<::com::serializer::IDeserializer<ara::sm::SysModeInfo>>(std::make_unique<triggerinout_sysmoderequest_SD::Deserializer_SysModeRequestResult>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->SysModeRequest);
    BaseClass::initComponent(this->SysModeRequestResult);
}

TriggerInOut_SysModeRequestSkeleton::~TriggerInOut_SysModeRequestSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->SysModeRequest);
    BaseClass::deinitComponent(this->SysModeRequestResult);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> TriggerInOut_SysModeRequestSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SysModeRequest)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SysModeRequestResult)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void TriggerInOut_SysModeRequestSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->SysModeRequest);
    BaseClass::stopOfferComponent(this->SysModeRequestResult);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace sysmode_request
} // namespace sm
} // namespace ara
