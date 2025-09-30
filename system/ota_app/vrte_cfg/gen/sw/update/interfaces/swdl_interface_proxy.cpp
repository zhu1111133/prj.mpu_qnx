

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
 * \\file   swdl_interface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Swdl_Interface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "sw/update/interfaces/swdl_interface_proxy.h"
#include "sw/update/interfaces/swdl_interface_serializer.h"
#include "sw/update/interfaces/swdl_interface_mapping.h"
#include "sw/update/interfaces/swdl_interface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace sw 
{
namespace update 
{
namespace interfaces 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSwdl_InterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Swdl_Interface_RequiredImplicitServiceInstances
    {
        &(GetSwdl_InterfaceServiceIntfCfg()),
        0U
    };
    return Swdl_Interface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode ReadDataById_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode WriteDataById_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode RoutineControl_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode TransferDataRequest_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode TransferData_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode TransferExit_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode FileTransferUpload_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode FileTransferDelete_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
Swdl_InterfaceProxy::Swdl_InterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSwdl_InterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Serializer_ReadDataById_did>(settings), std::move(asc0up)));
        factory.createObject(this->ReadDataById,
            "ReadDataById", 
            std::move(asc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_ReadDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> asc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_did>(settings), std::move(asc1p_WriteDataById)));
        factory.createObject(this->WriteDataById,
            "WriteDataById", 
            std::move(asc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_WriteDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_indata>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_ssid>(settings), std::move(asc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_routineId>(settings), std::move(asc2p_RoutineControl)));
        factory.createObject(this->RoutineControl,
            "RoutineControl", 
            std::move(asc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Deserializer_Output_RoutineControl>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RoutineControl_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_address_and_length_format>(settings), std::move(asc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data_format>(settings), std::move(asc2p_TransferDataRequest)));
        factory.createObject(this->TransferDataRequest,
            "TransferDataRequest", 
            std::move(asc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferDataRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferDataRequest_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc0up)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        factory.createObject(this->TransferExit,
            "TransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Serializer_ReadDataById_did>(settings), std::move(asc0up)));
        factory.createObject(this->ReadDataById,
            "ReadDataById", 
            std::move(asc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_ReadDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> asc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_did>(settings), std::move(asc1p_WriteDataById)));
        factory.createObject(this->WriteDataById,
            "WriteDataById", 
            std::move(asc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_WriteDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_indata>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_ssid>(settings), std::move(asc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_routineId>(settings), std::move(asc2p_RoutineControl)));
        factory.createObject(this->RoutineControl,
            "RoutineControl", 
            std::move(asc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Deserializer_Output_RoutineControl>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RoutineControl_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_address_and_length_format>(settings), std::move(asc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data_format>(settings), std::move(asc2p_TransferDataRequest)));
        factory.createObject(this->TransferDataRequest,
            "TransferDataRequest", 
            std::move(asc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferDataRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferDataRequest_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc0up)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        factory.createObject(this->TransferExit,
            "TransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = swdl_interface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Swdl_Interface ReadDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>> asc1p_ReadDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint16_t>>(std::make_unique<swdl_interface_SD::Serializer_ReadDataById_did>(settings), std::move(asc0up)));
        factory.createObject(this->ReadDataById,
            "ReadDataById", 
            std::move(asc1p_ReadDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputReadDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_ReadDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ReadDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface WriteDataById
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>> asc2p_WriteDataById(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint16_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_WriteDataById_did>(settings), std::move(asc1p_WriteDataById)));
        factory.createObject(this->WriteDataById,
            "WriteDataById", 
            std::move(asc2p_WriteDataById),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputWriteDataById>>(std::make_unique<swdl_interface_SD::Deserializer_Output_WriteDataById>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(WriteDataById_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface RoutineControl
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_indata>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_ssid>(settings), std::move(asc1p_RoutineControl)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_RoutineControl(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint16_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_RoutineControl_routineId>(settings), std::move(asc2p_RoutineControl)));
        factory.createObject(this->RoutineControl,
            "RoutineControl", 
            std::move(asc3p_RoutineControl),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRoutineControl>>(std::make_unique<swdl_interface_SD::Deserializer_Output_RoutineControl>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RoutineControl_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferDataRequest
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>> asc2p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_address_and_length_format>(settings), std::move(asc1p_TransferDataRequest)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>> asc3p_TransferDataRequest(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, uint8_t, uint8_t, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferDataRequest_data_format>(settings), std::move(asc2p_TransferDataRequest)));
        factory.createObject(this->TransferDataRequest,
            "TransferDataRequest", 
            std::move(asc3p_TransferDataRequest),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferDataRequest>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferDataRequest>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferDataRequest_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, sw::update::interfaces::VectorUint8Type>>(std::make_unique<swdl_interface_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc0up)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc1p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        factory.createObject(this->TransferExit,
            "TransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<swdl_interface_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode));
        // (de-)serializers and carriers for Swdl_Interface FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Swdl_Interface FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<swdl_interface_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<swdl_interface_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->ReadDataById);
    BaseClass::initComponent(this->WriteDataById);
    BaseClass::initComponent(this->RoutineControl);
    BaseClass::initComponent(this->TransferDataRequest);
    BaseClass::initComponent(this->TransferData);
    BaseClass::initComponent(this->TransferExit);
    BaseClass::initComponent(this->FileTransferUpload);
    BaseClass::initComponent(this->FileTransferDelete);
}

Swdl_InterfaceProxy::~Swdl_InterfaceProxy()
{
    BaseClass::deinitComponent(this->ReadDataById);
    BaseClass::deinitComponent(this->WriteDataById);
    BaseClass::deinitComponent(this->RoutineControl);
    BaseClass::deinitComponent(this->TransferDataRequest);
    BaseClass::deinitComponent(this->TransferData);
    BaseClass::deinitComponent(this->TransferExit);
    BaseClass::deinitComponent(this->FileTransferUpload);
    BaseClass::deinitComponent(this->FileTransferDelete);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Swdl_InterfaceProxy::HandleType>>
Swdl_InterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSwdl_InterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Swdl_InterfaceProxy::HandleType>>
Swdl_InterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "sw.update.Interfaces.Swdl_Interface");
}

ara::core::Result<ara::com::FindServiceHandle> Swdl_InterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<Swdl_InterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSwdl_InterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Swdl_InterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<Swdl_InterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "sw.update.Interfaces.Swdl_Interface");
}

} // namespace proxy
} // namespace interfaces
} // namespace update
} // namespace sw
