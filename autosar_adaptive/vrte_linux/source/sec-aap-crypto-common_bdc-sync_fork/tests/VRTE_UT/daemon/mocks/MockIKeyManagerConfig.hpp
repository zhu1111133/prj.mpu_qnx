#ifndef DAEMON_MOCKS_MOCKIKEYMANAGERCONFIG_HPP
#define DAEMON_MOCKS_MOCKIKEYMANAGERCONFIG_HPP

#include <gmock/gmock.h>

#include "config/IKeyManagerConfig.hpp"
#include "ksp/IKeyStorageProvider.hpp"

#include "AraCoreResultHelper.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
class MockIKeyManagerConfig : public IKeyManagerConfig
{
public:
    MockIKeyManagerConfig()
    {
        // set default return values
        ON_CALL(*this, parse)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, update)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getKeySlotId)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getAllKeySlotIds)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getAssociatedProviderHandle)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, isKeySlotEmpty)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, Clear)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getPrototypeProps)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getContentProps)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getKeyMaterial)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getUpdateCounter)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
    }

    MOCK_METHOD(ara::core::Result<void>, parse, (), (override));

    MOCK_METHOD(
        ara::core::Result<void>,
        update,
        (keystore::KeySlotIdType keyslotId,
         const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
         const std::uint8_t* keyMaterial,
         std::size_t keyMaterialSize,
         std::uint32_t updateCounter),
        (override));

    MOCK_METHOD(ara::core::Result<keystore::KeySlotIdType>,
                getKeySlotId,
                (const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid),
                (override, const));

    MOCK_METHOD(ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>,
                getAllKeySlotIds,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId HandleType),
                (override));

    MOCK_METHOD(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>,
                getAssociatedProviderHandle,
                (keystore::KeySlotIdType keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<bool>,
                isKeySlotEmpty,
                (keystore::KeySlotIdType keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<void>, Clear, (keystore::KeySlotIdType keySlotId), (override));

    MOCK_METHOD(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>,
                getPrototypeProps,
                (keystore::KeySlotIdType keyslotId),
                (override, const));

    MOCK_METHOD(
        ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
        getContentProps,
        (keystore::KeySlotIdType keyslotId),
        (override, const));

    MOCK_METHOD(ara::core::Result<void>,
                getKeyMaterial,
                (keystore::KeySlotIdType keyslotId, std::uint8_t* buffer, std::size_t bufferSize),
                (override, const));

    MOCK_METHOD(ara::core::Result<const std::uint32_t>,
                getUpdateCounter,
                (const keystore::KeySlotIdType keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<CryptoProviderConfigMapping>,
                GetCryptoProviderConfigMapping,
                (),
                (const, override));
};

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc

#endif // DAEMON_MOCKS_MOCKIKEYMANAGERCONFIG_HPP
