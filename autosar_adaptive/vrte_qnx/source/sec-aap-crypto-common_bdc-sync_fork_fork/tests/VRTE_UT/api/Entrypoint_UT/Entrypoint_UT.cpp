/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "IpcHelper.hpp"
#include "MockICryptoProviderRegistry.hpp"
#include "ara/crypto/common/entry_point.h"
#include "entrypoint/CryptoProviderRegistryFactory.hpp"
#include "util/AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
// define here the CryptoProviderRegistryFactory function
static NiceMock<ut::MockICryptoProviderRegistry> registry;
ICryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    return registry;
}

namespace cryp
{
namespace ut
{
using namespace api::utils;

TEST(Entrypoint, LoadCryptoProvider_GetProviderIdFails)
{
    EXPECT_CALL(registry, GetProviderId)
        .WillOnce(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
            CryptoErrc::kRuntimeFault)));
    ASSERT_FALSE(LoadCryptoProvider(core::InstanceSpecifier{"dummy"}));
}

TEST(Entrypoint, LoadCryptoProvider_GetProviderIdReturnsUndefined)
{
    EXPECT_CALL(registry, GetProviderId)
        .WillOnce(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromValue(
            ipc::crypto_providers::PROVIDER_NOT_DEFINED)));
    ASSERT_FALSE(LoadCryptoProvider(core::InstanceSpecifier{"dummy"}));
}

TEST(Entrypoint, LoadCryptoProvider_FailToCreateActualInstanceSpecifier)
{
    ASSERT_FALSE(LoadCryptoProvider(core::InstanceSpecifier{"fail"}));
}

TEST(Entrypoint, LoadCryptoProvider_NewIpcConnectionReturnsNull)
{
    EXPECT_CALL(registry, GetProviderId)
        .WillOnce(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromValue(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER)));

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;

    ASSERT_FALSE(LoadCryptoProvider(core::InstanceSpecifier{"dummy"}));
}

TEST(Entrypoint, LoadCryptoProvider_Ok)
{
    EXPECT_CALL(registry, GetProviderId)
        .WillOnce(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromValue(
            ipc::crypto_providers::WOLFCRYPT_PROVIDER)));

    ASSERT_TRUE(LoadCryptoProvider(core::InstanceSpecifier{"dummy"}));
}

TEST(Entrypoint, GetSecureCounter)
{
    ASSERT_TRUE(GetSecureCounter());
}

TEST(Entrypoint, GenerateRandomData)
{
    ASSERT_TRUE(GenerateRandomData(42));

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    ASSERT_FALSE(GenerateRandomData(42));
}

TEST(Entrypoint, LoadKeyStorageProvider)
{
    ASSERT_TRUE(LoadKeyStorageProvider());

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    ASSERT_FALSE(LoadKeyStorageProvider());
}

TEST(Entrypoint, LoadX509Provider)
{
    ASSERT_TRUE(LoadX509Provider());

    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    ASSERT_FALSE(LoadX509Provider());
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
