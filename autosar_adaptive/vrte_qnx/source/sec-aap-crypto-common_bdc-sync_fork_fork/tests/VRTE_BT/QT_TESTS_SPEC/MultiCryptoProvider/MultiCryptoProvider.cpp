/// @copyright 2023 ETAS GmbH. All rights reserved.

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

/*
| **<Configuration>**
|   C1) CryptoAlgId = "RNG_GLOBAL"
|   C2) std::uint32_t count = 16
*/

// [C1]

// [C2]
std::uint32_t count = 16;

namespace ara
{
namespace crypto
{
namespace qt
{

std::string ispecSP1 = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP1";
std::string ispecSP2 = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP2";
std::string ispecSpnc = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_NOT_CONFIGURED";
std::string rngAlgName = "RNG/GLOBAL";
std::string stcAlgName = "CTR/AES-128";
std::string symAlgName = "AES-128";
std::string hashAlgName = "PBKDF2,SHA-1";
std::string tgtAlgname = "CMAC/AES-128";

TEST(MultiCryptoProvider_DynLoading, QT_1_DynamicLoadedProviders)
{
    //[TS1]
    const ara::core::InstanceSpecifier providerInstanceSpecifier(ispecSP1);
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(providerInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider);

    //[TS2]
    const ara::core::InstanceSpecifier providerInstanceSpecifier2(ispecSP2);
    auto cryptoProvider2 = ara::crypto::LoadCryptoProvider(providerInstanceSpecifier2);
    ASSERT_FALSE(cryptoProvider2);

    //[TS3]
    const ara::core::InstanceSpecifier providerInstanceSpecifierNc(ispecSpnc);
    auto cryptoProviderNc = ara::crypto::LoadCryptoProvider(providerInstanceSpecifierNc);
    ASSERT_FALSE(cryptoProviderNc);
    ASSERT_EQ(cryptoProviderNc, nullptr);

    //[TS4]
    auto rngGlobalAlgId = cryptoProvider->ConvertToAlgId(rngAlgName);
    ASSERT_TRUE(rngGlobalAlgId);

    auto ctx = cryptoProvider->CreateRandomGeneratorCtx(rngGlobalAlgId);
    ASSERT_TRUE(ctx.HasValue()) << "Error : " << ctx.Error().Message();

    //[TS5]
    const auto& rngCtx = ctx.Value();
    auto rngvalue = rngCtx->Generate(count);
    ASSERT_TRUE(rngvalue.HasValue());
    ASSERT_TRUE(rngvalue->size() == count);
    auto numbers = rngvalue.Value();
    for (long unsigned int i = 0; i < 16; i++)
    {
        ASSERT_TRUE(numbers[i] == static_cast<ara::core::Byte>(0xa));
    }

    //[TS6]
    CryptoAlgId streamCipherAlgId = cryptoProvider->ConvertToAlgId(stcAlgName);
    ASSERT_NE(streamCipherAlgId, kAlgIdUndefined);

    auto streamCipherProvider = cryptoProvider->CreateStreamCipherCtx(streamCipherAlgId);
    ASSERT_FALSE(streamCipherProvider.HasValue());

    //[TS7]
    CryptoAlgId symAlgId = cryptoProvider->ConvertToAlgId(symAlgName);
    ASSERT_NE(symAlgId, kAlgIdUndefined);

    auto symKeyProvider = cryptoProvider->GenerateSymmetricKey(symAlgId, kAllowDataEncryption);
    ASSERT_TRUE(symKeyProvider.HasValue());

    //[TS8]
    CryptoAlgId hashAlgId = cryptoProvider->ConvertToAlgId(hashAlgName);
    ASSERT_NE(hashAlgId, kAlgIdUndefined);

    auto keyDerivCtx = cryptoProvider->CreateKeyDerivationFunctionCtx(hashAlgId);
    ASSERT_TRUE(keyDerivCtx.HasValue()) << "Error : " << keyDerivCtx.Error().Message();

    keyDerivCtx.Value()->ConfigIterations(0);

    std::array<uint8_t, 16> seed{};
    for (long unsigned int i = 0; i < 16; i++)
    {
        seed.at(i) = (uint8_t)0xA5;
    }
    ReadOnlyMemRegion saltInput(seed);
    auto res = keyDerivCtx.Value()->AddSalt(saltInput);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    // auto targetAlgId = cryptoProvider->ConvertToAlgId(tgt_Algname);
    // ASSERT_NE(targetAlgId, kAlgIdUndefined);

    auto kdfres = keyDerivCtx.Value()->Init(ReadOnlyMemRegion{},
                                            ara::crypto::KeyAlgId::kAes128,
                                            kAllowDerivedKdfMaterial);
    ASSERT_TRUE(kdfres.HasValue()) << "Error : " << kdfres.Error().Message();
}

} // namespace qt
} // namespace crypto
} // namespace ara
