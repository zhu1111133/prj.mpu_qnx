#ifndef MOCKIKEYMANAGERCONFIG_HPP
#define MOCKIKEYMANAGERCONFIG_HPP

#include "ara/crypto/common/crypto_error_domain.h"
#include "config/IKeyManagerConfig.hpp"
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
using namespace svc::crypto::config;
using namespace svc::crypto;
using namespace ::testing;
// Flags used to for mocking
static bool mockgetKeySlotIdFlag;
static bool mockgetAssociatedProviderHandleFlag;

class MockIKeyManagerConfig : public IKeyManagerConfig
{
public:
    ~MockIKeyManagerConfig() override{};

    MockIKeyManagerConfig(const MockIKeyManagerConfig&) = delete;
    MockIKeyManagerConfig& operator=(const MockIKeyManagerConfig&) = default;
    MockIKeyManagerConfig(MockIKeyManagerConfig&&) = delete;
    MockIKeyManagerConfig& operator=(MockIKeyManagerConfig&&) = delete;

    using CryptoProviderHandleType = ara::crypto::ipc::crypto_providers::CryptoProviderId;

    MockIKeyManagerConfig()
    {
        ON_CALL(*this, parse).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, getAllKeySlotIds)
            .WillByDefault(Return(ara::core::Result<const KeySlotIdVecType>::FromValue()));
        ON_CALL(*this, update).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, isKeySlotEmpty).WillByDefault(Return(true));
        ON_CALL(*this, Clear).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, getPrototypeProps)
            .WillByDefault(
                Return(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromValue()));
        ON_CALL(*this, getContentProps)
            .WillByDefault(
                Return(ara::core::Result<keystore::IKeyStorageProvider::
                                             CryptoMaterialContentPropertiesType>::FromValue()));
        ON_CALL(*this, getKeyMaterial).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, getUpdateCounter)
            .WillByDefault(Return(ara::core::Result<const std::uint32_t>::FromValue()));
    }

    MOCK_METHOD(ara::core::Result<void>, parse, (), (override));

    MOCK_METHOD(ara::core::Result<const KeySlotIdVecType>,
                getAllKeySlotIds,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId handletype),
                (override));

    MOCK_METHOD(
        ara::core::Result<void>,
        update,
        (keystore::KeySlotIdType keyslotId,
         const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
         const std::uint8_t* keyMaterial,
         std::size_t keyMaterialSize,
         std::uint32_t updateCounter),
        (override));

    ara::core::Result<keystore::KeySlotIdType>
    getKeySlotId(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const override
    {
        if (mockgetKeySlotIdFlag == 1)
        {
            return ara::core::Result<keystore::KeySlotIdType>::FromValue();
        }
        else
        {
            return ara::core::Result<keystore::KeySlotIdType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource);
        }
    }

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const override
    {
        if (mockgetAssociatedProviderHandleFlag == 1)
        {
            return ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue();
        }
        else
        {
            return ara::core::Result<CryptoProviderHandleType>::FromError(
                ara::crypto::CryptoErrc::kUnsupported);
        }
    }

    MOCK_METHOD(ara::core::Result<bool>,
                isKeySlotEmpty,
                (keystore::KeySlotIdType keyslotId),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>, Clear, (keystore::KeySlotIdType keyslotId), (override));

    MOCK_METHOD(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>,
                getPrototypeProps,
                (keystore::KeySlotIdType keyslotId),
                (const, override));

    MOCK_METHOD(
        ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
        getContentProps,
        (keystore::KeySlotIdType keyslotId),
        (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                getKeyMaterial,
                (keystore::KeySlotIdType keyslotId, std::uint8_t* buffer, std::size_t bufferSize),
                (const, override));

    MOCK_METHOD(ara::core::Result<const std::uint32_t>,
                getUpdateCounter,
                (const keystore::KeySlotIdType keyslotId),
                (const, override));

    MOCK_METHOD(ara::core::Result<CryptoProviderConfigMapping>,
                GetCryptoProviderConfigMapping,
                (),
                (const, override));
};

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc
#endif
