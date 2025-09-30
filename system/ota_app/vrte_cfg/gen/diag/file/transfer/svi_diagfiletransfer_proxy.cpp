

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
 * \\file   svi_diagfiletransfer_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for Svi_DiagFileTransfer
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "diag/file/transfer/svi_diagfiletransfer_proxy.h"
#include "diag/file/transfer/svi_diagfiletransfer_serializer.h"
#include "diag/file/transfer/svi_diagfiletransfer_mapping.h"
#include "diag/file/transfer/svi_diagfiletransfer_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace diag 
{
namespace file 
{
namespace transfer 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetSvi_DiagFileTransferRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance Svi_DiagFileTransfer_RequiredImplicitServiceInstances
    {
        &(GetSvi_DiagFileTransferServiceIntfCfg()),
        0U
    };
    return Svi_DiagFileTransfer_RequiredImplicitServiceInstances;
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

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode FileTransferData_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode FileTransferExit_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
Svi_DiagFileTransferProxy::Svi_DiagFileTransferProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_DiagFileTransferRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::ipcSettings;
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
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferData_block_counter>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferData,
            "FileTransferData", 
            std::move(asc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferData_ResolveErrorCode),
            false);
        factory.createObject(this->FileTransferExit,
            "FileTransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferExit_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferData_block_counter>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferData,
            "FileTransferData", 
            std::move(asc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferData_ResolveErrorCode),
            false);
        factory.createObject(this->FileTransferExit,
            "FileTransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferExit_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = svi_diagfiletransfer_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferUpload
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferUpload(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferUpload_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferUpload,
            "FileTransferUpload", 
            std::move(asc1p_FileTransferUpload),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferUpload>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferUpload>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferUpload_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferDelete
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_FileTransferDelete(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferDelete_filePath>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferDelete,
            "FileTransferDelete", 
            std::move(asc1p_FileTransferDelete),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferDelete>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferDelete>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferDelete_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for Svi_DiagFileTransfer FileTransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_FileTransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<svi_diagfiletransfer_SD::Serializer_FileTransferData_block_counter>(settings), std::move(asc0up)));
        factory.createObject(this->FileTransferData,
            "FileTransferData", 
            std::move(asc1p_FileTransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferData>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferData_ResolveErrorCode),
            false);
        factory.createObject(this->FileTransferExit,
            "FileTransferExit",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFileTransferExit>>(std::make_unique<svi_diagfiletransfer_SD::Deserializer_Output_FileTransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(FileTransferExit_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->FileTransferUpload);
    BaseClass::initComponent(this->FileTransferDelete);
    BaseClass::initComponent(this->FileTransferData);
    BaseClass::initComponent(this->FileTransferExit);
}

Svi_DiagFileTransferProxy::~Svi_DiagFileTransferProxy()
{
    BaseClass::deinitComponent(this->FileTransferUpload);
    BaseClass::deinitComponent(this->FileTransferDelete);
    BaseClass::deinitComponent(this->FileTransferData);
    BaseClass::deinitComponent(this->FileTransferExit);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_DiagFileTransferProxy::HandleType>>
Svi_DiagFileTransferProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_DiagFileTransferRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<Svi_DiagFileTransferProxy::HandleType>>
Svi_DiagFileTransferProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "diag.file.transfer.Svi_DiagFileTransfer");
}

ara::core::Result<ara::com::FindServiceHandle> Svi_DiagFileTransferProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_DiagFileTransferProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetSvi_DiagFileTransferRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> Svi_DiagFileTransferProxy::StartFindService(
    ara::com::FindServiceHandler<Svi_DiagFileTransferProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "diag.file.transfer.Svi_DiagFileTransfer");
}

} // namespace proxy
} // namespace transfer
} // namespace file
} // namespace diag
