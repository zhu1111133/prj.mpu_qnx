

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
 * \\file   vehiclepackagemanagement_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for VehiclePackageManagement
 *
 */
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_mapping.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_serializer.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace vpkgmgr 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetVehiclePackageManagementProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance VehiclePackageManagement_ProvidedImplicitServiceInstances
    {
        &(GetVehiclePackageManagementServiceIntfCfg()),
        0U
    };
    return VehiclePackageManagement_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for SwPackageInventory
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SwPackageInventory(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for AllowCampaign
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_AllowCampaign(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for CancelCampaign
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_CancelCampaign(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for TransferVehiclePackage
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_TransferVehiclePackage(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetCampaignHistory
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetCampaignHistory(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetUpgradeResult
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetUpgradeResult(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for Revert
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_Revert(ara::core::ErrorCode code){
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


VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

VehiclePackageManagementSkeleton::VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void VehiclePackageManagementSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetVehiclePackageManagementProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for VehiclePackageManagement Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = vehiclepackagemanagement_SD::ipcSettings;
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
        // (de-)serializers and carriers for VehiclePackageManagement SwPackageInventory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>> adc1p_SwPackageInventory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SwPackageInventory_AvailableSoftwarePackages>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwPackageInventory,
            "SwPackageInventory",
            methodQueue_,
            std::move(adc1p_SwPackageInventory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwPackageInventory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_SwPackageInventory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwPackageInventory));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehiclePackageManagement CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        // (de-)serializers and carriers for VehiclePackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferStart_SoftwarePackageName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for VehiclePackageManagement TransferVehiclePackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferVehiclePackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferVehiclePackage_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferVehiclePackage,
            "TransferVehiclePackage",
            methodQueue_,
            std::move(adc1p_TransferVehiclePackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferVehiclePackage>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferVehiclePackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferVehiclePackage));
        // (de-)serializers and carriers for VehiclePackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_blockCounter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for VehiclePackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for VehiclePackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        // (de-)serializers and carriers for VehiclePackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        // (de-)serializers and carriers for VehiclePackageManagement GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetUpgradeResult,
            "GetUpgradeResult",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpgradeResult>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetUpgradeResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpgradeResult));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        factory.createObject(this->executerInstanceRevert,
            "Revert",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevert>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Revert>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Revert));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->TransferState,
              "TransferState",
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->RequestedPackage,
              "RequestedPackage",
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = vehiclepackagemanagement_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehiclePackageManagement SwPackageInventory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>> adc1p_SwPackageInventory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SwPackageInventory_AvailableSoftwarePackages>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwPackageInventory,
            "SwPackageInventory",
            methodQueue_,
            std::move(adc1p_SwPackageInventory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwPackageInventory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_SwPackageInventory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwPackageInventory));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehiclePackageManagement CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        // (de-)serializers and carriers for VehiclePackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferStart_SoftwarePackageName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for VehiclePackageManagement TransferVehiclePackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferVehiclePackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferVehiclePackage_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferVehiclePackage,
            "TransferVehiclePackage",
            methodQueue_,
            std::move(adc1p_TransferVehiclePackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferVehiclePackage>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferVehiclePackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferVehiclePackage));
        // (de-)serializers and carriers for VehiclePackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_blockCounter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for VehiclePackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for VehiclePackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        // (de-)serializers and carriers for VehiclePackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        // (de-)serializers and carriers for VehiclePackageManagement GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetUpgradeResult,
            "GetUpgradeResult",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpgradeResult>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetUpgradeResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpgradeResult));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        factory.createObject(this->executerInstanceRevert,
            "Revert",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevert>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Revert>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Revert));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->TransferState,
              "TransferState",
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->RequestedPackage,
              "RequestedPackage",
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = vehiclepackagemanagement_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        auto& providedInstance = *(ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(providedInstance_));
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for VehiclePackageManagement SwPackageInventory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>> adc1p_SwPackageInventory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SwPackageInventory_AvailableSoftwarePackages>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwPackageInventory,
            "SwPackageInventory",
            methodQueue_,
            std::move(adc1p_SwPackageInventory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwPackageInventory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_SwPackageInventory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwPackageInventory));
        factory.createObject(this->executerInstanceAllowCampaign,
            "AllowCampaign",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputAllowCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_AllowCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_AllowCampaign));
        // (de-)serializers and carriers for VehiclePackageManagement CancelCampaign
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, bool>> adc1p_CancelCampaign(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, bool>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_CancelCampaign_DisableCampaign>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancelCampaign,
            "CancelCampaign",
            methodQueue_,
            std::move(adc1p_CancelCampaign),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancelCampaign>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_CancelCampaign>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CancelCampaign));
        factory.createObject(this->executerInstanceGetSwClusterInfo,
            "GetSwClusterInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwClusterInfo>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwClusterInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwClusterInfo));
        factory.createObject(this->executerInstanceGetSwPackages,
            "GetSwPackages",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwPackages>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetSwPackages>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwPackages));
        // (de-)serializers and carriers for VehiclePackageManagement TransferStart
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>> adc1p_TransferStart(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferStart_SoftwarePackageName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferStart,
            "TransferStart",
            methodQueue_,
            std::move(adc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferStart>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferStart>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferStart));
        // (de-)serializers and carriers for VehiclePackageManagement TransferVehiclePackage
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferVehiclePackage(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferVehiclePackage_size>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferVehiclePackage,
            "TransferVehiclePackage",
            methodQueue_,
            std::move(adc1p_TransferVehiclePackage),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferVehiclePackage>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferVehiclePackage>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferVehiclePackage));
        // (de-)serializers and carriers for VehiclePackageManagement TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_blockCounter>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>> adc2p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_data>(settings), std::move(adc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> adc3p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferData_transfer_id>(settings), std::move(adc2p_TransferData)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        // (de-)serializers and carriers for VehiclePackageManagement TransferExit
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_TransferExit(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferExit_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            std::move(adc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for VehiclePackageManagement DeleteTransfer
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_DeleteTransfer_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDeleteTransfer,
            "DeleteTransfer",
            methodQueue_,
            std::move(adc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteTransfer>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_DeleteTransfer>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteTransfer));
        // (de-)serializers and carriers for VehiclePackageManagement Cancel
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>> adc1p_Cancel(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferIdType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_Cancel_transfer_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCancel,
            "Cancel",
            methodQueue_,
            std::move(adc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCancel>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Cancel>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Cancel));
        // (de-)serializers and carriers for VehiclePackageManagement GetCampaignHistory
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>> adc1p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampLT>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>> adc2p_GetCampaignHistory(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_GetCampaignHistory_timestampGE>(settings), std::move(adc1p_GetCampaignHistory)));
        factory.createObject(this->executerInstanceGetCampaignHistory,
            "GetCampaignHistory",
            methodQueue_,
            std::move(adc2p_GetCampaignHistory),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetCampaignHistory>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetCampaignHistory>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetCampaignHistory));
        factory.createObject(this->executerInstanceGetUpgradeResult,
            "GetUpgradeResult",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetUpgradeResult>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_GetUpgradeResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetUpgradeResult));
        factory.createObject(this->executerInstanceActivate,
            "Activate",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputActivate>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Activate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Activate));
        factory.createObject(this->executerInstanceFinish,
            "Finish",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFinish>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Finish>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Finish));
        factory.createObject(this->executerInstanceRevert,
            "Revert",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRevert>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Revert>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Revert));
        factory.createObject(this->executerInstanceRollback,
            "Rollback",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRollback>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_Output_Rollback>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_Rollback));
          factory.createObject(this->SafetyConditions,
              "SafetyConditions",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyConditions>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyConditionsVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyConditionsVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyConditions>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->SafetyState,
              "SafetyState",
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_SafetyState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SafetyStatesVectorType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SafetyStatesVectorType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_SafetyState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->TransferState,
              "TransferState",
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_TransferState>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TransferStateType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<TransferStateType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_TransferState>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
          factory.createObject(this->RequestedPackage,
              "RequestedPackage",
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ISerializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Serializer_RequestedPackage>(settings)),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, SwNameVersionType>>(ara::com::UniquePtr<::com::serializer::IDeserializer<SwNameVersionType>>(std::make_unique<vehiclepackagemanagement_SD::Deserializer_RequestedPackage>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(settings)))),
              methodQueue_);
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceSwPackageInventory.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::SwPackageInventory, this, std::placeholders::_1));
    executerInstanceAllowCampaign.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::AllowCampaign, this));
    executerInstanceCancelCampaign.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::CancelCampaign, this, std::placeholders::_1));
    executerInstanceGetSwClusterInfo.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetSwClusterInfo, this));
    executerInstanceGetSwPackages.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetSwPackages, this));
    executerInstanceTransferStart.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferStart, this, std::placeholders::_1));
    executerInstanceTransferVehiclePackage.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferVehiclePackage, this, std::placeholders::_1));
    executerInstanceTransferData.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferData, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceTransferExit.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::TransferExit, this, std::placeholders::_1));
    executerInstanceDeleteTransfer.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::DeleteTransfer, this, std::placeholders::_1));
    executerInstanceCancel.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Cancel, this, std::placeholders::_1));
    executerInstanceGetCampaignHistory.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetCampaignHistory, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetUpgradeResult.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::GetUpgradeResult, this));
    executerInstanceActivate.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Activate, this));
    executerInstanceFinish.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Finish, this));
    executerInstanceRevert.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Revert, this));
    executerInstanceRollback.RegisterProcessingFunction(std::bind(&VehiclePackageManagementSkeleton::Rollback, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceSwPackageInventory);
    BaseClass::initComponent(this->executerInstanceAllowCampaign);
    BaseClass::initComponent(this->executerInstanceCancelCampaign);
    BaseClass::initComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::initComponent(this->executerInstanceGetSwPackages);
    BaseClass::initComponent(this->executerInstanceTransferStart);
    BaseClass::initComponent(this->executerInstanceTransferVehiclePackage);
    BaseClass::initComponent(this->executerInstanceTransferData);
    BaseClass::initComponent(this->executerInstanceTransferExit);
    BaseClass::initComponent(this->executerInstanceDeleteTransfer);
    BaseClass::initComponent(this->executerInstanceCancel);
    BaseClass::initComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::initComponent(this->executerInstanceGetUpgradeResult);
    BaseClass::initComponent(this->executerInstanceActivate);
    BaseClass::initComponent(this->executerInstanceFinish);
    BaseClass::initComponent(this->executerInstanceRevert);
    BaseClass::initComponent(this->executerInstanceRollback);
    BaseClass::initComponent(this->SafetyConditions);
    BaseClass::initComponent(this->SafetyState);
    BaseClass::initComponent(this->TransferState);
    BaseClass::initComponent(this->RequestedPackage);
}

