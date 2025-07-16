/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKICRYPTOPTOVIDERREGISTRY_HPP
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKICRYPTOPTOVIDERREGISTRY_HPP

#include "gmock/gmock.h"

#include "entrypoint/ICryptoProviderRegistry.hpp"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace ut
{
class MockICryptoProviderRegistry : public ICryptoProviderRegistry
{
public:
    MockICryptoProviderRegistry()
    {
        ON_CALL(*this, Init).WillByDefault(Return(core::Result<void>::FromValue()));
        ON_CALL(*this, GetProviderId)
            .WillByDefault(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromValue(
                ipc::crypto_providers::PROVIDER_NOT_DEFINED)));
    }

    MOCK_METHOD(core::Result<void>, Init, (), (override));
    MOCK_METHOD(void, Deinit, (), (override));
    MOCK_METHOD(core::Result<ipc::crypto_providers::CryptoProviderId>,
                GetProviderId,
                (const PmrString& iSpecify),
                (const override));
};

} // namespace ut
} // namespace crypto
} // namespace ara

#endif
