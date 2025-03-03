#ifndef DAEMON_MOCKS_MOCKKEYSTORAGEPROVIDER_HPP
#define DAEMON_MOCKS_MOCKKEYSTORAGEPROVIDER_HPP

#include <gmock/gmock.h>

#include "ksp/IKeyStorageProvider.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto::ksp;

class MockKeyStorageProvider : public IKeyStorageProvider
{
public:
    MockKeyStorageProvider();
    virtual ~MockKeyStorageProvider();

    MOCK_METHOD(core::Result<void>,
                LoadAllKeySlots,
                (ipc::crypto_providers::CryptoProviderId providerHandle),
                (override));

    MOCK_METHOD(core::Result<KeySlotHandleType>,
                LoadKeySlot,
                (const core::InstanceSpecifier& iSpecify, uid_t peerUid),
                (override));

    MOCK_METHOD(core::Result<IOInterfaceHandleType>,
                OpenKeySlot,
                (const KeySlotHandleType& keySlot, bool subscribeForUpdates, bool writeable),
                (override));

    MOCK_METHOD(void, ReleaseKeySlotObject, (const KeySlotHandleType& keySlot), (override));

    MOCK_METHOD(core::Result<bool>,
                IsKeySlotEmpty,
                (const KeySlotHandleType& keySlot),
                (const, override));

    MOCK_METHOD(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetKeySlotContentProps,
                (const KeySlotHandleType& keySlot),
                (const, override));

    MOCK_METHOD(core::Result<keys::KeySlotPrototypeProps>,
                GetKeySlotPrototypeProps,
                (const KeySlotHandleType& keySlot),
                (const, override));

    MOCK_METHOD(core::Result<ipc::crypto_providers::CryptoProviderId>,
                GetAssociatedProviderHandle,
                (const KeySlotHandleType& keySlot),
                (const, override));

    MOCK_METHOD(core::Result<void>, ClearKeySlot, (const KeySlotHandleType& keySlot), (override));

    MOCK_METHOD(core::Result<CryptoObjectHandleType>,
                SaveCopyToKeySlot,
                (KeySlotHandleType & destKeySlot, const IOInterfaceHandleType& sourceIoi),
                (override));

    MOCK_METHOD(void, CloseIOInterface, (const IOInterfaceHandleType& sourceIoi), (override));

    MOCK_METHOD(ara::core::Result<bool>,
                IsIOInterfaceValid,
                (const IOInterfaceHandleType& sourceIoi),
                (const, override));

    MOCK_METHOD(core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetIOInterfaceContentProps,
                (const IOInterfaceHandleType& ioiHandle),
                (const, override));

    MOCK_METHOD(core::Result<void>,
                SetIOInterfaceData,
                (IOInterfaceHandleType & ioi, const CryptoObject& cryptoObject),
                (override));

    MOCK_METHOD(core::Result<void>,
                SaveCryptoObject,
                (IOInterfaceHandleType & destIoi, const CryptoObjectHandleType& sourceCryptoObject),
                (override));

    MOCK_METHOD(core::Result<IOInterfaceHandleType>,
                AllocVolatileContainer,
                (CryptoObjectContainerProps targetContainerType, std::size_t size),
                (override));

    MOCK_METHOD(core::Result<CryptoObjectHandleType>,
                LoadFromIOInterface,
                (const IOInterfaceHandleType& ioi, CryptoObjectType expectedType),
                (override));

    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportCryptoObject,
                (const CryptoObjectHandleType& cryptoObject,
                 CryptoMaterialEncodingFormat objectEncoding,
                 Serializable::FormatId formatId),
                (const, override));

    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportFromIOInterface,
                (const IOInterfaceHandleType& ioi,
                 CryptoMaterialEncodingFormat objectEncoding,
                 Serializable::FormatId formatId),
                (const, override));

    MOCK_METHOD(core::Result<void>,
                ImportToIOInterface,
                (IOInterfaceHandleType & destIoi,
                 ReadOnlyMemRegion serialized,
                 ipc::crypto_providers::CryptoProviderId providerHandle,
                 CryptoObjectType expectedObject,
                 bool isExportable),
                (override));

    MOCK_METHOD(core::Result<ResourceId>,
                InsertCryptoObject,
                (const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                 const std::uint8_t* keyData,
                 size_t keyDataSize),
                (override));

    MOCK_METHOD(core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetCryptoObjectContentProps,
                (ResourceId resourceId),
                (const, override));

    MOCK_METHOD(core::Result<const CryptoMaterialDataType>,
                GetCryptoObjectData,
                (ResourceId resourceId),
                (const, override));

    MOCK_METHOD(core::Result<void>,
                IncrementRefCountCryptoObject,
                (ResourceId resourceId),
                (override));

    MOCK_METHOD(core::Result<void>,
                DecrementRefCountCryptoObject,
                (ResourceId resourceId),
                (override));

    MOCK_METHOD(core::Result<ResourceId>,
                FindPublicKey,
                (ResourceId resourceId),
                (const, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
