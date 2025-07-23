/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKPUBLICKEY_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKPUBLICKEY_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/cryobj/public_key.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockPublicKey : public PublicKey
{
public:
    MOCK_METHOD(CryptoPrimitiveId::Uptr, GetCryptoPrimitiveId, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsSession, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsExportable, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, GetObjectId, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, HasDependence, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetPayloadSize, (), (const, noexcept, override));
    MOCK_METHOD(core::Result<void>, Save, (IOInterface & container), (const, noexcept, override));
    MOCK_METHOD(AllowedUsageFlags, GetAllowedUsage, (), (const, noexcept, override));
    MOCK_METHOD(bool, CheckKey, (bool strongCheck), (const, noexcept, override));
    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                HashPublicKey,
                (HashFunctionCtx & hashFunc),
                (const, noexcept, override));
    MOCK_METHOD(core::Result<core::Vector<core::Byte>>,
                ExportPublicly,
                (FormatId formatId),
                (const, noexcept, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
