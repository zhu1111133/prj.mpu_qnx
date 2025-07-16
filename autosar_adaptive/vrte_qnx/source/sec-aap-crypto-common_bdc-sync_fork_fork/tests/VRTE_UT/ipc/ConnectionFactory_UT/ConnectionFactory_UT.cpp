/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "ConnectionFactory.hpp"
#include "IpcCommonTypes.hpp"
#include "MockConnectionClient.hpp"
#include "ObjectLimits.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{
using namespace ::testing;

class IpcConnectionFactory : public ::testing::Test
{
protected:
    NiceMock<udsshm::ut::MockConnectionClient> mClient;
};

TEST_F(IpcConnectionFactory, Ok)
{
    auto ptr = ipc::Connect(CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_TRUE(ptr);
}

TEST_F(IpcConnectionFactory, ConnectionAllocationFails)
{
    udsshm::ut::MockConnectionClientNewOperatorWillReturnNull obj;
    auto res = ipc::Connect(CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kBusyResource)) << res.Error().Message();
}

TEST_F(IpcConnectionFactory, InitFails)
{
    EXPECT_CALL(mClient, Init)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));
    auto ptr = ipc::Connect(CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_FALSE(ptr);
}

TEST_F(IpcConnectionFactory, GetTargetmemFails)
{
    auto ptr = ipc::Connect(CtxID::Invalid, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_FALSE(ptr);
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
