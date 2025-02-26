/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKKEYDERIVATIONFUNCTIONCTX_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKKEYDERIVATIONFUNCTIONCTX_HPP_

#include "gmock/gmock.h"

#include "ara/crypto/cryp/key_derivation_function_ctx.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockKeyDerivationFunctionCtx : public KeyDerivationFunctionCtx
{
public:
    MOCK_METHOD(ara::core::Result<void>, AddSalt, (ReadOnlyMemRegion salt), (noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                AddSecretSalt,
                (const SecretSeed& salt),
                (noexcept, override));

    MOCK_METHOD(std::uint32_t, ConfigIterations, (std::uint32_t iterations), (noexcept, override));

    MOCK_METHOD(ara::core::Result<SymmetricKey::Uptrc>,
                DeriveKey,
                (bool isSession, bool isExportable),
                (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<SecretSeed::Uptrc>,
                DeriveSeed,
                (bool isSession, bool isExportable),
                (const, noexcept, override));

    MOCK_METHOD(ExtensionService::Uptr, GetExtensionService, (), (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetKeyIdSize, (), (const, noexcept, override));

    MOCK_METHOD(AlgId, GetTargetAlgId, (), (const, noexcept, override));

    MOCK_METHOD(AllowedUsageFlags, GetTargetAllowedUsage, (), (const, noexcept, override));

    MOCK_METHOD(std::size_t, GetTargetKeyBitLength, (), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                Init,
                (ReadOnlyMemRegion targetKeyId,
                 AlgId targetAlgId,
                 AllowedUsageFlags allowedUsage,
                 ReadOnlyMemRegion ctxLabel),
                (noexcept, override));

    MOCK_METHOD(ara::core::Result<void>, Reset, (), (noexcept, override));

    MOCK_METHOD(ara::core::Result<void>,
                SetSourceKeyMaterial,
                (const RestrictedUseObject& sourceKM),
                (noexcept, override));

    MOCK_METHOD(CryptoPrimitiveId::Uptr, GetCryptoPrimitiveId, (), (const, noexcept, override));

    MOCK_METHOD(bool, IsInitialized, (), (const, noexcept, override));

    MOCK_METHOD(CryptoProvider&, MyProvider, (), (const, noexcept, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
