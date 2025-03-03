
#include <cstring>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockWolfsslLib.hpp"

#include "BytesUtil.hpp"
#include "providers/wolfcrypt_provider/RngImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;
using namespace api::utils;

class DaemonWolfsslRng : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonWolfsslRng, Generate)
{
    providers::wolfcrypt_provider::RngImpl provider{CtxAlgId::RNG_LOCAL};

    ASSERT_EQ(provider.Init(), CryptoErrc::kNoError);

    ASSERT_EQ(provider.IsGlobalInitialized(), CryptoErrc::kNoError);

    const std::size_t expectedBlockSize{4};
    const std::uint8_t expectedBlock[expectedBlockSize]{1, 2, 3, 4};

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock)
        .WillOnce(Invoke([expectedBlock](WC_RNG*, byte* out, word32) -> int {
            std::memcpy(out, expectedBlock, expectedBlockSize);
            return 0;
        }));

    std::uint8_t block[expectedBlockSize]{0};
    ASSERT_EQ(provider.Generate(block, sizeof(block)), CryptoErrc::kNoError);

    ASSERT_TRUE(bytes::eq(block, expectedBlockSize, expectedBlock, expectedBlockSize));

    ASSERT_EQ(provider.Free(), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslRng, Generate_kRuntimeFault)
{
    providers::wolfcrypt_provider::RngImpl provider{CtxAlgId::RNG_LOCAL};

    ASSERT_EQ(provider.Init(), CryptoErrc::kNoError);

    ASSERT_EQ(provider.IsGlobalInitialized(), CryptoErrc::kNoError);

    const std::size_t expectedBlockSize{4};
    const std::uint8_t expectedBlock[expectedBlockSize]{1, 2, 3, 4};

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock).WillOnce(Return(-1));

    std::uint8_t block[expectedBlockSize]{0};
    ASSERT_EQ(provider.Generate(block, sizeof(block)), CryptoErrc::kRuntimeFault);

    ASSERT_FALSE(bytes::eq(block, expectedBlockSize, expectedBlock, expectedBlockSize));

    EXPECT_CALL(mWolfssl, wc_FreeRng).WillRepeatedly(Return(-1));
    ASSERT_EQ(provider.Free(), CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslRng, Generate_IsGlobalInitialized_Failed)
{
    providers::wolfcrypt_provider::RngImpl provider{CtxAlgId::RNG_GLOBAL};

    providers::wolfcrypt_provider::RngImpl::mGlobalRng.reset();

    ASSERT_EQ(provider.Init(), CryptoErrc::kNoError);

    ASSERT_EQ(provider.IsGlobalInitialized(), CryptoErrc::kRuntimeFault);

    const std::size_t expectedBlockSize{4};
    const std::uint8_t expectedBlock[expectedBlockSize]{1, 2, 3, 4};

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock)
        .WillRepeatedly(Invoke([expectedBlock](WC_RNG*, byte* out, word32) -> int {
            std::memcpy(out, expectedBlock, expectedBlockSize);
            return 0;
        }));

    std::uint8_t block[expectedBlockSize]{0};
    ASSERT_EQ(provider.Generate(block, sizeof(block)), CryptoErrc::kRuntimeFault);

    ASSERT_FALSE(bytes::eq(block, expectedBlockSize, expectedBlock, expectedBlockSize));
}

TEST_F(DaemonWolfsslRng, DeleteGlobal)
{
    providers::wolfcrypt_provider::RngImpl::mGlobalRng.reset();
}

TEST_F(DaemonWolfsslRng, WolfsslCallsFail)
{
    providers::wolfcrypt_provider::RngImpl provider{CtxAlgId::RNG_LOCAL};

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    ASSERT_NE(provider.Init(), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock).WillOnce(Return(-1));
    ASSERT_NE(provider.Generate(nullptr, 0), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_FreeRng).WillRepeatedly(Return(-1));
    ASSERT_NE(provider.Free(), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslRng, OperationsNotSupported)
{
    // Wolfssl not supported operations
    providers::wolfcrypt_provider::RngImpl provider{CtxAlgId::RNG_LOCAL};

    const std::size_t bufferSize{4};
    std::uint8_t buffer[bufferSize]{0};

    ASSERT_NE(provider.Seed(buffer), CryptoErrc::kNoError);

    std::uint32_t id = 1;
    ASSERT_NE(provider.Seed(id), CryptoErrc::kNoError);
    ASSERT_NE(provider.SetKey(id), CryptoErrc::kNoError);
    ASSERT_NE(provider.AddEntropy(buffer), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
