/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKEXTENSIONSERVICE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKEXTENSIONSERVICE_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/extension_service.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockExtensionService : public ExtensionService
{
public:
    MOCK_METHOD(bool, IsKeyBitLengthSupported, (std::size_t keyBitLength), (const, noexcept, override));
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
