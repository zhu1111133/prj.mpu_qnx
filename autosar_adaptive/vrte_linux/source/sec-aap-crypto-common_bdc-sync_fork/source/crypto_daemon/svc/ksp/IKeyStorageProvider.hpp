#ifndef IKEYSTORAGEPROVIDER_HPP
#define IKEYSTORAGEPROVIDER_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/common/serializable.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "IMemoryManager.hpp"
#include "KeyStorageProviderHandles.hpp"

#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{

///	@brief Interface class for Key Storage Provider
/// @details APIs are exposed to the user via the IKeyStorageProvider interface.

class IKeyStorageProvider
{
public:
    struct CryptoMaterialContentPropertiesType : public ara::crypto::keys::KeySlotContentProps
    {
        bool mIsSession{false};
        bool mIsExportable{false};
        ara::crypto::ipc::crypto_providers::CryptoProviderId mProvider{
            ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED};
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
    virtual ara::core::Result<void>
    SetIOInterfaceData(IOInterfaceHandleType& ioi,
                       const CryptoMaterialContentPropertiesType& contentProps,
                       CryptoMaterialDataType data) = 0;

    // Handling of CryptoObjects
    virtual ara::core::Result<void>
    SaveCryptoObject(IOInterfaceHandleType& destIoi,
                     const CryptoObjectHandleType& sourceCryptoObject) = 0;

    // Used by CryptoProvider Functions
    virtual ara::core::Result<IOInterfaceHandleType>
    AllocVolatileContainer(ara::crypto::ipc::crypto_providers::CryptoProviderId provider, std::size_t size = 0) = 0;

    virtual ara::core::Result<CryptoObjectHandleType>
    LoadFromIOInterface(const IOInterfaceHandleType& ioi,
                        ara::crypto::CryptoObjectType expectedType) = 0;
    // TODO: Re-check APIs regarding memory usage -> SRAM / MemoryManager when unencrypted? and
    // usage of vector. Also check usage or ReadOnlyMemRegion
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
                       ara::crypto::Serializable::FormatId formatId =
                           ara::crypto::Serializable::kFormatDefault) const = 0;
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportFromIOInterface(const IOInterfaceHandleType& ioi,
                          ara::crypto::Serializable::FormatId formatId =
                              ara::crypto::Serializable::kFormatDefault) const = 0;
    virtual ara::core::Result<void> ImportToIOInterface(
        IOInterfaceHandleType& destIoi,
        ara::crypto::ReadOnlyMemRegion serialized,
        ara::crypto::CryptoObjectType expectedObject = ara::crypto::CryptoObjectType::kUndefined,
        bool isExportable = false) = 0;

    // Needed for CryptoProvider::Generate* usecases or where's a need to insert a temp CryptoObject
    // into the RamContainer
    virtual ara::core::Result<ResourceId>
    InsertCryptoObject(const CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) = 0;

    // TODO: Add IRamKeyContainer interfaces
    virtual ara::core::Result<CryptoMaterialContentPropertiesType>
    GetCryptoObjectContentProps(ResourceId resourceId) const = 0;
    virtual ara::core::Result<const CryptoMaterialDataType>
    GetCryptoObjectData(ResourceId resourceId) const = 0;
    virtual ara::core::Result<void> IncrementRefCountCryptoObject(ResourceId resourceId) = 0;
    virtual ara::core::Result<void> DecrementRefCountCryptoObject(ResourceId resourceId) = 0;
    virtual ara::core::Result<ResourceId> FindPublicKey(ResourceId privKeyResourceId) const = 0;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
