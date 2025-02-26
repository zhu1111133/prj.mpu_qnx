/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKIOINTERFACE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKIOINTERFACE_HPP_

#include "gmock/gmock.h"

#include "io_interface.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockIOInterface : public IOInterface
{
public:
    MOCK_METHOD(CryptoObjectUid, GetObjectId, (), (const, noexcept, override));
    MOCK_METHOD(CryptoObjectType, GetCryptoObjectType, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetCapacity, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsVolatile, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsObjectSession, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsObjectExportable, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetPayloadSize, (), (const, noexcept, override));
    MOCK_METHOD(CryptoObjectType, GetTypeRestriction, (), (const, noexcept, override));
    MOCK_METHOD(AllowedUsageFlags, GetAllowedUsage, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsWritable, (), (const, noexcept, override));
    MOCK_METHOD(CryptoAlgId, GetPrimitiveId, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsValid, (), (const, noexcept, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
