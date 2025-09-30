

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
 * \\file   vhm_alm_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VHM_Alm
 *
 */
#include "rb/camera/service/vhm_alm_skeleton.h"
#include "rb/camera/service/vhm_alm_mapping.h"
#include "rb/camera/service/vhm_alm_serializer.h"
#include "rb/camera/service/vhm_alm_s2sserializer.h"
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
static ::com::config::implicit::ProvidedServiceInstance& GetVHM_AlmProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance VHM_Alm_ProvidedImplicitServiceInstances
    {
        &(GetVHM_AlmServiceIntfCfg()),
        0U
    };
    return VHM_Alm_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for updateAlmDtc
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_updateAlmDtc(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for rptCustmEvent
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_rptCustmEvent(ara::core::ErrorCode code){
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


VHM_AlmSkeleton::VHM_AlmSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VHM_AlmSkeleton::VHM_AlmSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VHM_AlmSkeleton::VHM_AlmSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void VHM_AlmSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetVHM_AlmProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for VHM_Alm Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = vhm_alm_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputupdateAlmDtc>> nps_Output_updateAlmDtc(nullptr);
        // (de-)serializers and carriers for VHM_Alm updateAlmDtc
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>> adc1p_updateAlmDtc(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>>(std::make_unique<vhm_alm_SD::Deserializer_updateAlmDtc_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceupdateAlmDtc,
            "updateAlmDtc",
            methodQueue_,
            std::move(adc1p_updateAlmDtc),
            std::move(nps_Output_updateAlmDtc),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_updateAlmDtc));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputrptCustmEvent>> nps_Output_rptCustmEvent(nullptr);
        // (de-)serializers and carriers for VHM_Alm rptCustmEvent
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>> adc1p_rptCustmEvent(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>>(std::make_unique<vhm_alm_SD::Deserializer_rptCustmEvent_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancerptCustmEvent,
            "rptCustmEvent",
            methodQueue_,
            std::move(adc1p_rptCustmEvent),
            std::move(nps_Output_rptCustmEvent),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_rptCustmEvent));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vhm_alm_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputupdateAlmDtc>> nps_Output_updateAlmDtc(nullptr);
        // (de-)serializers and carriers for VHM_Alm updateAlmDtc
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>> adc1p_updateAlmDtc(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>>(std::make_unique<vhm_alm_SD::Deserializer_updateAlmDtc_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceupdateAlmDtc,
            "updateAlmDtc",
            methodQueue_,
            std::move(adc1p_updateAlmDtc),
            std::move(nps_Output_updateAlmDtc),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_updateAlmDtc));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputrptCustmEvent>> nps_Output_rptCustmEvent(nullptr);
        // (de-)serializers and carriers for VHM_Alm rptCustmEvent
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>> adc1p_rptCustmEvent(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>>(std::make_unique<vhm_alm_SD::Deserializer_rptCustmEvent_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancerptCustmEvent,
            "rptCustmEvent",
            methodQueue_,
            std::move(adc1p_rptCustmEvent),
            std::move(nps_Output_rptCustmEvent),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_rptCustmEvent));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vhm_alm_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputupdateAlmDtc>> nps_Output_updateAlmDtc(nullptr);
        // (de-)serializers and carriers for VHM_Alm updateAlmDtc
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>> adc1p_updateAlmDtc(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, UpdateAlmDtcRecord>>(std::make_unique<vhm_alm_SD::Deserializer_updateAlmDtc_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceupdateAlmDtc,
            "updateAlmDtc",
            methodQueue_,
            std::move(adc1p_updateAlmDtc),
            std::move(nps_Output_updateAlmDtc),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_updateAlmDtc));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputrptCustmEvent>> nps_Output_rptCustmEvent(nullptr);
        // (de-)serializers and carriers for VHM_Alm rptCustmEvent
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>> adc1p_rptCustmEvent(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, RptCustmEventRecord>>(std::make_unique<vhm_alm_SD::Deserializer_rptCustmEvent_param>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancerptCustmEvent,
            "rptCustmEvent",
            methodQueue_,
            std::move(adc1p_rptCustmEvent),
            std::move(nps_Output_rptCustmEvent),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_rptCustmEvent));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceupdateAlmDtc.RegisterProcessingFunction(std::bind(&VHM_AlmSkeleton::updateAlmDtc, this, std::placeholders::_1));
    executerInstancerptCustmEvent.RegisterProcessingFunction(std::bind(&VHM_AlmSkeleton::rptCustmEvent, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceupdateAlmDtc);
    BaseClass::initComponent(this->executerInstancerptCustmEvent);
}

VHM_AlmSkeleton::~VHM_AlmSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceupdateAlmDtc);
    BaseClass::deinitComponent(this->executerInstancerptCustmEvent);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> VHM_AlmSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceupdateAlmDtc)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancerptCustmEvent)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void VHM_AlmSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceupdateAlmDtc);
    BaseClass::stopOfferComponent(this->executerInstancerptCustmEvent);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace service
} // namespace camera
} // namespace rb
