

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
 * \\file   svi_diagfiletransfer_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Svi_DiagFileTransfer
 *
 */
#include "diag/file/transfer/svi_diagfiletransfer_skeleton.h"
#include "diag/file/transfer/svi_diagfiletransfer_mapping.h"
#include "diag/file/transfer/svi_diagfiletransfer_serializer.h"
#include "diag/file/transfer/svi_diagfiletransfer_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace diag 
{
namespace file 
{
namespace transfer 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetSvi_DiagFileTransferProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Svi_DiagFileTransfer_ProvidedImplicitServiceInstances
    {
        &(GetSvi_DiagFileTransferServiceIntfCfg()),
        0U
    };
    return Svi_DiagFileTransfer_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for FileTransferUpload
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_FileTransferUpload(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for FileTransferDelete
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_FileTransferDelete(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for FileTransferData
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_FileTransferData(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for FileTransferExit
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_FileTransferExit(ara::core::ErrorCode code){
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


Svi_DiagFileTransferSkeleton::Svi_DiagFileTransferSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Svi_DiagFileTransferSkeleton::Svi_DiagFileTransferSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Svi_DiagFileTransferSkeleton::Svi_DiagFileTransferSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Svi_DiagFileTransferSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetSvi_DiagFileTransferProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Svi_DiagFileTransfer Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferData_block_counter>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferData,
            "FileTransferData",
            methodQueue_,
            std::move(adc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferData));
        factory.createObject(this->executerInstanceFileTransferExit,
            "FileTransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferExit));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferData_block_counter>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferData,
            "FileTransferData",
            methodQueue_,
            std::move(adc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferData));
        factory.createObject(this->executerInstanceFileTransferExit,
            "FileTransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferExit));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_FileTransferData_block_counter>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferData,
            "FileTransferData",
            methodQueue_,
            std::move(adc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferData));
        factory.createObject(this->executerInstanceFileTransferExit,
            "FileTransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_Output_FileTransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferExit));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceFileTransferUpload.RegisterProcessingFunction(std::bind(&Svi_DiagFileTransferSkeleton::FileTransferUpload, this, std::placeholders::_1));
    executerInstanceFileTransferDelete.RegisterProcessingFunction(std::bind(&Svi_DiagFileTransferSkeleton::FileTransferDelete, this, std::placeholders::_1));
    executerInstanceFileTransferData.RegisterProcessingFunction(std::bind(&Svi_DiagFileTransferSkeleton::FileTransferData, this, std::placeholders::_1));
    executerInstanceFileTransferExit.RegisterProcessingFunction(std::bind(&Svi_DiagFileTransferSkeleton::FileTransferExit, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceFileTransferUpload);
    BaseClass::initComponent(this->executerInstanceFileTransferDelete);
    BaseClass::initComponent(this->executerInstanceFileTransferData);
    BaseClass::initComponent(this->executerInstanceFileTransferExit);
}

Svi_DiagFileTransferSkeleton::~Svi_DiagFileTransferSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceFileTransferUpload);
    BaseClass::deinitComponent(this->executerInstanceFileTransferDelete);
    BaseClass::deinitComponent(this->executerInstanceFileTransferData);
    BaseClass::deinitComponent(this->executerInstanceFileTransferExit);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Svi_DiagFileTransferSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFileTransferUpload)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFileTransferDelete)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFileTransferData)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFileTransferExit)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Svi_DiagFileTransferSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceFileTransferUpload);
    BaseClass::stopOfferComponent(this->executerInstanceFileTransferDelete);
    BaseClass::stopOfferComponent(this->executerInstanceFileTransferData);
    BaseClass::stopOfferComponent(this->executerInstanceFileTransferExit);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace transfer
} // namespace file
} // namespace diag
