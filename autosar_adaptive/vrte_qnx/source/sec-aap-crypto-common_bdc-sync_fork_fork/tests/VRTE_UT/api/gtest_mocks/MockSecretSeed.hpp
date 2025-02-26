/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKSECRETSEED_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKSECRETSEED_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/cryobj/secret_seed.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockSecretSeed : public cryp::SecretSeed
{
public:
    MOCK_METHOD(cryp::CryptoPrimitiveId::Uptr,
                GetCryptoPrimitiveId,
                (),
                (const, noexcept, override));
    MOCK_METHOD(bool, IsSession, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsExportable, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, GetObjectId, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, HasDependence, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetPayloadSize, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                Save,
                (IOInterface & container),
                (const, noexcept, override));
    MOCK_METHOD(AllowedUsageFlags, GetAllowedUsage, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<SecretSeed::Uptr>,
                Clone,
                (ReadOnlyMemRegion xorDelta),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                JumpFrom,
                (const SecretSeed& from, std::int64_t steps),
                (noexcept, override));
    MOCK_METHOD(SecretSeed&, Next, (), (noexcept, override));
    MOCK_METHOD(SecretSeed&, Jump, (std::int64_t steps), (noexcept, override));

    SecretSeed& operator^=(const SecretSeed& source) noexcept override
    {
        return *this;
    }

    SecretSeed& operator^=(ReadOnlyMemRegion source) noexcept override
    {
        return *this;
    }
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
