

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
 * \\file   swdl_interface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for Swdl_Interface
 *
 */
#include "sw/update/interfaces/swdl_interface_skeleton.h"
#include "sw/update/interfaces/swdl_interface_mapping.h"
#include "sw/update/interfaces/swdl_interface_serializer.h"
#include "sw/update/interfaces/swdl_interface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace sw 
{
namespace update 
{
namespace interfaces 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetSwdl_InterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance Swdl_Interface_ProvidedImplicitServiceInstances
    {
        &(GetSwdl_InterfaceServiceIntfCfg()),
        0U
    };
    return Swdl_Interface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for ReadDataById
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ReadDataById(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for WriteDataById
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_WriteDataById(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RoutineControl
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RoutineControl(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for TransferDataRequest
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_TransferDataRequest(ara::core::ErrorCode code){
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


Swdl_InterfaceSkeleton::Swdl_InterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

Swdl_InterfaceSkeleton::Swdl_InterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

Swdl_InterfaceSkeleton::Swdl_InterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void Swdl_InterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetSwdl_InterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for Swdl_Interface Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Deserializer_ReadDataById_did>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadDataById,
            "ReadDataById",
            methodQueue_,
            std::move(adc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_ReadDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadDataById));
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> adc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_did>(settings), std::move(adc1p_WriteDataById)));
        factory.createObject(this->executerInstanceWriteDataById,
            "WriteDataById",
            methodQueue_,
            std::move(adc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_WriteDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteDataById));
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_indata>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_ssid>(settings), std::move(adc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_routineId>(settings), std::move(adc2p_RoutineControl)));
        factory.createObject(this->executerInstanceRoutineControl,
            "RoutineControl",
            methodQueue_,
            std::move(adc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Serializer_Output_RoutineControl>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RoutineControl));
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_address_and_length_format>(settings), std::move(adc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data_format>(settings), std::move(adc2p_TransferDataRequest)));
        factory.createObject(this->executerInstanceTransferDataRequest,
            "TransferDataRequest",
            methodQueue_,
            std::move(adc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferDataRequest>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferDataRequest));
        // (de-)serializers and carriers for Swdl_Interface TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Deserializer_ReadDataById_did>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadDataById,
            "ReadDataById",
            methodQueue_,
            std::move(adc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_ReadDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadDataById));
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> adc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_did>(settings), std::move(adc1p_WriteDataById)));
        factory.createObject(this->executerInstanceWriteDataById,
            "WriteDataById",
            methodQueue_,
            std::move(adc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_WriteDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteDataById));
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_indata>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_ssid>(settings), std::move(adc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_routineId>(settings), std::move(adc2p_RoutineControl)));
        factory.createObject(this->executerInstanceRoutineControl,
            "RoutineControl",
            methodQueue_,
            std::move(adc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Serializer_Output_RoutineControl>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RoutineControl));
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_address_and_length_format>(settings), std::move(adc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data_format>(settings), std::move(adc2p_TransferDataRequest)));
        factory.createObject(this->executerInstanceTransferDataRequest,
            "TransferDataRequest",
            methodQueue_,
            std::move(adc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferDataRequest>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferDataRequest));
        // (de-)serializers and carriers for Swdl_Interface TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Deserializer_ReadDataById_did>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadDataById,
            "ReadDataById",
            methodQueue_,
            std::move(adc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_ReadDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadDataById));
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> adc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_WriteDataById_did>(settings), std::move(adc1p_WriteDataById)));
        factory.createObject(this->executerInstanceWriteDataById,
            "WriteDataById",
            methodQueue_,
            std::move(adc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Serializer_Output_WriteDataById>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteDataById));
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_indata>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_ssid>(settings), std::move(adc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_RoutineControl_routineId>(settings), std::move(adc2p_RoutineControl)));
        factory.createObject(this->executerInstanceRoutineControl,
            "RoutineControl",
            methodQueue_,
            std::move(adc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Serializer_Output_RoutineControl>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RoutineControl));
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> adc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_address_and_length_format>(settings), std::move(adc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> adc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferDataRequest_data_format>(settings), std::move(adc2p_TransferDataRequest)));
        factory.createObject(this->executerInstanceTransferDataRequest,
            "TransferDataRequest",
            methodQueue_,
            std::move(adc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferDataRequest>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferDataRequest));
        // (de-)serializers and carriers for Swdl_Interface TransferData
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>> adc1p_TransferData(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Deserializer_TransferData_transfer_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceTransferData,
            "TransferData",
            methodQueue_,
            std::move(adc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferData>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferData));
        factory.createObject(this->executerInstanceTransferExit,
            "TransferExit",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Serializer_Output_TransferExit>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_TransferExit));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferUpload_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferUpload,
            "FileTransferUpload",
            methodQueue_,
            std::move(adc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferUpload>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferUpload));
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Deserializer_FileTransferDelete_filePath>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceFileTransferDelete,
            "FileTransferDelete",
            methodQueue_,
            std::move(adc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Serializer_Output_FileTransferDelete>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_FileTransferDelete));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceReadDataById.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::ReadDataById, this, std::placeholders::_1));
    executerInstanceWriteDataById.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::WriteDataById, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceRoutineControl.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::RoutineControl, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceTransferDataRequest.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::TransferDataRequest, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceTransferData.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::TransferData, this, std::placeholders::_1));
    executerInstanceTransferExit.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::TransferExit, this));
    executerInstanceFileTransferUpload.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::FileTransferUpload, this, std::placeholders::_1));
    executerInstanceFileTransferDelete.RegisterProcessingFunction(std::bind(&Swdl_InterfaceSkeleton::FileTransferDelete, this, std::placeholders::_1));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceReadDataById);
    BaseClass::initComponent(this->executerInstanceWriteDataById);
    BaseClass::initComponent(this->executerInstanceRoutineControl);
    BaseClass::initComponent(this->executerInstanceTransferDataRequest);
    BaseClass::initComponent(this->executerInstanceTransferData);
    BaseClass::initComponent(this->executerInstanceTransferExit);
    BaseClass::initComponent(this->executerInstanceFileTransferUpload);
    BaseClass::initComponent(this->executerInstanceFileTransferDelete);
}

Swdl_InterfaceSkeleton::~Swdl_InterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceReadDataById);
    BaseClass::deinitComponent(this->executerInstanceWriteDataById);
    BaseClass::deinitComponent(this->executerInstanceRoutineControl);
    BaseClass::deinitComponent(this->executerInstanceTransferDataRequest);
    BaseClass::deinitComponent(this->executerInstanceTransferData);
    BaseClass::deinitComponent(this->executerInstanceTransferExit);
    BaseClass::deinitComponent(this->executerInstanceFileTransferUpload);
    BaseClass::deinitComponent(this->executerInstanceFileTransferDelete);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> Swdl_InterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceReadDataById)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceWriteDataById)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRoutineControl)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceTransferDataRequest)};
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

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void Swdl_InterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceReadDataById);
    BaseClass::stopOfferComponent(this->executerInstanceWriteDataById);
    BaseClass::stopOfferComponent(this->executerInstanceRoutineControl);
    BaseClass::stopOfferComponent(this->executerInstanceTransferDataRequest);
    BaseClass::stopOfferComponent(this->executerInstanceTransferData);
    BaseClass::stopOfferComponent(this->executerInstanceTransferExit);
    BaseClass::stopOfferComponent(this->executerInstanceFileTransferUpload);
    BaseClass::stopOfferComponent(this->executerInstanceFileTransferDelete);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace interfaces
} // namespace update
} // namespace sw
