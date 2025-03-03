#include "gtest/gtest.h"

#include "entrypoint/CryptoProviderMappingInfoEncoder.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{

TEST(EntrypointCryptoProviderMappingInfoEncoder_UT, Ok)
{
    const core::Map<core::String, ipc::crypto_providers::CryptoProviderId> input{
        {"wolfssl", ipc::crypto_providers::WOLFCRYPT_PROVIDER},
        {"lcp", ipc::crypto_providers::DUMMY_LCP},
    };

    const core::Map<core::InstanceSpecifier, ipc::crypto_providers::CryptoProviderId> expected{
        {core::InstanceSpecifier{"wolfssl"}, ipc::crypto_providers::WOLFCRYPT_PROVIDER},
        {core::InstanceSpecifier{"lcp"}, ipc::crypto_providers::DUMMY_LCP},
    };

    const auto encoded = cp_mapping_info::Encode(input);

    const auto result = cp_mapping_info::Decode(encoded);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_EQ(result->size(), expected.size());

    for (const auto& elem: *result)
    {
        auto it = expected.find(elem.first);
        ASSERT_TRUE(it != expected.end())
            << "could not find " << elem.first.ToString() << " in expected map";
        ASSERT_EQ(elem.second, it->second);
    }
}

TEST(EntrypointCryptoProviderMappingInfoEncoder_UT, Decode_InvalidInstanceSpecifier)
{
    const auto result = cp_mapping_info::Decode("/a/b/c:1,");
    ASSERT_FALSE(result) << "expected error, have value";
}

TEST(EntrypointCryptoProviderMappingInfoEncoder_UT, Decode_IdIsNotInteger)
{
    const auto result = cp_mapping_info::Decode("a/b/c:foo,");
    ASSERT_FALSE(result) << "expected error, have value";
}

TEST(EntrypointCryptoProviderMappingInfoEncoder_UT, Decode_EntryWithoutSeparator)
{
    const auto result = cp_mapping_info::Decode("x/y/z456,");
    ASSERT_FALSE(result) << "expected error, have value";
}

} // namespace ut
} // namespace crypto
} // namespace ara
