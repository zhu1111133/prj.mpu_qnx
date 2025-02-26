#include <gtest/gtest.h>

#include "IpcConnectionHelper.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(IpcConnectionHelper, NewIpcConnection)
{
    ASSERT_TRUE(
        NewIpcConnection(ipc::CtxID::BlockCipherCtx, ipc::crypto_providers::PROVIDER_NOT_DEFINED));

    ASSERT_TRUE(
        NewIpcConnection(ipc::CtxID::BlockCipherCtx, ipc::crypto_providers::WOLFCRYPT_PROVIDER));

    ASSERT_TRUE(NewIpcConnection(ipc::CtxID::BlockCipherCtx, ipc::crypto_providers::DUMMY_CP));

    ASSERT_TRUE(NewIpcConnection(ipc::CtxID::BlockCipherCtx, ipc::crypto_providers::DUMMY_LCP));

    ASSERT_FALSE(NewIpcConnection(ipc::CtxID::X509Provider, ipc::crypto_providers::DUMMY_LCP));

    ASSERT_FALSE(NewIpcConnection(ipc::CtxID::Invalid, ipc::crypto_providers::DUMMY_LCP));

    ASSERT_FALSE(
        NewIpcConnection(ipc::CtxID::BlockCipherCtx, static_cast<ipc::crypto_providers::CryptoProviderId>(12345)));
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
