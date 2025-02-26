/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "CryptoProvidersIds.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{
TEST(IpcCryptoProvidersIds, ServiceProviderFromString)
{
    ASSERT_EQ(crypto_providers::ServiceProviderFromString("PROVIDER_NOT_DEFINED"),
              crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_EQ(crypto_providers::ServiceProviderFromString("WOLFCRYPT_PROVIDER"),
              crypto_providers::DEFAULT_PROVIDER);
    ASSERT_EQ(crypto_providers::ServiceProviderFromString("DUMMY_CP"), crypto_providers::DUMMY_CP);
    ASSERT_EQ(crypto_providers::ServiceProviderFromString("DUMMY_LCP"), crypto_providers::DUMMY_LCP);
    ASSERT_EQ(crypto_providers::ServiceProviderFromString("RANDOM STRING"), crypto_providers::PROVIDER_NOT_DEFINED);
}

TEST(IpcCryptoProvidersIds, ServiceProviderToString)
{
    ASSERT_EQ(crypto_providers::ServiceProviderToString(crypto_providers::PROVIDER_NOT_DEFINED),
              "PROVIDER_NOT_DEFINED");
    ASSERT_EQ(crypto_providers::ServiceProviderToString(crypto_providers::DEFAULT_PROVIDER), "WOLFCRYPT_PROVIDER");
    ASSERT_EQ(crypto_providers::ServiceProviderToString(crypto_providers::DUMMY_CP), "DUMMY_CP");
    ASSERT_EQ(crypto_providers::ServiceProviderToString(crypto_providers::DUMMY_LCP), "DUMMY_LCP");
    ASSERT_EQ(crypto_providers::ServiceProviderToString(crypto_providers::PROVIDER_END), "unknown");
    ASSERT_EQ(crypto_providers::ServiceProviderToString(static_cast<crypto_providers::CryptoProviderId>(12345)), "unknown");
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
