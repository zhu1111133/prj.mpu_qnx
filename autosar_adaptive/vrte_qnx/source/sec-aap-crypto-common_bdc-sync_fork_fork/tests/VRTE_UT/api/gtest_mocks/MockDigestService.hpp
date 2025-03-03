/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKDIGESTSERVICE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKDIGESTSERVICE_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/digest_service.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockDigestService : public DigestService
{
public:
    MOCK_METHOD(std::size_t, GetDigestSize, (), (const, noexcept, override));

    MOCK_METHOD(bool, IsStarted, (), (const, noexcept, override));

    MOCK_METHOD(bool, IsFinished, (), (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetIvSize, (), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<bool>,
                Compare,
                (ReadOnlyMemRegion expected, std::size_t offset),
                (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetBlockSize, (), (const, noexcept, override));

    MOCK_METHOD(bool, IsValidIvSize, (std::size_t size), (const, noexcept, override));

    MOCK_METHOD(std::size_t,
                GetActualIvBitLength,
                (ara::core::Optional<CryptoObjectUid> ivUid),
                (const, noexcept, override));

    MOCK_METHOD(bool,
                IsKeyBitLengthSupported,
                (std::size_t keyBitLength),
                (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetMinKeyBitLength, (), (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetMaxKeyBitLength, (), (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetActualKeyBitLength, (), (const, noexcept, override));

    MOCK_METHOD(AllowedUsageFlags, GetAllowedUsage, (), (const, noexcept, override));

    MOCK_METHOD(CryptoObjectUid, GetActualKeyCOUID, (), (const, noexcept, override));

    MOCK_METHOD(bool, IsKeyAvailable, (), (const, noexcept, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
