#include "ksp/KeyStorageProvider.hpp"
using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace ksp
{
KeyStorageProvider::KeyStorageProvider(std::shared_ptr<IRuntimeKeyContainer> pruntimeKeyContainer,
                                       std::shared_ptr<IKeySlotManager> pkeySlotManager,
                                       config::IKeyManagerConfig& config):
    m_runtimeKeyContainer(pruntimeKeyContainer),
    m_keySlotManager(pkeySlotManager),
    m_keyManagerConfig(config)
{
}

KeyStorageProvider::~KeyStorageProvider() = default;

ara::core::Result<void>
KeyStorageProvider::LoadAllKeySlots(ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<KeySlotHandleType>
KeyStorageProvider::LoadKeySlot(const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid)
{
    return ara::core::Result<KeySlotHandleType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<IOInterfaceHandleType>
KeyStorageProvider::OpenKeySlot(const KeySlotHandleType& keySlot,
                                bool subscribeForUpdates,
                                bool writeable)
{
    return ara::core::Result<IOInterfaceHandleType>::FromError(CryptoErrc::kLogicFault);
}

void KeyStorageProvider::ReleaseKeySlotObject(const KeySlotHandleType& keySlot)
{
}

ara::core::Result<bool> KeyStorageProvider::IsKeySlotEmpty(const KeySlotHandleType& keySlot) const
{
    return ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<ResourceId>
KeyStorageProvider::InsertCryptoObject(const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                                       const std::uint8_t* keyData,
                                       size_t keyDataSize)
{
    return 0;
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetKeySlotContentProps(const KeySlotHandleType& keySlot) const
{
    return {{}};
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
KeyStorageProvider::GetKeySlotPrototypeProps(const KeySlotHandleType& keySlot) const
{
    return ara::crypto::keys::KeySlotPrototypeProps{};
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
KeyStorageProvider::GetAssociatedProviderHandle(const KeySlotHandleType& keySlot) const
{
    return {{}};
}

ara::core::Result<void> KeyStorageProvider::ClearKeySlot(const KeySlotHandleType& keySlot)
{
    return {};
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::SaveCopyToKeySlot(KeySlotHandleType& destKeySlot,
                                      const IOInterfaceHandleType& sourceIoi)
{
    return CryptoObjectHandleType{};
}

void KeyStorageProvider::CloseIOInterface(const IOInterfaceHandleType& sourceIoi)
{
}

ara::core::Result<bool>
KeyStorageProvider::IsIOInterfaceValid(const IOInterfaceHandleType& sourceIoi) const
{
    return {false};
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetIOInterfaceContentProps(const IOInterfaceHandleType& ioiHandle) const
{
    return {{}};
}

ara::core::Result<void> KeyStorageProvider::SetIOInterfaceData(IOInterfaceHandleType& ioi,
                                                               const CryptoObject& cryptoObject)
{
    return {};
}

ara::core::Result<void>
KeyStorageProvider::SaveCryptoObject(IOInterfaceHandleType& destIoi,
                                     const CryptoObjectHandleType& sourceCryptoObject)
{
    return {};
}

ara::core::Result<IOInterfaceHandleType> KeyStorageProvider::AllocVolatileContainer(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetContainerType,
    std::size_t expsize)
{
    return IOInterfaceHandleType{};
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
                                       ksp::CryptoMaterialEncodingFormat objectEncoding,
                                       ara::crypto::Serializable::FormatId formatId) const
{
    return {{}};
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportFromIOInterface(const IOInterfaceHandleType& ioi,
                                          ksp::CryptoMaterialEncodingFormat objectEncoding,
                                          ara::crypto::Serializable::FormatId formatId) const
{
    return {{}};
}

ara::core::Result<void>
KeyStorageProvider::ImportToIOInterface(IOInterfaceHandleType& destIoi,
                                        ara::crypto::ReadOnlyMemRegion serialized,
                                        ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle,
                                        ara::crypto::CryptoObjectType expectedType,
                                        bool isExportable)
{
    return {};
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::LoadFromIOInterface(const IOInterfaceHandleType& ioi,
                                        ara::crypto::CryptoObjectType expectedType)
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

auto KeyStorageProvider::loadCryptoMaterialFromKeySlot(const IOInterfaceHandleType& ioiHandle,
                                                       ara::crypto::CryptoObjectType expectedType)
    -> ara::core::Result<CryptoObjectHandleType>
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

bool KeyStorageProvider::isIoiKeySlot(const IOInterfaceHandleType& ioiHandle) const
{
    return false;
}

auto KeyStorageProvider::loadCryptoMaterialFromContainer(const IOInterfaceHandleType& ioiHandle,
                                                         ara::crypto::CryptoObjectType expectedType)
    -> ara::core::Result<CryptoObjectHandleType>
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetCryptoObjectContentProps(ResourceId resourceId) const
{
    return IKeyStorageProvider::CryptoMaterialContentPropertiesType{};
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
KeyStorageProvider::GetCryptoObjectData(ResourceId resourceId) const
{
    return IKeyStorageProvider::CryptoMaterialDataType{};
}

ara::core::Result<void> KeyStorageProvider::IncrementRefCountCryptoObject(ResourceId resourceId)
{
    return {};
}

ara::core::Result<void> KeyStorageProvider::DecrementRefCountCryptoObject(ResourceId resourceId)
{
    return {};
}

ara::core::Result<ResourceId> KeyStorageProvider::FindPublicKey(ResourceId privKeyResourceId) const
{
    return 0;
}

} // namespace ksp
} // namespace crypto
} // namespace svc
