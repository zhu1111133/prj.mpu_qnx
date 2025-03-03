/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/decryptor_private_ctx.h"
#include "base_id_types.h"
#include "crypto_error_domain.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
// C2
const std::string kDecryptAlgId = "DEC/RSA-2048/PKCS1-v1_5";
// C3
const std::string kWrongAlgId = "WRONG";
// C4
const std::string kLocalRng = "RNG/LOCAL";
// C5
const std::string kC5KeyDataFile = "import_data/txt/decrypt_priv_rsa.txt";
// C6
const std::string kC6KeyDataFile = "import_data/txt/decrypt_priv_rsa_usgViolation.txt";
// C7
const std::vector<std::uint8_t> kC7Data{api::utils::bytes::fromHex(
    "00C208427286694544C0D09F23B27A2627B9402ECD2502A4DE2FF75E4432B7F69506031A60624F5252E0A4791FC962"
    "CF9EAAF2EF3E3AC5556C22AC6D7B6A625DDF53B6B53FE4581A278284420E443511F584982D263924144B03BDFDB6CD"
    "1A5D3BD60C44B3A9F7469D052C116CF418133B2EAEFB723BD7653F8ED299FCA749AE6A69544A227B959514E95C89E0"
    "AEEA5A262AE88B03F4FA2C4B51F9C704311253A4FF60AD28DA6E81445771CAD78DD8C2A5334F681F9D184289F468B3"
    "4AED421AE173C296F47110192A4397B9A2A9414526FE3ECD76A0D2EAD473E77F43BF3F47F94E18D0A2119F24778130"
    "988DF42CF04E3BF6208E7BDBC6C79394C90B43C1E7")};

// C8 
ReadOnlyMemRegion kC8emptyMem{};

// C9
const std::vector<std::uint8_t> kExpectedOutput{api::utils::bytes::fromHex(
    "73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f9682"
    "68ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c29707280293"
    "04f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e0056004c005600430"
    "02e0031003100320032003300330034003400350035003600360037003700380038308201bc06092a864886f70d010"
    "701a08201ad048201a930820")};

// C10
const ara::core::InstanceSpecifier kC10InstanceSpecifier{api::utils::kDummyCPInstanceSpecifier};

// C11
const std::string kC11PrivKeyAlgId = "RSA-2048";

TEST(DecryptorPrivate, QT_1)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider) << "[TS1] LoadCryptoProvider failed";

    // [TS2]
    auto algId = cryptoProvider->ConvertToAlgId(kWrongAlgId);
    auto failRes1 = cryptoProvider->CreateDecryptorPrivateCtx(algId);
    ASSERT_FALSE(failRes1.HasValue()) << "[TS2] CreateDecryptorPrivateCtx should fail";
    ASSERT_TRUE(failRes1.CheckError(ara::crypto::CryptoErrc::kUnknownIdentifier))
        << "[TS2] Expected kUnknownIdentifier, got: " << failRes1.Error().Message();
    // add_crypto_qt(TARGET qt_Decryptor SOURCES Decryptor/Decryptor.cpp)

    // [TS3]
    algId = cryptoProvider->ConvertToAlgId(kLocalRng);
    auto failRes2 = cryptoProvider->CreateDecryptorPrivateCtx(algId);
    ASSERT_FALSE(failRes2.HasValue()) << "[TS3] CreateDecryptorPrivateCtx should fail";
    ASSERT_TRUE(failRes2.CheckError(ara::crypto::CryptoErrc::kInvalidArgument))
        << "[TS2] Expected kInvalidArgument, got: " << failRes2.Error().Message();

    // [TS4]
    algId = cryptoProvider->ConvertToAlgId(kDecryptAlgId);
    auto createRes = cryptoProvider->CreateDecryptorPrivateCtx(algId);
    ASSERT_TRUE(createRes.HasValue())
        << "[TS4] CreateDecryptorPrivateCtx failed: " << createRes.Error().Message();
    auto decryptorCtx = std::move(createRes).Value();
    ASSERT_TRUE(decryptorCtx) << "[TS4] Invalid DecryptorPrivateCtx";

    // [TS5]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);
    auto invalidKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC6KeyDataFile);
    ASSERT_TRUE(invalidKey.HasValue());

    // [TS6]
    auto setKeyRes1 = decryptorCtx->SetKey(*invalidKey.Value());
    ASSERT_FALSE(setKeyRes1.HasValue());
    ASSERT_TRUE(setKeyRes1.CheckError(ara::crypto::CryptoErrc::kUsageViolation));

    // [TS7]
    auto validKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC5KeyDataFile);
    ASSERT_TRUE(validKey.HasValue());

    // [TS8]
    auto setKeyRes2 = decryptorCtx->SetKey(*validKey.Value());
    ASSERT_TRUE(setKeyRes2.HasValue());
}

