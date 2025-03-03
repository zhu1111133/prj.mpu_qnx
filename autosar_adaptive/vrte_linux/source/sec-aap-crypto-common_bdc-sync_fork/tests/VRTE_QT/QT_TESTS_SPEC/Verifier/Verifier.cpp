#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace
{
const std::string kC1KeyData = "import_data/txt/sign_rsa_pkcs1.txt";
const std::string kC2KeyData = "import_data/txt/verify_ed25519.txt";
const std::string kC3KeyData = "import_data/txt/verify_rsa_pkcs1_2.txt";
const std::string kC4KeyData = "import_data/txt/verify_rsa_pkcs1.txt";

const char* kC5AlgId{"RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"};
const char* kC6AlgId{"RSASSA/PKCS1-v1_5,SHA-512,RSA-2048"};
const char* kC7AlgId{"SHA-512"};
const char* kC8AlgId{"SHA-256"};

const auto kC9 = api::utils::bytes::fromHex("00010203040506070809A0B0C0D0E0A1");
const auto kC10 = api::utils::bytes::fromHex("00010203040506070809A0B0C0D0E0F0");
const auto kC11 = api::utils::bytes::fromHex("0102");

// clang-format off
const auto kC12 = api::utils::bytes::fromHex("6918d6328ca0a8b64bbe81d91cdea519911b59fc2dbd53af76006fec4b18a320787135ce883b2b2edb26041bf86aa52c230b9620335b6e7f9ec08c7ed6b70823d819e9ab019e9929249f966fdb2069311a0ddc680ac468f514d4ed873b04a6beb0985b91a0cfd8ed51b09f9e6d06da739eaa939d5a00275901c4f8cf25076339");

const auto kC13 = api::utils::bytes::fromHex("794d0a45bc9fc6febb586e319dfa6924c888594802b9deb9668963fdb309bf02817960a7457106fc474f91601436e8954cbb6815350b2c51b53c968d2c48cc1799550d5d03b41f6e5a8c3c264d2e2fe0b5b8ff53fdcb9dd111c985cb488d7086e6548b4077ec00721c9cb500fe07a031c2030e8ad1dd0112c34ffd9091d77a187aac8661b298eee39eb615f9715c4c48a6762ede55a466ec7f3cdb6a937cfc80188a85d8f8d3a2a80b199ce5e6375af8f02f06d706a34d9cf38318903965db54aaa7d3fa7a7ee58034cd58c8435739c8906366e2ddba293f2fb2c15f07fa4951014471e7f677d3bdacffc4c68a906e08d68b39f9010746cbacd22980cee73e8d");
// clang-format on

/*
Test vectors from
https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Algorithm-Validation-Program/documents/dss/186-2rsatestvectors.zip

n =
a911245a2cfb33d8ee375df9439f74e669c03a8d9acad25bd27acf3cd8bea7eb9dbe470155c7c72782c94861f7b573cd325639fb070e9ba6e621991aefa45106182e4d264be7068035595d7549052989b3e7fd04cabc94012c1278a0ef8672b1a51dd1a9e276816ba497dea24b4febe3dd8e977707bcd230ca6fb6f8a8bff9e6ba24fbadcd93f00126b19b396a38e6ef86d18fef945b9154c1963fb488c7025953511f86d05638bfe056493730bc6778446e59cd3c5c3acf07a0a3a64943793652f10e3292aa7a6d25a03181cc6f6ba0658d909e59ce2a02bacc9766fd8c4fbd4ed9c23a866844b8a794d49e505f9f944870a71aadbe5338039825c2dff81af3

e = 010001

d =
290d117f97d672f3647c2b24402832b153d22a25820567688645ed95ffa6e38d116347486ab4b485c27aef4962653bb60257ef82256785a1d3d52aa0e0b94c37279dee7bb308688aaee98108de6f1373ed2c12429c9b8770756c12c03908b346b129f963bfaa38a8937190cc656f057ef1a812dd0312f51285c4f46f9241f3028ea6a61db0e9255976469f5d5542ced55ee2d6f4afe766c0a70f49871d369dd8f3a82a7141639efd4a1f4a4009821c3c2b9f5c5f5eef99a5f00fbd8bc8191a3654e8f8d8ce12d90e5ff2a4c530b76306c8c56e0549a6f277ab2af3a60cccbf4bb4b2cb47f04f211f8b86aa653bf6913f3b5ed190c51b5958e40597a2dfd30061

Msg =
6918d6328ca0a8b64bbe81d91cdea519911b59fc2dbd53af76006fec4b18a320787135ce883b2b2edb26041bf86aa52c230b9620335b6e7f9ec08c7ed6b70823d819e9ab019e9929249f966fdb2069311a0ddc680ac468f514d4ed873b04a6beb0985b91a0cfd8ed51b09f9e6d06da739eaa939d5a00275901c4f8cf25076339

S =
794d0a45bc9fc6febb586e319dfa6924c888594802b9deb9668963fdb309bf02817960a7457106fc474f91601436e8954cbb6815350b2c51b53c968d2c48cc1799550d5d03b41f6e5a8c3c264d2e2fe0b5b8ff53fdcb9dd111c985cb488d7086e6548b4077ec00721c9cb500fe07a031c2030e8ad1dd0112c34ffd9091d77a187aac8661b298eee39eb615f9715c4c48a6762ede55a466ec7f3cdb6a937cfc80188a85d8f8d3a2a80b199ce5e6375af8f02f06d706a34d9cf38318903965db54aaa7d3fa7a7ee58034cd58c8435739c8906366e2ddba293f2fb2c15f07fa4951014471e7f677d3bdacffc4c68a906e08d68b39f9010746cbacd22980cee73e8d

*/

} // namespace

