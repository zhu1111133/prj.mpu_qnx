#ifndef MOCKIKEYSTORAGEPROVIDER_HPP
#define MOCKIKEYSTORAGEPROVIDER_HPP

#include "ksp/IKeyStorageProvider.hpp"

#include "gmock/gmock.h"
#include <gtest/gtest.h>

namespace svc
{
namespace crypto
{
namespace keystore
{
namespace test
{
class MockIKeyStorageProvider : public IKeyStorageProvider
{
public:
    MockIKeyStorageProvider() = default;
    ~MockIKeyStorageProvider() = default;
    MOCK_METHOD(ara::core::Result<void>,
                LoadAllKeySlots,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle),
                (override));
    MOCK_METHOD(ara::core::Result<KeySlotHandleType>,
                LoadKeySlot,
                (const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid),
                (override));
    MOCK_METHOD(ara::core::Result<IOInterfaceHandleType>,
                OpenKeySlot,
                (const KeySlotHandleType& keySlot, bool subscribeForUpdates, bool writeable),
                (override));
    MOCK_METHOD(void, ReleaseKeySlotObject, (const KeySlotHandleType& keySlot), (override));
    MOCK_METHOD(ara::core::Result<bool>,
                IsKeySlotEmpty,
                (const KeySlotHandleType& keySlot),
                (override, const));
    MOCK_METHOD(ara::core::Result<CryptoMaterialContentPropertiesType>,
                GetKeySlotContentProps,
                (const KeySlotHandleType& keySlot),
                (override, const));
    MOCK_METHOD(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>,
                GetKeySlotPrototypeProps,
                (const KeySlotHandleType& keySlot),
                (override, const));
    MOCK_METHOD(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>,
                GetAssociatedProviderHandle,
                (const KeySlotHandleType& keySlot),
                (override, const));
    MOCK_METHOD(ara::core::Result<void>,
                ClearKeySlot,
                (const KeySlotHandleType& keySlot),
                (override));
    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                SaveCopyToKeySlot,
                (KeySlotHandleType & destKeySlot, const IOInterfaceHandleType& sourceIoi),
                (override));
    MOCK_METHOD(void, CloseIOInterface, (const IOInterfaceHandleType& sourceIoi), (override));
    MOCK_METHOD(ara::core::Result<bool>,
                IsIOInterfaceValid,
                (const IOInterfaceHandleType& sourceIoi),
                (override, const));
    MOCK_METHOD(ara::core::Result<const CryptoMaterialContentPropertiesType>,
                GetIOInterfaceContentProps,
                (const IOInterfaceHandleType& ioiHandle),
                (override, const));
    MOCK_METHOD(ara::core::Result<void>,
                SetIOInterfaceData,
                (IOInterfaceHandleType & ioi,
                 const CryptoMaterialContentPropertiesType& contentpProps,
                 CryptoMaterialDataType data),
                (override));
    MOCK_METHOD(ara::core::Result<void>,
                SaveCryptoObject,
                (IOInterfaceHandleType & destIoi, const CryptoObjectHandleType& sourceCryptoObject),
                (override));

    MOCK_METHOD(ara::core::Result<IOInterfaceHandleType>,
                AllocVolatileContainer,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId provider, std::size_t size),
                (override));
    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                LoadFromIOInterface,
                (const IOInterfaceHandleType& ioi, ara::crypto::CryptoObjectType expectedType),
                (override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportCryptoObject,
                (const CryptoObjectHandleType& cryptoObject,
                 ara::crypto::Serializable::FormatId formatId),
                (override, const));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportFromIOInterface,
                (const IOInterfaceHandleType& ioi, ara::crypto::Serializable::FormatId formatId),
                (override, const));
    MOCK_METHOD(ara::core::Result<void>,
                ImportToIOInterface,
                (IOInterfaceHandleType & destIoi,
                 ara::crypto::ReadOnlyMemRegion serialized,
                 ara::crypto::CryptoObjectType expectedObject,
                 bool isExportable),
                (override));
    MOCK_METHOD(ara::core::Result<ResourceId>,
                InsertCryptoObject,
                (const CryptoMaterialContentPropertiesType& contentProps,
                 const std::uint8_t* keyData,
                 size_t keyDataSize),
                (override));
    MOCK_METHOD(ara::core::Result<CryptoMaterialContentPropertiesType>,
                GetCryptoObjectContentProps,
                (ResourceId resourceId),
                (override, const));
    MOCK_METHOD(ara::core::Result<const CryptoMaterialDataType>,
                GetCryptoObjectData,
                (ResourceId resourceId),
                (override, const));
    MOCK_METHOD(ara::core::Result<void>,
                IncrementRefCountCryptoObject,
                (ResourceId resourceId),
                (override));
    MOCK_METHOD(ara::core::Result<void>,
                DecrementRefCountCryptoObject,
                (ResourceId resourceId),
                (override));
    MOCK_METHOD(ara::core::Result<ResourceId>,
                FindPublicKey,
                (ResourceId privKeyResourceId),
                (override, const));
};

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
