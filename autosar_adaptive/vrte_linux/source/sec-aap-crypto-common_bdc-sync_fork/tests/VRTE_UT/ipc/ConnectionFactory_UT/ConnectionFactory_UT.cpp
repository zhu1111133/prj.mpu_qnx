#include <gtest/gtest.h>

#include "ConnectionFactory.hpp"
#include "IpcCommonTypes.hpp"
#include "MockConnectionClient.hpp"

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

TEST_F(IpcConnectionFactory, InitFails)
{
    EXPECT_CALL(mClient, Init).WillOnce(Return(false));
    auto ptr = ipc::Connect(CtxID::StreamCipherCtx, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_FALSE(ptr);
}

TEST_F(IpcConnectionFactory, GetTargetmemFails)
{
    auto ptr = ipc::Connect(CtxID::Invalid, crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_FALSE(ptr);
}

TEST(IpcCommonType, ReqID_toString)
{
    ReqID_toString(ReqID::AesCbcDecrypt);
    ReqID_toString(static_cast<ReqID>(ReqIdStrings().size() + 1));
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