class VerifierPublic : public ::testing::Test
{
protected:
    ara::crypto::cryp::CryptoProvider::Uptr mProvider;

    CryptoAlgId mC5AlgId;
    CryptoAlgId mC6AlgId;
    CryptoAlgId mC7AlgId;
    CryptoAlgId mC8AlgId;

    void SetUp() override
    {
        mProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        ASSERT_TRUE(mProvider);

        mC5AlgId = mProvider->ConvertToAlgId(kC5AlgId);
        ASSERT_NE(mC5AlgId, kAlgIdUndefined);

        mC6AlgId = mProvider->ConvertToAlgId(kC6AlgId);
        ASSERT_NE(mC6AlgId, kAlgIdUndefined);

        mC7AlgId = mProvider->ConvertToAlgId(kC7AlgId);
        ASSERT_NE(mC7AlgId, kAlgIdUndefined);

        mC8AlgId = mProvider->ConvertToAlgId(kC8AlgId);
        ASSERT_NE(mC8AlgId, kAlgIdUndefined);
    }
};

TEST_F(VerifierPublic, QT_1)
{
    // [TS1]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult);
    ASSERT_TRUE(verifierResult.HasValue()) << "[TS1] " << verifierResult.Error().Message();
    auto& verifier = verifierResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    {
        auto publicKeyResult =
            util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC3KeyData);

        ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS2] " << publicKeyResult.Error().Message();
        auto& publicKey = publicKeyResult.Value();

        // [TS3]
        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_FALSE(setKeyResult.HasValue());
        ASSERT_TRUE(setKeyResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    }

    // [TS4]
    {
        auto publicKeyResult =
            util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
        ASSERT_TRUE(publicKeyResult) << "[TS4]";
        ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS4] " << publicKeyResult.Error().Message();
        auto& publicKey = publicKeyResult.Value();

        // [TS5]
        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setKeyResult) << "[TS5]";
        ASSERT_TRUE(setKeyResult.HasValue()) << "[TS5] " << setKeyResult.Error().Message();
    }

    // [TS6]
    {
        auto publicKeyResult =
            util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC2KeyData);
        ASSERT_TRUE(publicKeyResult) << "[TS6]";
        ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS6] " << publicKeyResult.Error().Message();
        auto& publicKey = publicKeyResult.Value();

        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_FALSE(setKeyResult.HasValue());
        ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kIncompatibleObject))
            << "[TS6] " << setKeyResult.Error().Message();
    }

    // [TS7]
    {
        const ara::core::InstanceSpecifier kDummyCpInstanceSpecifier{"dummyCP"};

        auto otherProvider = LoadCryptoProvider(kDummyCpInstanceSpecifier);
        ASSERT_TRUE(otherProvider) << "[TS7]";

        auto algId = KeyAlgId::kRsa2048;
        auto privateKeyResult =
            otherProvider->GeneratePrivateKey(algId, ara::crypto::kAllowVerification);
        ASSERT_TRUE(privateKeyResult) << "[TS7] " << privateKeyResult.Error().Message();
        auto& privateKey = privateKeyResult.Value();
        ASSERT_TRUE(privateKey) << "[TS7]";

        auto publicKeyResult = privateKey->GetPublicKey();
        ASSERT_TRUE(publicKeyResult) << "[TS7] " << publicKeyResult.Error().Message();
        auto& publicKey = publicKeyResult.Value();
        ASSERT_TRUE(publicKey) << "[TS7]";

        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kIncompatibleArguments))
            << "[TS7] "
            << ((setKeyResult) ? "expected error, got value" : setKeyResult.Error().Message());
    }
}

