/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKHASHFUNCTION_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKHASHFUNCTION_HPP_

#include "gmock/gmock.h"
#include "ara/crypto/cryp/hash_function_ctx.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{


class MockHashFunction : public cryp::HashFunctionCtx
{
public:

   // MOCK_METHOD(AllowedUsageFlags, GetAllowedUsage, (), (const, noexcept, override));
    MOCK_METHOD(cryp::CryptoPrimitiveId::Uptr, GetCryptoPrimitiveId, (), (const, noexcept, override));
    MOCK_METHOD(DigestService::Uptr, GetDigestService, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Start, (ReadOnlyMemRegion), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Start, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Start, (const SecretSeed&), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,Update, (const RestrictedUseObject&), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Update, (ReadOnlyMemRegion), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Update, (std::uint8_t), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, Finish, (), (noexcept, override));
    MOCK_METHOD( ara::core::Result<std::size_t>, Finish,(ReadWriteMemRegion output),( noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, GetDigest, (std::size_t), (const, noexcept, override));
    MOCK_METHOD( ara::core::Result<std::size_t>, GetDigest,(ReadWriteMemRegion output, std::size_t offset), (const, noexcept,override));
    MOCK_METHOD(bool, IsInitialized, (), (const, noexcept, override));
    MOCK_METHOD(CryptoProvider&, MyProvider, (), (const, noexcept, override));

};

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
