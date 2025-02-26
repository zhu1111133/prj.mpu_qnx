//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef IKEYSTORAGEPROVIDER_HPP
#define IKEYSTORAGEPROVIDER_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/common/serializable.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "KeyStorageProviderHandles.hpp"

#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{

///	@brief Interface class for Key Storage Provider
/// @details APIs are exposed to the user via the IKeyStorageProvider interface.

class IKeyStorageProvider
{
public:
    using Sptr = std::shared_ptr<IKeyStorageProvider>;
    struct CryptoObjectContainerProps
    {
        // Determines the Persistant and runtime handling of the key
        ksp::KeyDeploymentType DeploymentType{ksp::KeyDeploymentType::DEFAULT};

        // Defines the Encoding format of the key
        ksp::CryptoMaterialEncodingFormat Format{
            ksp::CryptoMaterialEncodingFormat::UNDEFINED};

        // The provider instance with which the content is associated with
        ara::crypto::ipc::crypto_providers::CryptoProviderId TargetProvider{ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED};

        // Place holder for additional info
        std::shared_ptr<void> CustomInfo{nullptr};
    };

    struct CryptoMaterialContentPropertiesType : public ara::crypto::keys::KeySlotContentProps
    {
        // status of the session state
        bool mIsSession{false};

        // status of the exportable state
        bool mIsExportable{false};

        // Embed the accompanying container properties 
        CryptoObjectContainerProps ContainerProps;

        // Size of the space occupied by the content in memory
        size_t PayLoadSize{0};
    };

    // The datatype to hold any crypto object
    using CryptoObjectData = std::vector<std::uint8_t>;

    // Structure defines the object content which is acombination of content properties and data
    struct CryptoObject
    {
        CryptoMaterialContentPropertiesType Props;
        CryptoObjectData Data;
    };

    using CryptoMaterialDataType = ara::core::Span<const std::uint8_t>;

    virtual ~IKeyStorageProvider() = default;

    // Internal need
    virtual ara::core::Result<void>
    LoadAllKeySlots(ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle) = 0;

    // AR KeyStorageProvider
    virtual ara::core::Result<KeySlotHandleType>
    LoadKeySlot(const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid) = 0;

    // AR KeySlot usage
    virtual ara::core::Result<IOInterfaceHandleType> OpenKeySlot(const KeySlotHandleType& keySlot,
                                                                 bool subscribeForUpdates = false,
                                                                 bool writeable = false) = 0;
    virtual void ReleaseKeySlotObject(const KeySlotHandleType& keySlot) = 0;

    virtual ara::core::Result<bool> IsKeySlotEmpty(const KeySlotHandleType& keySlot) const = 0;
    virtual ara::core::Result<CryptoMaterialContentPropertiesType>
    GetKeySlotContentProps(const KeySlotHandleType& keySlot) const = 0;
    virtual ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    GetKeySlotPrototypeProps(const KeySlotHandleType& keySlot) const = 0;
    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetAssociatedProviderHandle(const KeySlotHandleType& keySlot) const = 0;

    virtual ara::core::Result<void> ClearKeySlot(const KeySlotHandleType& keySlot) = 0;
    virtual ara::core::Result<CryptoObjectHandleType>
    SaveCopyToKeySlot(KeySlotHandleType& destKeySlot, const IOInterfaceHandleType& sourceIoi) = 0;

    // IOInterface usage
    virtual void CloseIOInterface(const IOInterfaceHandleType& sourceIoi) = 0;
    virtual ara::core::Result<bool>
    IsIOInterfaceValid(const IOInterfaceHandleType& sourceIoi) const = 0;
    virtual ara::core::Result<const CryptoMaterialContentPropertiesType>
    GetIOInterfaceContentProps(const IOInterfaceHandleType& ioiHandle) const = 0;

    // Needed for the CryptoProvider::SHELoadKey usecase
    // For now the simplest approach is taken, T.B.D. if there's a better/cleaner/more general
    // approach
    // API modified to include the data properties. T.B.D, can be only material info
    virtual ara::core::Result<void> SetIOInterfaceData(IOInterfaceHandleType& ioi,
                                                       const CryptoObject& cryptoObject) = 0;

    // Handling of CryptoObjects
    virtual ara::core::Result<void>
    SaveCryptoObject(IOInterfaceHandleType& destIoi,
                     const CryptoObjectHandleType& sourceCryptoObject) = 0;

    // Used by CryptoProvider Functions
    // The container created should also specify the target Material info to be set
    // which defines the runtime handling of the content present inside the container
    virtual ara::core::Result<IOInterfaceHandleType>
    AllocVolatileContainer(CryptoObjectContainerProps targetContainerType,
                           std::size_t size = 0) = 0;

    virtual ara::core::Result<CryptoObjectHandleType>
    LoadFromIOInterface(const IOInterfaceHandleType& ioi,
                        ara::crypto::CryptoObjectType expectedType) = 0;
    // TODO: Re-check APIs regarding memory usage -> SRAM / MemoryManager when unencrypted? and
    // usage of vector. Also check usage or ReadOnlyMemRegion
    // The API also specifies if public export is expected
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
                       CryptoMaterialEncodingFormat objectEncoding,
                       ara::crypto::Serializable::FormatId formatId =
                           ara::crypto::Serializable::kFormatDefault) const = 0;
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportFromIOInterface(const IOInterfaceHandleType& ioi,
                          CryptoMaterialEncodingFormat objectEncoding,
                          ara::crypto::Serializable::FormatId formatId =
                              ara::crypto::Serializable::kFormatDefault) const = 0;

    // The API imports the object and the import can be public import or secured
    // Target provider is also specified for import
    virtual ara::core::Result<void> ImportToIOInterface(
        IOInterfaceHandleType& destIoi,
        ara::crypto::ReadOnlyMemRegion serialized,
        ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle,
        ara::crypto::CryptoObjectType expectedObject = ara::crypto::CryptoObjectType::kUndefined,
        bool isExportable = false) = 0;

    // Needed for CryptoProvider::Generate* usecases or where's a need to insert a temp CryptoObject
    // into the RamContainer
    virtual ara::core::Result<ResourceId>
    InsertCryptoObject(const CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) = 0;

    // TODO: Add IRuntimeKeyContainer interfaces
    virtual ara::core::Result<CryptoMaterialContentPropertiesType>
    GetCryptoObjectContentProps(ResourceId resourceId) const = 0;
    virtual ara::core::Result<const CryptoMaterialDataType>
    GetCryptoObjectData(ResourceId resourceId) const = 0;
    virtual ara::core::Result<void> IncrementRefCountCryptoObject(ResourceId resourceId) = 0;
    virtual ara::core::Result<void> DecrementRefCountCryptoObject(ResourceId resourceId) = 0;
    virtual ara::core::Result<ResourceId> FindPublicKey(ResourceId privKeyResourceId) const = 0;
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