TEST_F(VerifierPublic, QT_2)
{
    // [TS1]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult) << "[TS1] " << verifierResult.Error().Message();
    ASSERT_TRUE(verifierResult.HasValue());
    auto& verifier = verifierResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto publicKeyResult =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
    ASSERT_TRUE(publicKeyResult) << "[TS2]";
    ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS2] " << publicKeyResult.Error().Message();
    auto& publicKey = publicKeyResult.Value();

    // [TS3]
    auto setKeyResult = verifier->SetKey(*publicKey);
    ASSERT_TRUE(setKeyResult) << "[TS3] " << setKeyResult.Error().Message();

    // [TS4]
    auto hashFnResult = mProvider->CreateHashFunctionCtx(mC8AlgId);
    ASSERT_TRUE(hashFnResult) << "[TS4] " << hashFnResult.Error().Message();
    auto& hashFn = hashFnResult.Value();
    ASSERT_TRUE(hashFn) << "[TS4]";

    // [TS5]
    {
        auto startResult = hashFn->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS5] " << startResult.Error().Message();

        auto updateResult = hashFn->Update(kC12);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS5] " << updateResult.Error().Message();

        auto finishResult = hashFn->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS5] " << finishResult.Error().Message();
    }

    // [TS6]
    auto signatureResult = mProvider->CreateSignature(mC5AlgId, kC13, *publicKey, mC8AlgId);
    ASSERT_TRUE(signatureResult) << "[TS6] " << signatureResult.Error().Message();
    ASSERT_TRUE(*signatureResult) << "[TS6] signature is null";

    // [TS7]
    auto hashAlgId = signatureResult.Value()->GetHashAlgId();
    ASSERT_EQ(hashAlgId, CtxAlgId::SHA_256);

    // [TS8]
    {
        auto verifyPreHashedResult = verifier->VerifyPrehashed(*hashFn, *signatureResult.Value());
        ASSERT_TRUE(verifyPreHashedResult.HasValue())
            << "[TS7] " << verifyPreHashedResult.Error().Message();

        ASSERT_TRUE(*verifyPreHashedResult) << "[TS7]";
    }
}

TEST_F(VerifierPublic, QT_3)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS1]
    auto publicKeyResult =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
    ASSERT_TRUE(publicKeyResult) << "[TS1]";
    ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS1] " << publicKeyResult.Error().Message();
    auto& publicKey = publicKeyResult.Value();

    // [TS2]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult) << "[TS2] " << verifierResult.Error().Message();
    auto& verifier = verifierResult.Value();
    ASSERT_TRUE(verifierResult) << "[TS2]";

    // [TS3]
    auto hashFnResult1 = mProvider->CreateHashFunctionCtx(mC8AlgId);
    ASSERT_TRUE(hashFnResult1) << "[TS3] " << hashFnResult1.Error().Message();
    auto& hashFn = hashFnResult1.Value();
    ASSERT_TRUE(hashFn) << "[TS3] ";

    // [TS4]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC10);
        ASSERT_FALSE(verifyResult.HasValue());
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kProcessingNotFinished));
    }

    // [TS6]
    {
        auto startResult = hashFn->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS6] " << startResult.Error().Message();

        auto updateResult = hashFn->Update(kC9);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS6] " << updateResult.Error().Message();

        auto finishResult = hashFn->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS6] " << finishResult.Error().Message();
    }

    // [TS7]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC10);
        ASSERT_FALSE(verifyResult.HasValue()) << "[TS7]";
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kUninitializedContext))
            << "[TS7]" << verifyResult.Error().Message();
    }

    // [TS8]
    {
        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setKeyResult.HasValue()) << "[TS8] " << setKeyResult.Error().Message();
    }

    // [TS9]
    auto hashFnResult2 = mProvider->CreateHashFunctionCtx(mC7AlgId);
    ASSERT_TRUE(hashFnResult2.HasValue()) << "[TS9] " << hashFnResult2.Error().Message();
    auto& hashFnInvalid = hashFnResult2.Value();
    ASSERT_TRUE(hashFnInvalid) << "[TS9] ";

    // [TS10]
    {
        auto startResult = hashFnInvalid->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS10] " << startResult.Error().Message();

        auto updateResult = hashFnInvalid->Update(kC9);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS10] " << updateResult.Error().Message();

        auto finishResult = hashFnInvalid->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS10] " << finishResult.Error().Message();
    }

    // [TS11]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFnInvalid, kC10);
        ASSERT_FALSE(verifyResult.HasValue());
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidArgument));
    }

    // [TS11]
    {
        auto startResult = hashFn->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS11] " << startResult.Error().Message();

        auto updateResult = hashFn->Update(kC12);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS11] " << updateResult.Error().Message();

        auto finishResult = hashFn->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS11] " << finishResult.Error().Message();
    }

    // [TS13]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC13);
        ASSERT_TRUE(verifyResult.HasValue()) << "[TS13]" << verifyResult.Error().Message();
        ASSERT_TRUE(*verifyResult) << "[TS13] verification failed";
    }
}

