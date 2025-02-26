#include "QT_Utils.hpp"
#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/msg_recovery_public_ctx.h"
#include "crypto_error_domain.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
/*
| **<Configuration>**
|   C1) InstanceSpecifier = "wolfssl"
|   C2) CryptoAlgId = "REC/RSA-2048"
|   C3) :ref:`KeyData-20`
|   C4) :ref:`KeyData-46`
|   C5) :ref:`KeyData-50`
|   C6) ReadOnlyMemRegion emptyMemRegion = {}
|   C7) ReadOnlyMemRegion sigEncodeOutput =
"7026823aea6442453de3f7f8ee79939097097b5b77b676a9a07eed987ea74bb3e9e1872ca83d496b7ef21b93a86d174bc941cb67a310704478c3c62ce71fb9a52f2ac00260a267eb30275e346cae436b2907f2b547d21431eaf505e83c7241c4b21f157753be9a2e1b481fa477bff5b0987541af231a2a879822d63d5afcc0bc6c2011608877598795bfdcbcb16016c972e9dc657f75af5ebd87f38ede29ba95a9072b829d770f04a24b6f5e6b16446b0f693027fa948816db1b1847d10f3a1929d0bb5574b68570c75a42ef40a3a742f5f28bd5de7faa3af11f1a4a2148a2f4ff9c49ee4d6330095c943ab602586a628522c4fe5954dbd202270db7908458e4"
|   C8) ReadOnlyMemRegion msg = "7bac2b252db447af09b67a55a4e955840ae1d6731075d9eb2a9375783ed553ff"
|   C9) const uint8_t msgErr[256]{0}
*/

// C1
const ara::core::InstanceSpecifier kC1InstanceSpecifier{"wolfssl"};
// C2
const std::string kC2AlgId = "REC/RSA-2048";
// C3
const std::string kC3KeyDataFile = "import_data/txt/verify_ed25519_key_encapsulator.txt";
// C4
const std::string kC4KeyDataFile = "import_data/txt/encryptor_pub_usageViolation.txt";
// C5
const std::string kC5KeyDataFile = "import_data/txt/rsa_pubKey_verification.txt";
// C6
ReadOnlyMemRegion kC6emptyMem{};
// C7
const std::vector<std::uint8_t> kC7CipherText{api::utils::bytes::fromHex(
    "7026823aea6442453de3f7f8ee79939097097b5b77b676a9a07eed987ea74bb3e9e1872ca83d496b7ef21b93a86d17"
    "4bc941cb67a310704478c3c62ce71fb9a52f2ac00260a267eb30275e346cae436b2907f2b547d21431eaf505e83c72"
    "41c4b21f157753be9a2e1b481fa477bff5b0987541af231a2a879822d63d5afcc0bc6c2011608877598795bfdcbcb1"
    "6016c972e9dc657f75af5ebd87f38ede29ba95a9072b829d770f04a24b6f5e6b16446b0f693027fa948816db1b1847"
    "d10f3a1929d0bb5574b68570c75a42ef40a3a742f5f28bd5de7faa3af11f1a4a2148a2f4ff9c49ee4d6330095c943a"
    "b602586a628522c4fe5954dbd202270db7908458e4")};

// C8
const std::vector<std::uint8_t> kC8PlainText{
    api::utils::bytes::fromHex("7bac2b252db447af09b67a55a4e955840ae1d6731075d9eb2a9375783ed553ff")};

// C9
const uint8_t kC9msgErr[256]{0};

// C10
const std::size_t kC10validSize = 240;

// Tests are disabled due to missing/incorrect implementation.
// A new feature will be created to cover the above.

TEST(MsgRecoveryPublic, DISABLED_QT_1)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateMsgRecoveryPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    //[TS3]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC3KeyDataFile);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    //[TS4]
    auto setKeyResult = ctxVal->SetKey(*pubKey.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kIncompatibleObject));

    // [TS5]
    pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC4KeyDataFile);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    setKeyResult = ctxVal->SetKey(*pubKey.Value());
    ASSERT_FALSE(setKeyResult.HasValue());
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kUsageViolation));

    // [TS6]
    pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC5KeyDataFile);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    setKeyResult = ctxVal->SetKey(*pubKey.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    // [TS7]
    auto resExtService = ctxVal->GetExtensionService();
    ASSERT_NE(resExtService, nullptr);

    // [TS8]
    auto resInputSz = ctxVal->GetMaxInputSize();
    ASSERT_EQ(resInputSz, kC10validSize);

    // [TS9]
    auto resOutSz = ctxVal->GetMaxOutputSize();
    ASSERT_EQ(resOutSz, kC10validSize);

    // [TS10]
    auto resetRes = ctxVal->Reset();
    ASSERT_TRUE(resetRes.HasValue());
    ASSERT_FALSE(ctxVal->IsInitialized());
}

TEST(MsgRecoveryPublic, DISABLED_QT_2)
{
    //[TS1]
    auto provider = LoadCryptoProvider(kC1InstanceSpecifier);
    ASSERT_TRUE(provider);

    //[TS2]
    auto algId = provider->ConvertToAlgId(kC2AlgId);
    ASSERT_NE(algId, kAlgIdUndefined);
    auto ctx = provider->CreateMsgRecoveryPublicCtx(algId);
    ASSERT_TRUE(ctx.HasValue());
    auto& ctxVal = ctx.Value();

    // [TS3]
    auto resUninitCtx = ctxVal->DecodeAndVerify(kC6emptyMem);
    ASSERT_FALSE(resUninitCtx.HasValue());
    ASSERT_TRUE(resUninitCtx.CheckError(CryptoErrc::kUninitializedContext));

    //[TS4]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto pubKey = util::ImportSecuredObjFromFile<cryp::PublicKey>(*provider, *ksp, kC5KeyDataFile);
    ASSERT_TRUE(pubKey);
    ASSERT_TRUE(pubKey.HasValue());

    //[TS5]
    auto setKeyResult = ctxVal->SetKey(*pubKey.Value());
    ASSERT_TRUE(setKeyResult.HasValue());

    //[TS6]
    auto resDecodeFailed = ctxVal->DecodeAndVerify(kC6emptyMem);
    ASSERT_FALSE(resDecodeFailed.HasValue());
    ASSERT_TRUE(resDecodeFailed.CheckError(CryptoErrc::kInvalidInputSize));

    // [TS7]
    resDecodeFailed = ctxVal->DecodeAndVerify(kC9msgErr);
    ASSERT_FALSE(resDecodeFailed.HasValue());
    ASSERT_TRUE(resDecodeFailed.CheckError(CryptoErrc::kAuthTagNotValid));

    // [TS8]
    auto resDecVer = ctxVal->DecodeAndVerify(kC7CipherText);
    ASSERT_TRUE(resDecVer.HasValue());
    ASSERT_TRUE(api::utils::bytes::eq(resDecVer.Value(), kC8PlainText));
}

} // namespace qt
} // namespace crypto
} // namespace ara
