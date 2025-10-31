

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
 * \\file   packagemanagement_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for PackageManagement
 *
 */
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "ara/ucm/pkgmgr/packagemanagement_mapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_serializer.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetPackageManagementProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance PackageManagement_ProvidedImplicitServiceInstances
    {
        &(GetPackageManagementServiceIntfCfg()),
        0U
    };
    return PackageManagement_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for GetId
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetId(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for Finish
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_Finish(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for Cancel
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_Cancel(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for Rollback
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_Rollback(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for Activate
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_Activate(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for TransferStart
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_TransferStart(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for TransferData
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_TransferData(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for TransferExit
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_TransferExit(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for ProcessSwPackage
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ProcessSwPackage(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwProcessProgress
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwProcessProgress(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwClusterChangeInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwClusterChangeInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DeleteTransfer
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DeleteTransfer(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwClusterInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwClusterInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwClusterDescription
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwClusterDescription(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwPackages
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwPackages(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RevertProcessedSwPackages
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RevertProcessedSwPackages(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetHistory
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetHistory(ara::core::ErrorCode code){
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


PackageManagementSkeleton::PackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

PackageManagementSkeleton::PackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

PackageManagementSkeleton::PackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void PackageManagementSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetPackageManagementProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for PackageManagement Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::implicit::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetId,
            "GetId",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetId>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetId));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        // (de-)serializers and carriers for PackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        // (de-)serializers and carriers for PackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferStart_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for PackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_block_counter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for PackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_ProcessSwPackage_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceProcessSwPackage,
            "ProcessSwPackage",
            methodQueue_,
            std::move(adc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Serializer_Output_ProcessSwPackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ProcessSwPackage));
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_GetSwProcessProgress_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            std::move(adc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterChangeInfo));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        factory.createObject(this->executerInstanceRevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RevertProcessedSwPackages));
        // (de-)serializers and carriers for PackageManagement GetHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampGE>(settings), std::move(adc1p_GetHistory)));
        factory.createObject(this->executerInstanceGetHistory,
            "GetHistory",
            methodQueue_,
            std::move(adc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHistory));
          factory.createObject(this->CurrentStatus,
              "CurrentStatus",
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetId,
            "GetId",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetId>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetId));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        // (de-)serializers and carriers for PackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        // (de-)serializers and carriers for PackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferStart_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for PackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_block_counter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for PackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_ProcessSwPackage_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceProcessSwPackage,
            "ProcessSwPackage",
            methodQueue_,
            std::move(adc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Serializer_Output_ProcessSwPackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ProcessSwPackage));
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_GetSwProcessProgress_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            std::move(adc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterChangeInfo));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        factory.createObject(this->executerInstanceRevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RevertProcessedSwPackages));
        // (de-)serializers and carriers for PackageManagement GetHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampGE>(settings), std::move(adc1p_GetHistory)));
        factory.createObject(this->executerInstanceGetHistory,
            "GetHistory",
            methodQueue_,
            std::move(adc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHistory));
          factory.createObject(this->CurrentStatus,
              "CurrentStatus",
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(providedInstance_));
        
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetId,
            "GetId",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetId>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetId));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        // (de-)serializers and carriers for PackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        // (de-)serializers and carriers for PackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferStart_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for PackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_block_counter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for PackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_ProcessSwPackage_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceProcessSwPackage,
            "ProcessSwPackage",
            methodQueue_,
            std::move(adc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Serializer_Output_ProcessSwPackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ProcessSwPackage));
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_GetSwProcessProgress_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetSwProcessProgress,
            "GetSwProcessProgress",
            methodQueue_,
            std::move(adc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwProcessProgress>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwProcessProgress));
        factory.createObject(this->executerInstanceGetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterChangeInfo));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwClusterDescription,
            "GetSwClusterDescription",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwClusterDescription>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterDescription));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        factory.createObject(this->executerInstanceRevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Serializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RevertProcessedSwPackages));
        // (de-)serializers and carriers for PackageManagement GetHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Deserializer_GetHistory_timestampGE>(settings), std::move(adc1p_GetHistory)));
        factory.createObject(this->executerInstanceGetHistory,
            "GetHistory",
            methodQueue_,
            std::move(adc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Serializer_Output_GetHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetHistory));
          factory.createObject(this->CurrentStatus,
              "CurrentStatus",
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceGetId.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetId, this));
    executerInstanceFinish.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Finish, this));
    executerInstanceCancel.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Cancel, this, std::placeholders::_1));
    executerInstanceRollback.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Rollback, this));
    executerInstanceActivate.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::Activate, this));
    executerInstanceTransferStart.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferStart, this, std::placeholders::_1));
    executerInstanceTransferData.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferData, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceTransferExit.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::TransferExit, this, std::placeholders::_1));
    executerInstanceProcessSwPackage.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::ProcessSwPackage, this, std::placeholders::_1));
    executerInstanceGetSwProcessProgress.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwProcessProgress, this, std::placeholders::_1));
    executerInstanceGetSwClusterChangeInfo.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterChangeInfo, this));
    executerInstanceDeleteTransfer.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::DeleteTransfer, this, std::placeholders::_1));
    executerInstanceGetSwClusterInfo.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterInfo, this));
    executerInstanceGetSwClusterDescription.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwClusterDescription, this));
    executerInstanceGetSwPackages.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetSwPackages, this));
    executerInstanceRevertProcessedSwPackages.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::RevertProcessedSwPackages, this));
    executerInstanceGetHistory.RegisterProcessingFunction(std::bind(&PackageManagementSkeleton::GetHistory, this, std::placeholders::_1, std::placeholders::_2));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceGetId);
    BaseClass::initComponent(this->executerInstanceFinish);
    BaseClass::initComponent(this->executerInstanceCancel);
    BaseClass::initComponent(this->executerInstanceRollback);
    BaseClass::initComponent(this->executerInstanceActivate);
    BaseClass::initComponent(this->executerInstanceTransferStart);
    BaseClass::initComponent(this->executerInstanceTransferData);
    BaseClass::initComponent(this->executerInstanceTransferExit);
    BaseClass::initComponent(this->executerInstanceProcessSwPackage);
    BaseClass::initComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::initComponent(this->executerInstanceGetSwClusterChangeInfo);
    BaseClass::initComponent(this->executerInstanceDeleteTransfer);
    BaseClass::initComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::initComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::initComponent(this->executerInstanceGetSwPackages);
    BaseClass::initComponent(this->executerInstanceRevertProcessedSwPackages);
    BaseClass::initComponent(this->executerInstanceGetHistory);
    BaseClass::initComponent(this->CurrentStatus);
}