TEST(DecryptorPrivate, QT_2)
{
    // [TS1]
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(cryptoProvider) << "[TS1] LoadCryptoProvider failed";

    // [TS2]
    auto algId = cryptoProvider->ConvertToAlgId(kDecryptAlgId);
    auto createRes = cryptoProvider->CreateDecryptorPrivateCtx(algId);
    ASSERT_TRUE(createRes.HasValue())
        << "[TS2] CreateDecryptorPrivateCtx failed: " << createRes.Error().Message();
    auto decryptorCtx = std::move(createRes).Value();
    ASSERT_TRUE(decryptorCtx) << "[TS2] Invalid DecryptorPrivateCtx";

    // [TS3]
    auto processEmpty = decryptorCtx->ProcessBlock(kC7Data);
    ASSERT_FALSE(processEmpty.HasValue()) << "[TS3] Expected error, got value";
    ASSERT_TRUE(processEmpty.CheckError(ara::crypto::CryptoErrc::kUninitializedContext))
        << "[TS3] Expected kUninitializedContext, got: " << processEmpty.Error().Message();

    // [TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);
    auto privKey =
        util::ImportSecuredObjFromFile<cryp::PrivateKey>(*cryptoProvider, *ksp, kC5KeyDataFile);
    ASSERT_TRUE(privKey.HasValue());

    // [TS5]
    auto setKeyRes = decryptorCtx->SetKey(*privKey.Value());
    ASSERT_TRUE(setKeyRes.HasValue()) << "[TS5] SetKey failed: " << setKeyRes.Error().Message();

    // [TS6]
    auto processEmpty1 = decryptorCtx->ProcessBlock(kC8emptyMem, false);
    ASSERT_FALSE(processEmpty.HasValue()) << "[TS6] Expected error, got value";
    ASSERT_TRUE(processEmpty1.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));

    // [TS7]
    auto processBlkRes = decryptorCtx->ProcessBlock(kC7Data);
    ASSERT_TRUE(processBlkRes.HasValue())
        << "[TS7] ProcessBlock failed: " << processBlkRes.Error().Message();

    // [TS8]
    auto encrypted = processBlkRes.Value();
    ASSERT_TRUE(api::utils::bytes::eq(encrypted, kExpectedOutput))
        << "[TS9] Encrypted data does not match expected result";

    // [TS9]
    auto service = decryptorCtx->GetCryptoService();
    ASSERT_TRUE(service) << "[TS9] Got invalid CryptoService";

    // [TS10]
    decryptorCtx->Reset();
    ASSERT_FALSE(decryptorCtx->IsInitialized()) << "[TS10] Context is expected to be uninitialized";
}

TEST(DecryptorPrivate, QT_3)
{
    //[TS1]
    auto provider1 = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider1);

    //[TS2]
    auto provider2 = LoadCryptoProvider(kC10InstanceSpecifier);
    ASSERT_TRUE(provider2);

    //[TS3]
    auto algId = provider1->ConvertToAlgId(kDecryptAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto ctxRes = provider1->CreateDecryptorPrivateCtx(algId);
    ASSERT_TRUE(ctxRes.HasValue());
    auto& decryptorCtx = ctxRes.Value();

    //[TS4]
    auto privateKey = provider2->GeneratePrivateKey(provider2->ConvertToAlgId(kC11PrivKeyAlgId),
                                                    kAllowDataDecryption);
    ASSERT_TRUE(privateKey.HasValue());
    auto& key = privateKey.Value();

    //[TS5]
    auto setKeyRes = decryptorCtx->SetKey(*key);
    ASSERT_TRUE(setKeyRes.CheckError(ara::crypto::CryptoErrc::kIncompatibleObject));
}

} // namespace qt
} // namespace crypto
} // namespace ara
