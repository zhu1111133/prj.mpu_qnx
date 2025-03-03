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
        ON_CALL(*this, getKeySlotId)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getAllKeySlotIds)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getAssociatedProviderHandle)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getPrototypeProps)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getKeyDeployment)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
    }

    MOCK_METHOD(ara::core::Result<void>, parse, (), (override));

    MOCK_METHOD(ara::core::Result<ksp::KeySlotId>,
                getKeySlotId,
                (const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid),
                (override, const));

    MOCK_METHOD(ara::core::Result<const IKeyManagerConfig::KeySlotIdVecType>,
                getAllKeySlotIds,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId HandleType),
                (override));

    MOCK_METHOD(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>,
                getAssociatedProviderHandle,
                (ksp::KeySlotId keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>,
                getPrototypeProps,
                (ksp::KeySlotId keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<const svc::crypto::ksp::KeyDeploymentProperties>,
                getKeyDeployment,
                (const ksp::KeySlotId keyslotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<CryptoProviderConfigMapping>,
                GetCryptoProviderConfigMapping,
                (),
                (const, override));

    MOCK_METHOD(ara::core::Result<CryptoProviderIdMapping>,
                GetCryptoProviderIdMapping,
                (),
                (const, override));

    MOCK_METHOD(ara::core::Result<std::uint16_t>,
                GetCryptoProviderId,
                (const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid),
                (const, override));
};

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc

#endif // DAEMON_MOCKS_MOCKIKEYMANAGERCONFIG_HPP
