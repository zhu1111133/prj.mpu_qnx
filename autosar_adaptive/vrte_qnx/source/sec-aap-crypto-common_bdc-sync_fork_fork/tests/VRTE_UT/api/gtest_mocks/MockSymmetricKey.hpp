/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKSYMMETRICKEY_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKSYMMETRICKEY_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/cryobj/symmetric_key.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockSymmetricKey : public cryp::SymmetricKey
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
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
