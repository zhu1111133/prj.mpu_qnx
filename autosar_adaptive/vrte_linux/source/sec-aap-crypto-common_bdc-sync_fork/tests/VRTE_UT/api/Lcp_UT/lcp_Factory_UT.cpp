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
    ASSERT_NE(ptr.get(), nullptr);

    ASSERT_EQ(
        Create(ipc::CtxID::CryptoProvider, ipc::crypto_providers::PROVIDER_NOT_DEFINED).get(),
        nullptr);
}

} // namespace ut
} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara
