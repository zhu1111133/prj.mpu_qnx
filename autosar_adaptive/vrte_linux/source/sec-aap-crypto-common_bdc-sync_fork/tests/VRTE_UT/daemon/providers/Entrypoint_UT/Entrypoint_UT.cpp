#include "gtest/gtest.h"

#include "providers/Entrypoint.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

using namespace svc::crypto;

TEST(DaemonProvidersEntrypoint, Ok)
{
    ASSERT_TRUE(providers::GetFactory(ipc::crypto_providers::WOLFCRYPT_PROVIDER) != nullptr);
    ASSERT_TRUE(providers::GetFactory(ipc::crypto_providers::DUMMY_CP) != nullptr);
    ASSERT_TRUE(providers::GetFactory(ipc::crypto_providers::DUMMY_LCP) != nullptr);
    ASSERT_TRUE(providers::GetFactory(ipc::crypto_providers::PROVIDER_NOT_DEFINED) == nullptr);
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
