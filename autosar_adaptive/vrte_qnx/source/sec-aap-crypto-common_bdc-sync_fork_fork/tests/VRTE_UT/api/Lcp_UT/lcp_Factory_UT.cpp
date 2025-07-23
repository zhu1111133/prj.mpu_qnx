/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "lcp/Factory.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{
namespace ut
{

TEST(Lcp, Factory)
{
    auto ptr = Create(ipc::CtxID::CryptoProvider, ipc::crypto_providers::DUMMY_LCP);
    ASSERT_TRUE(ptr) << ptr.Error().Message();
    ASSERT_TRUE(*ptr);

    ASSERT_FALSE(Create(ipc::CtxID::CryptoProvider, ipc::crypto_providers::PROVIDER_NOT_DEFINED));
}

} // namespace ut
} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