VehiclePackageManagementSkeleton::~VehiclePackageManagementSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceSwPackageInventory);
    BaseClass::deinitComponent(this->executerInstanceAllowCampaign);
    BaseClass::deinitComponent(this->executerInstanceCancelCampaign);
    BaseClass::deinitComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::deinitComponent(this->executerInstanceGetSwPackages);
    BaseClass::deinitComponent(this->executerInstanceTransferStart);
    BaseClass::deinitComponent(this->executerInstanceTransferVehiclePackage);
    BaseClass::deinitComponent(this->executerInstanceTransferData);
    BaseClass::deinitComponent(this->executerInstanceTransferExit);
    BaseClass::deinitComponent(this->executerInstanceDeleteTransfer);
    BaseClass::deinitComponent(this->executerInstanceCancel);
    BaseClass::deinitComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::deinitComponent(this->executerInstanceGetUpgradeResult);
    BaseClass::deinitComponent(this->executerInstanceActivate);
    BaseClass::deinitComponent(this->executerInstanceFinish);
    BaseClass::deinitComponent(this->executerInstanceRevert);
    BaseClass::deinitComponent(this->executerInstanceRollback);
    BaseClass::deinitComponent(this->SafetyConditions);
    BaseClass::deinitComponent(this->SafetyState);
    BaseClass::deinitComponent(this->TransferState);
    BaseClass::deinitComponent(this->RequestedPackage);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> VehiclePackageManagementSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSwPackageInventory)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceAllowCampaign)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceCancelCampaign)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwPackages)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceTransferVehiclePackage)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDeleteTransfer)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetCampaignHistory)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetUpgradeResult)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceFinish)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRevert)};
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
      ara::core::Result<void> result{BaseClass::offerComponent(this->SafetyConditions)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->SafetyState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->TransferState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->RequestedPackage)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void VehiclePackageManagementSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceSwPackageInventory);
    BaseClass::stopOfferComponent(this->executerInstanceAllowCampaign);
    BaseClass::stopOfferComponent(this->executerInstanceCancelCampaign);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwClusterInfo);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwPackages);
    BaseClass::stopOfferComponent(this->executerInstanceTransferStart);
    BaseClass::stopOfferComponent(this->executerInstanceTransferVehiclePackage);
    BaseClass::stopOfferComponent(this->executerInstanceTransferData);
    BaseClass::stopOfferComponent(this->executerInstanceTransferExit);
    BaseClass::stopOfferComponent(this->executerInstanceDeleteTransfer);
    BaseClass::stopOfferComponent(this->executerInstanceCancel);
    BaseClass::stopOfferComponent(this->executerInstanceGetCampaignHistory);
    BaseClass::stopOfferComponent(this->executerInstanceGetUpgradeResult);
    BaseClass::stopOfferComponent(this->executerInstanceActivate);
    BaseClass::stopOfferComponent(this->executerInstanceFinish);
    BaseClass::stopOfferComponent(this->executerInstanceRevert);
    BaseClass::stopOfferComponent(this->executerInstanceRollback);
    BaseClass::stopOfferComponent(this->SafetyConditions);
    BaseClass::stopOfferComponent(this->SafetyState);
    BaseClass::stopOfferComponent(this->TransferState);
    BaseClass::stopOfferComponent(this->RequestedPackage);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara
