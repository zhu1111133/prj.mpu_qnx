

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
 * \\file   packagemanagement_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for PackageManagement
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_serializer.h"
#include "ara/ucm/pkgmgr/packagemanagement_mapping.h"
#include "ara/ucm/pkgmgr/packagemanagement_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace ara 
{
namespace ucm 
{
namespace pkgmgr 
{
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetPackageManagementRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance PackageManagement_RequiredImplicitServiceInstances
    {
        &(GetPackageManagementServiceIntfCfg()),
        0U
    };
    return PackageManagement_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode GetId_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode Finish_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode Cancel_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode Rollback_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode Activate_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode TransferStart_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode ProcessSwPackage_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwProcessProgress_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwClusterChangeInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode DeleteTransfer_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwClusterInfo_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwClusterDescription_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetSwPackages_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode RevertProcessedSwPackages_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
static inline ara::core::ErrorCode GetHistory_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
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
PackageManagementProxy::PackageManagementProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPackageManagementRequiredImplicitServiceInstances()};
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
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::implicit::RequiredServiceInstance*>(requiredInstance));
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetId,
            "GetId",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetId>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetId_ResolveErrorCode));
        factory.createObject(this->Finish,
            "Finish",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Finish>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Finish_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement Cancel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_Cancel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_Cancel_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->Cancel,
            "Cancel", 
            std::move(asc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Cancel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Cancel_ResolveErrorCode),
            false);
        factory.createObject(this->Rollback,
            "Rollback",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Rollback>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Rollback_ResolveErrorCode));
        factory.createObject(this->Activate,
            "Activate",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Activate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Activate_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement TransferStart
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferStart(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferStart_size>(settings), std::move(asc0up)));
        factory.createObject(this->TransferStart,
            "TransferStart", 
            std::move(asc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferStart>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferStart_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_block_counter>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>> asc2p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> asc3p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_id>(settings), std::move(asc2p_TransferData)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferExit
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_TransferExit(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_TransferExit_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->TransferExit,
            "TransferExit", 
            std::move(asc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_ProcessSwPackage_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->ProcessSwPackage,
            "ProcessSwPackage", 
            std::move(asc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Deserializer_Output_ProcessSwPackage>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ProcessSwPackage_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_GetSwProcessProgress_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress", 
            std::move(asc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterChangeInfo_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_DeleteTransfer_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteTransfer,
            "DeleteTransfer", 
            std::move(asc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Deserializer_Output_DeleteTransfer>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteTransfer_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterInfo,
            "GetSwClusterInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterInfo_ResolveErrorCode));
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackages,
            "GetSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackages_ResolveErrorCode));
        factory.createObject(this->RevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RevertProcessedSwPackages_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement GetHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampGE>(settings), std::move(asc1p_GetHistory)));
        factory.createObject(this->GetHistory,
            "GetHistory", 
            std::move(asc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHistory_ResolveErrorCode),
            false);
        factory.createObject(this->CurrentStatus,
            "CurrentStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::ipc::RequiredServiceInstance*>(requiredInstance));
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetId,
            "GetId",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetId>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetId_ResolveErrorCode));
        factory.createObject(this->Finish,
            "Finish",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Finish>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Finish_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement Cancel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_Cancel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_Cancel_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->Cancel,
            "Cancel", 
            std::move(asc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Cancel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Cancel_ResolveErrorCode),
            false);
        factory.createObject(this->Rollback,
            "Rollback",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Rollback>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Rollback_ResolveErrorCode));
        factory.createObject(this->Activate,
            "Activate",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Activate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Activate_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement TransferStart
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferStart(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferStart_size>(settings), std::move(asc0up)));
        factory.createObject(this->TransferStart,
            "TransferStart", 
            std::move(asc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferStart>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferStart_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_block_counter>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>> asc2p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> asc3p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_id>(settings), std::move(asc2p_TransferData)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferExit
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_TransferExit(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_TransferExit_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->TransferExit,
            "TransferExit", 
            std::move(asc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_ProcessSwPackage_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->ProcessSwPackage,
            "ProcessSwPackage", 
            std::move(asc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Deserializer_Output_ProcessSwPackage>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ProcessSwPackage_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_GetSwProcessProgress_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress", 
            std::move(asc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterChangeInfo_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_DeleteTransfer_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteTransfer,
            "DeleteTransfer", 
            std::move(asc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Deserializer_Output_DeleteTransfer>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteTransfer_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterInfo,
            "GetSwClusterInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterInfo_ResolveErrorCode));
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackages,
            "GetSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackages_ResolveErrorCode));
        factory.createObject(this->RevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RevertProcessedSwPackages_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement GetHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampGE>(settings), std::move(asc1p_GetHistory)));
        factory.createObject(this->GetHistory,
            "GetHistory", 
            std::move(asc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHistory_ResolveErrorCode),
            false);
        factory.createObject(this->CurrentStatus,
            "CurrentStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = packagemanagement_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        //auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        auto& instance = *(ara::core::get<const ::com::config::someip::RequiredServiceInstance*>(requiredInstance));
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{instance};
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        factory.createObject(this->GetId,
            "GetId",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetId>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetId>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetId_ResolveErrorCode));
        factory.createObject(this->Finish,
            "Finish",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputFinish>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Finish>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Finish_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement Cancel
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_Cancel(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_Cancel_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->Cancel,
            "Cancel", 
            std::move(asc1p_Cancel),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputCancel>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Cancel>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Cancel_ResolveErrorCode),
            false);
        factory.createObject(this->Rollback,
            "Rollback",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRollback>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Rollback>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Rollback_ResolveErrorCode));
        factory.createObject(this->Activate,
            "Activate",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputActivate>>(std::make_unique<packagemanagement_SD::Deserializer_Output_Activate>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(Activate_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement TransferStart
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferStart(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferStart_size>(settings), std::move(asc0up)));
        factory.createObject(this->TransferStart,
            "TransferStart", 
            std::move(asc1p_TransferStart),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferStart>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferStart>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferStart_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferData
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_block_counter>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>> asc2p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_data>(settings), std::move(asc1p_TransferData)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>> asc3p_TransferData(std::make_unique<::com::serializer::ArgumentSerializerCarrier<3, TransferIdType, ByteVectorType, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_TransferData_transfer_id>(settings), std::move(asc2p_TransferData)));
        factory.createObject(this->TransferData,
            "TransferData", 
            std::move(asc3p_TransferData),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferData>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferData>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferData_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement TransferExit
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_TransferExit(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_TransferExit_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->TransferExit,
            "TransferExit", 
            std::move(asc1p_TransferExit),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputTransferExit>>(std::make_unique<packagemanagement_SD::Deserializer_Output_TransferExit>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(TransferExit_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement ProcessSwPackage
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_ProcessSwPackage(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_ProcessSwPackage_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->ProcessSwPackage,
            "ProcessSwPackage", 
            std::move(asc1p_ProcessSwPackage),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputProcessSwPackage>>(std::make_unique<packagemanagement_SD::Deserializer_Output_ProcessSwPackage>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(ProcessSwPackage_ResolveErrorCode),
            false);
        // (de-)serializers and carriers for PackageManagement GetSwProcessProgress
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_GetSwProcessProgress(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_GetSwProcessProgress_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->GetSwProcessProgress,
            "GetSwProcessProgress", 
            std::move(asc1p_GetSwProcessProgress),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwProcessProgress>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwProcessProgress>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwProcessProgress_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterChangeInfo,
            "GetSwClusterChangeInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterChangeInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterChangeInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterChangeInfo_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement DeleteTransfer
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>> asc1p_DeleteTransfer(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, TransferIdType>>(std::make_unique<packagemanagement_SD::Serializer_DeleteTransfer_transfer_id>(settings), std::move(asc0up)));
        factory.createObject(this->DeleteTransfer,
            "DeleteTransfer", 
            std::move(asc1p_DeleteTransfer),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputDeleteTransfer>>(std::make_unique<packagemanagement_SD::Deserializer_Output_DeleteTransfer>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(DeleteTransfer_ResolveErrorCode),
            false);
        factory.createObject(this->GetSwClusterInfo,
            "GetSwClusterInfo",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterInfo>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterInfo>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterInfo_ResolveErrorCode));
        factory.createObject(this->GetSwClusterDescription,
            "GetSwClusterDescription",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwClusterDescription>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwClusterDescription>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwClusterDescription_ResolveErrorCode));
        factory.createObject(this->GetSwPackages,
            "GetSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetSwPackages_ResolveErrorCode));
        factory.createObject(this->RevertProcessedSwPackages,
            "RevertProcessedSwPackages",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputRevertProcessedSwPackages>>(std::make_unique<packagemanagement_SD::Deserializer_Output_RevertProcessedSwPackages>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(RevertProcessedSwPackages_ResolveErrorCode));
        // (de-)serializers and carriers for PackageManagement GetHistory
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>> asc1p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampLT>(settings), std::move(asc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>> asc2p_GetHistory(std::make_unique<::com::serializer::ArgumentSerializerCarrier<2, uint64_t, uint64_t>>(std::make_unique<packagemanagement_SD::Serializer_GetHistory_timestampGE>(settings), std::move(asc1p_GetHistory)));
        factory.createObject(this->GetHistory,
            "GetHistory", 
            std::move(asc2p_GetHistory),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputGetHistory>>(std::make_unique<packagemanagement_SD::Deserializer_Output_GetHistory>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(GetHistory_ResolveErrorCode),
            false);
        factory.createObject(this->CurrentStatus,
            "CurrentStatus",
            ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::IDeserializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Deserializer_CurrentStatus>(settings)),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, PackageManagerStatusType>>(ara::com::UniquePtr<::com::serializer::ISerializer<PackageManagerStatusType>>(std::make_unique<packagemanagement_SD::Serializer_CurrentStatus>(settings)), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->GetId);
    BaseClass::initComponent(this->Finish);
    BaseClass::initComponent(this->Cancel);
    BaseClass::initComponent(this->Rollback);
    BaseClass::initComponent(this->Activate);
    BaseClass::initComponent(this->TransferStart);
    BaseClass::initComponent(this->TransferData);
    BaseClass::initComponent(this->TransferExit);
    BaseClass::initComponent(this->ProcessSwPackage);
    BaseClass::initComponent(this->GetSwProcessProgress);
    BaseClass::initComponent(this->GetSwClusterChangeInfo);
    BaseClass::initComponent(this->DeleteTransfer);
    BaseClass::initComponent(this->GetSwClusterInfo);
    BaseClass::initComponent(this->GetSwClusterDescription);
    BaseClass::initComponent(this->GetSwPackages);
    BaseClass::initComponent(this->RevertProcessedSwPackages);
    BaseClass::initComponent(this->GetHistory);
    BaseClass::initComponent(this->CurrentStatus);
}

PackageManagementProxy::~PackageManagementProxy()
{
    BaseClass::deinitComponent(this->GetId);
    BaseClass::deinitComponent(this->Finish);
    BaseClass::deinitComponent(this->Cancel);
    BaseClass::deinitComponent(this->Rollback);
    BaseClass::deinitComponent(this->Activate);
    BaseClass::deinitComponent(this->TransferStart);
    BaseClass::deinitComponent(this->TransferData);
    BaseClass::deinitComponent(this->TransferExit);
    BaseClass::deinitComponent(this->ProcessSwPackage);
    BaseClass::deinitComponent(this->GetSwProcessProgress);
    BaseClass::deinitComponent(this->GetSwClusterChangeInfo);
    BaseClass::deinitComponent(this->DeleteTransfer);
    BaseClass::deinitComponent(this->GetSwClusterInfo);
    BaseClass::deinitComponent(this->GetSwClusterDescription);
    BaseClass::deinitComponent(this->GetSwPackages);
    BaseClass::deinitComponent(this->RevertProcessedSwPackages);
    BaseClass::deinitComponent(this->GetHistory);
    BaseClass::deinitComponent(this->CurrentStatus);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>
PackageManagementProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPackageManagementRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>
PackageManagementProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "ara.ucm.pkgmgr.PackageManagement");
}

ara::core::Result<ara::com::FindServiceHandle> PackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetPackageManagementRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> PackageManagementProxy::StartFindService(
    ara::com::FindServiceHandler<PackageManagementProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "ara.ucm.pkgmgr.PackageManagement");
}

} // namespace proxy
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