PackageManagementSkeleton::~PackageManagementSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceGetId);
    BaseClass::deinitComponent(this->executerInstanceFinish);
    BaseClass::deinitComponent(this->executerInstanceCancel);
    BaseClass::deinitComponent(this->executerInstanceRollback);
    BaseClass::deinitComponent(this->executerInstanceActivate);
    BaseClass::deinitComponent(this->executerInstanceTransferStart);
    BaseClass::deinitComponent(this->executerInstanceTransferData);
    BaseClass::deinitComponent(this->executerInstanceTransferExit);
    BaseClass::deinitComponent(this->executerInstanceProcessSwPackage);
    BaseClass::deinitComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::deinitComponent(this->executerInstanceGetSwClusterChangeInfo);
    BaseClass::deinitComponent(this->executerInstanceDeleteTransfer);
    BaseClass::deinitComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::deinitComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::deinitComponent(this->executerInstanceGetSwPackages);
    BaseClass::deinitComponent(this->executerInstanceRevertProcessedSwPackages);
    BaseClass::deinitComponent(this->executerInstanceGetHistory);
    BaseClass::deinitComponent(this->CurrentStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> PackageManagementSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetId)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFinish)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceCancel)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRollback)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceActivate)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceTransferStart)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceTransferData)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceTransferExit)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceProcessSwPackage)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwProcessProgress)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwClusterChangeInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDeleteTransfer)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwClusterInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwClusterDescription)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwPackages)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRevertProcessedSwPackages)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetHistory)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->CurrentStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void PackageManagementSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceGetId);
    BaseClass::stopOfferComponent(this->executerInstanceFinish);
    BaseClass::stopOfferComponent(this->executerInstanceCancel);
    BaseClass::stopOfferComponent(this->executerInstanceRollback);
    BaseClass::stopOfferComponent(this->executerInstanceActivate);
    BaseClass::stopOfferComponent(this->executerInstanceTransferStart);
    BaseClass::stopOfferComponent(this->executerInstanceTransferData);
    BaseClass::stopOfferComponent(this->executerInstanceTransferExit);
    BaseClass::stopOfferComponent(this->executerInstanceProcessSwPackage);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwProcessProgress);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwClusterChangeInfo);
    BaseClass::stopOfferComponent(this->executerInstanceDeleteTransfer);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwClusterDescription);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwPackages);
    BaseClass::stopOfferComponent(this->executerInstanceRevertProcessedSwPackages);
    BaseClass::stopOfferComponent(this->executerInstanceGetHistory);
    BaseClass::stopOfferComponent(this->CurrentStatus);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
