/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_SIGNATURE_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_SIGNATURE_HPP_

#include "ara/crypto/cryp/cryobj/signature.h"
#include "gmock/gmock.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockSignature : public cryp::Signature
{
public:
    MOCK_METHOD(cryp::CryptoPrimitiveId::AlgId, GetHashAlgId, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetRequiredHashSize, (), (const, noexcept, override));
    MOCK_METHOD(cryp::CryptoPrimitiveId::Uptr,
                GetCryptoPrimitiveId,
                (),
                (const, noexcept, override));
    MOCK_METHOD(bool, IsSession, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsExportable, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, GetObjectId, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, HasDependence, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetPayloadSize, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Save, (IOInterface&), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>,
                ExportPublicly,
                (FormatId),
                (const, noexcept, override));
};

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