TEST_F(VerifierPublic, QT_4)
{
    // [TS1]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult.HasValue()) << "[TS1] " << verifierResult.Error().Message();
    auto& verifier = verifierResult.Value();
    ASSERT_TRUE(verifierResult) << "[TS4]";

    // [TS2]

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto publicKeyResult =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
    ASSERT_TRUE(publicKeyResult) << "[TS2]";
    ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS2] " << publicKeyResult.Error().Message();
    auto& publicKey = publicKeyResult.Value();

    // [TS3]
    auto hashFnResult = mProvider->CreateHashFunctionCtx(mC8AlgId);
    ASSERT_TRUE(hashFnResult.HasValue()) << "[TS3] " << hashFnResult.Error().Message();
    auto& hashFn = hashFnResult.Value();
    ASSERT_TRUE(hashFn) << "[TS3]";

    {
        auto startResult = hashFn->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS3] " << startResult.Error().Message();

        auto updateResult = hashFn->Update(kC9);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS3] " << updateResult.Error().Message();

        auto finishResult = hashFn->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS3] " << finishResult.Error().Message();
    }

    // [TS4]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC13);
        ASSERT_FALSE(verifyResult.HasValue()) << "[TS8] " << verifyResult.Error().Message();
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kUninitializedContext));
    }

    // [TS5]
    {
        auto setPubKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setPubKeyResult.HasValue()) << "[TS9] " << setPubKeyResult.Error().Message();
    }

    // [TS6]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC11);
        ASSERT_FALSE(verifyResult.HasValue());
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidInputSize));
    }

    // [TS7]
    {
        auto startResult = hashFn->Start();
        ASSERT_TRUE(startResult.HasValue()) << "[TS10] " << startResult.Error().Message();

        auto updateResult = hashFn->Update(kC12);
        ASSERT_TRUE(updateResult.HasValue()) << "[TS10] " << updateResult.Error().Message();
    }

    // [TS8]
    {
        auto verifyResult = verifier->VerifyPrehashed(*hashFn, kC13);
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kProcessingNotFinished))
            << "[TS11] "
            << ((verifyResult) ? "expected error, got value" : verifyResult.Error().Message());
    }

    // [TS9]
    {
        auto finishResult = hashFn->Finish();
        ASSERT_TRUE(finishResult.HasValue()) << "[TS12] " << finishResult.Error().Message();
    }

    auto getDigestResult = hashFn->GetDigest();
    ASSERT_TRUE(getDigestResult.HasValue()) << "[TS12] " << getDigestResult.Error().Message();

    const auto hashValue = ReadOnlyMemRegion{
        reinterpret_cast<const std::uint8_t*>(getDigestResult->data()),
        getDigestResult->size(),
    };

    // [TS10]
    auto signatureResult = mProvider->CreateSignature(mC5AlgId, kC13, *publicKey, mC8AlgId);
    ASSERT_TRUE(signatureResult) << signatureResult.Error().Message();
    ASSERT_TRUE(*signatureResult) << "null object";

    // [TS11]
    {
        auto verifyResult =
            verifier->VerifyPrehashed(mC7AlgId, hashValue, *signatureResult.Value());
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidArgument))
            << "[TS13] "
            << ((verifyResult) ? "expected error, got value" : verifyResult.Error().Message());
    }

    // [TS12]
    {
        auto verifierResult2 = mProvider->CreateVerifierPublicCtx(mC6AlgId);
        ASSERT_TRUE(verifierResult2.HasValue()) << "[TS12] " << verifierResult2.Error().Message();

        {
            auto setPubKeyResult = verifierResult2.Value()->SetKey(*publicKey);
            ASSERT_TRUE(setPubKeyResult.HasValue())
                << "[TS12] " << setPubKeyResult.Error().Message();
        }

        auto verifyResult =
            verifierResult2.Value()->VerifyPrehashed(mC7AlgId, hashValue, *signatureResult.Value());
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kIncompatibleObject))
            << "[TS13] "
            << ((verifyResult) ? "expected error, got value" : verifyResult.Error().Message());
    }

    // [TS13]
    {
        auto verifyResult =
            verifier->VerifyPrehashed(mC8AlgId, hashValue, *signatureResult.Value());
        ASSERT_TRUE(verifyResult) << verifyResult.Error().Message();
        ASSERT_TRUE(*verifyResult);
    }

    {
        // [TS14]
        auto publicKeyResult2 =
            util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC3KeyData);
        ASSERT_TRUE(publicKeyResult2);
        ASSERT_TRUE(publicKeyResult2.HasValue()) << publicKeyResult2.Error().Message();
        auto& publicKey2 = publicKeyResult2.Value();

        // [TS15]
        auto signatureResult2 = mProvider->CreateSignature(mC5AlgId, kC13, *publicKey2, mC8AlgId);
        ASSERT_TRUE(signatureResult2) << signatureResult2.Error().Message();
        ASSERT_TRUE(*signatureResult2) << "null object";

        // [TS16]
        auto verifyResult =
            verifier->VerifyPrehashed(mC8AlgId, hashValue, *signatureResult2.Value());
        ASSERT_FALSE(verifyResult);
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kBadObjectReference));
    }
}

