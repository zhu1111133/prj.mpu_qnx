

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
 * \\file   svi_someipets_clientservice_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Svi_SomeipEts_ClientService
 *
 */
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_skeleton.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_mapping.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_serializer.h"
#include "com/bosch/vrte/someipets/svi_someipets_clientservice_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace vrte 
{
namespace someipets 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetSvi_SomeipEts_ClientServiceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Svi_SomeipEts_ClientService_ProvidedImplicitServiceInstances
    {
        &(GetSvi_SomeipEts_ClientServiceServiceIntfCfg()),
        0U
    };
    return Svi_SomeipEts_ClientService_ProvidedImplicitServiceInstances;
}




Svi_SomeipEts_ClientServiceSkeleton::Svi_SomeipEts_ClientServiceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Svi_SomeipEts_ClientServiceSkeleton::Svi_SomeipEts_ClientServiceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Svi_SomeipEts_ClientServiceSkeleton::Svi_SomeipEts_ClientServiceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Svi_SomeipEts_ClientServiceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetSvi_SomeipEts_ClientServiceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Svi_SomeipEts_ClientService Skeleton not configured."}
            .c_str()
        );
    }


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
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->TestEventUINT8, 
                "TestEventUINT8", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8));
        factory.createObject(this->TestEventUINT8Reliable, 
                "TestEventUINT8Reliable", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Reliable>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
        factory.createObject(this->TestEventUINT8Multicast, 
                "TestEventUINT8Multicast", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Multicast>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->TestEventUINT8, 
                "TestEventUINT8", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8));
        factory.createObject(this->TestEventUINT8Reliable, 
                "TestEventUINT8Reliable", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Reliable>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
        factory.createObject(this->TestEventUINT8Multicast, 
                "TestEventUINT8Multicast", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Multicast>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_someipets_clientservice_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->TestEventUINT8, 
                "TestEventUINT8", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8));
        factory.createObject(this->TestEventUINT8Reliable, 
                "TestEventUINT8Reliable", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Reliable>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Reliable));
        factory.createObject(this->TestEventUINT8Multicast, 
                "TestEventUINT8Multicast", 
                ara::com::UniquePtr<::com::serializer::ISerializer<uint8_t>>(std::make_unique<svi_someipets_clientservice_SD::Serializer_TestEventUINT8Multicast>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(::com::InstanceId)>(getS2SEventSerializer_Svi_SomeipEts_ClientService_TestEventUINT8Multicast));
        break;
    }
    default:;
    }


    // Initialize all components
    BaseClass::initComponent(this->TestEventUINT8);
    BaseClass::initComponent(this->TestEventUINT8Reliable);
    BaseClass::initComponent(this->TestEventUINT8Multicast);
}

Svi_SomeipEts_ClientServiceSkeleton::~Svi_SomeipEts_ClientServiceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->TestEventUINT8);
    BaseClass::deinitComponent(this->TestEventUINT8Reliable);
    BaseClass::deinitComponent(this->TestEventUINT8Multicast);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Svi_SomeipEts_ClientServiceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->TestEventUINT8)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->TestEventUINT8Reliable)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->TestEventUINT8Multicast)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Svi_SomeipEts_ClientServiceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->TestEventUINT8);
    BaseClass::stopOfferComponent(this->TestEventUINT8Reliable);
    BaseClass::stopOfferComponent(this->TestEventUINT8Multicast);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com