TEST_F(VerifierPublic, QT_5)
{
    // [TS1]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto publicKeyResult =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
    ASSERT_TRUE(publicKeyResult) << "[TS1]";
    ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS1] " << publicKeyResult.Error().Message();
    auto& publicKey = publicKeyResult.Value();

    // [TS2]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult.HasValue()) << "[TS3] " << verifierResult.Error().Message();
    auto& verifier = verifierResult.Value();
    ASSERT_TRUE(verifierResult) << "[TS2]";

    // [TS3]
    {
        auto verifyResult = verifier->Verify(kC9, kC10);
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kUninitializedContext))
            << "[TS3] "
            << ((verifyResult) ? "expected error, got value" : verifyResult.Error().Message());
    }

    // [TS4]
    {
        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setKeyResult.HasValue()) << "[TS5] " << setKeyResult.Error().Message();
    }

    // [TS5]
    {
        auto verifyResult = verifier->Verify(kC9, kC11);
        ASSERT_TRUE(verifyResult.CheckError(CryptoErrc::kInvalidInputSize))
            << "[TS5] "
            << ((verifyResult) ? "expected error, got value" : verifyResult.Error().Message());
    }
}

TEST_F(VerifierPublic, QT_6)
{
    // [TS1]
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto publicKeyResult =
        util::ImportSecuredObjFromFile<cryp::PublicKey>(*mProvider, *ksp, kC4KeyData);
    ASSERT_TRUE(publicKeyResult) << "[TS5]";
    ASSERT_TRUE(publicKeyResult.HasValue()) << "[TS5] " << publicKeyResult.Error().Message();
    auto& publicKey = publicKeyResult.Value();

    // [TS3]
    auto verifierResult = mProvider->CreateVerifierPublicCtx(mC5AlgId);
    ASSERT_TRUE(verifierResult.HasValue()) << "[TS6] " << verifierResult.Error().Message();
    auto& verifier = verifierResult.Value();
    ASSERT_TRUE(verifierResult) << "[TS6]";

    // [TS4]
    {
        auto setKeyResult = verifier->SetKey(*publicKey);
        ASSERT_TRUE(setKeyResult.HasValue()) << "[TS7] " << setKeyResult.Error().Message();
    }

    // [TS5]
    {
        auto verifyResult = verifier->Verify(kC12, kC13);
        ASSERT_TRUE(verifyResult.HasValue()) << "[TS8] " << verifyResult.Error().Message();
        ASSERT_TRUE(*verifyResult) << "[TS8]";
    }

    // [TS6]
    auto signatureService = verifier->GetSignatureService();
    ASSERT_TRUE(signatureService);
}

} // namespace qt
} // namespace crypto
} // namespace ara
