/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <unordered_map>

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
void CmacTestWithKey(const std::vector<std::uint8_t>& message2compute,
                     const std::vector<std::uint8_t>& cmac2expect,
                     const ara::crypto::cryp::SymmetricKey& key)
{
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider =
        ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::uint64_t algoIdCmac = cryptoProvider->ConvertToAlgId("CMAC/AES-128");

    auto loadedKeyAllowedFlags = key.GetAllowedUsage();
    ASSERT_EQ(ara::crypto::kAllowSignature | ara::crypto::kAllowVerification,
              loadedKeyAllowedFlags);

    ara::crypto::cryp::MessageAuthnCodeCtx::Uptr messageAuthnCtx =
        cryptoProvider->CreateMessageAuthCodeCtx(algoIdCmac).Value();

    messageAuthnCtx->SetKey(key, ara::crypto::CryptoTransform::kMacGenerate);

    messageAuthnCtx->Start();

    ara::crypto::ReadOnlyMemRegion message2comp{message2compute.data(), message2compute.size()};
    messageAuthnCtx->Update(message2comp);

    auto signature = messageAuthnCtx->Finish(false);

    auto result = messageAuthnCtx->GetDigest();

    auto cmac = result.Value();

    ASSERT_EQ(cmac.size(), cmac2expect.size());
    for (size_t i = 0; i < cmac.size(); ++i)
    {
        ASSERT_EQ(static_cast<std::uint8_t>(cmac[i]), cmac2expect[i]);
    }
}

void CmacTestWithKeySlotISpec(const std::vector<std::uint8_t>& message2compute,
                              const std::vector<std::uint8_t>& cmac2expect,
                              ara::core::InstanceSpecifier& instanceSpec)
{
    // KeyM
    auto storageProvider = ara::crypto::LoadKeyStorageProvider();
    auto keySlot = storageProvider->LoadKeySlot(instanceSpec).Value();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider =
        ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::uint64_t keyAlgoIdCmac = cryptoProvider->ConvertToAlgId("AES-128");

    auto pProps = keySlot->GetPrototypedProps().Value();
    ASSERT_EQ(ara::crypto::KeySlotType::kApplication, pProps.mSlotType);
    ASSERT_EQ(keyAlgoIdCmac, pProps.mAlgId);
    ASSERT_EQ(256, pProps.mSlotCapacity);
    ASSERT_EQ(ara::crypto::CryptoObjectType::kSymmetricKey, pProps.mObjectType);
    ASSERT_FALSE(pProps.mAllocateSpareSlot);
    ASSERT_FALSE(pProps.mAllowContentTypeChange);
    // ToDo: For RP_Commoncmactestkey the mMaxUpdateAllowed is set to 10 and for RP_aes128_1_copy it
    // is 100. This can be made uniform in the configuration and the below check can be enabled.
    // ASSERT_EQ(100, pProps.mMaxUpdateAllowed);
    ASSERT_EQ(ara::crypto::kAllowSignature | ara::crypto::kAllowVerification,
              pProps.mContentAllowedUsage);

    auto cProps = keySlot->GetContentProps().Value();
    ASSERT_EQ(keyAlgoIdCmac, cProps.mAlgId);
    ASSERT_EQ(16, cProps.mObjectSize);
    ASSERT_EQ(ara::crypto::kAllowSignature | ara::crypto::kAllowVerification,
              cProps.mContentAllowedUsage);
    ASSERT_EQ(ara::crypto::CryptoObjectType::kSymmetricKey, cProps.mObjectType);

    auto resultIoi = keySlot->Open(false, false);
    ASSERT_TRUE(resultIoi.HasValue());

    auto resSymKey = cryptoProvider->LoadSymmetricKey(*(resultIoi.Value()));
    ASSERT_TRUE(resSymKey.HasValue());

    CmacTestWithKey(message2compute, cmac2expect, *resSymKey.Value());
}
TEST(Cmac, CmacNist1)
{
    ara::core::InstanceSpecifier instanceSpec =
        ara::core::InstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey");
    const std::vector<std::uint8_t> message2compute{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };
    const std::vector<std::uint8_t> cmac2expect{
        0x07,
        0x0a,
        0x16,
        0xb4,
        0x6b,
        0x4d,
        0x41,
        0x44,
        0xf7,
        0x9b,
        0xdd,
        0x9d,
        0xd0,
        0x4a,
        0x28,
        0x7c,
    };

    CmacTestWithKeySlotISpec(message2compute, cmac2expect, instanceSpec);
}

TEST(Cmac, CmacNist2)
{
    ara::core::InstanceSpecifier instanceSpec =
        ara::core::InstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey");
    const std::vector<std::uint8_t> message2compute{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };
    const std::vector<std::uint8_t> cmac2expect{
        0x07,
        0x0a,
        0x16,
        0xb4,
        0x6b,
        0x4d,
        0x41,
        0x44,
        0xf7,
        0x9b,
        0xdd,
        0x9d,
        0xd0,
        0x4a,
        0x28,
        0x7c,
    };
    CmacTestWithKeySlotISpec(message2compute, cmac2expect, instanceSpec);
}

TEST(Cmac, CmacNist3)
{
    ara::core::InstanceSpecifier instanceSpec =
        ara::core::InstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey");
    const std::vector<std::uint8_t> message2compute{
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93,
        0x17, 0x2a, 0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c, 0x9e, 0xb7, 0x6f, 0xac,
        0x45, 0xaf, 0x8e, 0x51, 0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11,
    };
    const std::vector<std::uint8_t> cmac2expect{
        0xdf,
        0xa6,
        0x67,
        0x47,
        0xde,
        0x9a,
        0xe6,
        0x30,
        0x30,
        0xca,
        0x32,
        0x61,
        0x14,
        0x97,
        0xc8,
        0x27,
    };
    CmacTestWithKeySlotISpec(message2compute, cmac2expect, instanceSpec);
}

TEST(Cmac, CmacNist4)
{
    ara::core::InstanceSpecifier instanceSpec =
        ara::core::InstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey");
    const std::vector<std::uint8_t> message2compute{
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73,
        0x93, 0x17, 0x2a, 0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c, 0x9e, 0xb7,
        0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51, 0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4,
        0x11, 0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef, 0xf6, 0x9f, 0x24, 0x45,
        0xdf, 0x4f, 0x9b, 0x17, 0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10};
    const std::vector<std::uint8_t> cmac2expect{
        0x51,
        0xf0,
        0xbe,
        0xbf,
        0x7e,
        0x3b,
        0x9d,
        0x92,
        0xfc,
        0x49,
        0x74,
        0x17,
        0x79,
        0x36,
        0x3c,
        0xfe,
    };
    CmacTestWithKeySlotISpec(message2compute, cmac2expect, instanceSpec);
}

namespace
{
struct TestData
{
    const std::vector<std::uint8_t> Message;
    const std::vector<std::uint8_t> Iv;
};

const TestData kMacTestData = {
    {
        0x7a,
        0x43,
        0xec,
        0x1d,
        0x9c,
        0x0a,
        0x5a,
        0x78,
        0xa0,
        0xb1,
        0x65,
        0x33,
        0xa6,
        0x21,
        0x3c,
        0xab,
    },
    {0xe0, 0xe0, 0x0f, 0x19, 0xfe, 0xd7, 0xba, 0x01, 0x36, 0xa7, 0x97, 0xf3},
};

void MacWithSeed(const std::string inAlgId)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ara::core::StringView primitiveName(inAlgId.data(), inAlgId.size());
    std::uint64_t algId = provider->ConvertToAlgId(primitiveName);
    std::uint64_t seedAlgId = provider->ConvertToAlgId("AES-128");

    std::string keyFile;
    switch (algId)
    {
    case CtxAlgId::GMAC_AES_128:
        keyFile = "import_data/gmac.bin";
        break;
    case CtxAlgId::CMAC_AES_128:
        keyFile = "import_data/cmac.bin";
        break;
    default:
        ASSERT_TRUE(false) << "unexpected algid";
    }

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, keyFile);
    ASSERT_TRUE(key);

    auto seed = provider->GenerateSeed(seedAlgId, kAllowSignature | kAllowVerification).Value();

    // ========Sign

    auto sigCtx = provider->CreateMessageAuthCodeCtx(algId).Value();
    auto voidRes = sigCtx->SetKey(*key.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Start execution by sending IV
    voidRes = sigCtx->Start(*seed);
    if (algId == CtxAlgId::CMAC_AES_128)
    {
        ASSERT_TRUE(voidRes.CheckError(CryptoErrorDomain::Errc::kUnsupported));
        return;
    }
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Test vector
    voidRes = sigCtx->Update(kMacTestData.Message);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    sigCtx->Finish(true);

    // Get the Tag out
    auto digest = sigCtx->GetDigest().Value();

    // ======Verify
    auto verCtx = provider->CreateMessageAuthCodeCtx(algId).Value();
    verCtx->SetKey(*key.Value(), CryptoTransform::kMacVerify);
    verCtx->Start(*seed);
    verCtx->Update(kMacTestData.Message);
    verCtx->Finish();
    ReadOnlyMemRegion expected(reinterpret_cast<const uint8_t*>(digest.data()), digest.size());
    bool result = verCtx->GetDigestService()->Compare(expected).Value();

    ASSERT_TRUE(result);
}

void MacDigestMaterialWithSeed(const std::string inAlgId)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ara::core::StringView primitiveName(inAlgId.data(), inAlgId.size());
    std::uint64_t algId = provider->ConvertToAlgId(primitiveName.data());
    std::uint64_t seedAlgId = provider->ConvertToAlgId("AES-128");

    std::string keyFile;
    switch (algId)
    {
    case CtxAlgId::GMAC_AES_128:
        keyFile = "import_data/gmac.bin";
        break;
    case CtxAlgId::CMAC_AES_128:
        keyFile = "import_data/cmac.bin";
        break;
    default:
        ASSERT_TRUE(false) << "unexpected algid";
    }

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, keyFile);
    ASSERT_TRUE(key);

    auto seed = provider->GenerateSeed(seedAlgId, kAllowSignature | kAllowVerification).Value();

    auto seedMaterial = provider->GenerateSeed(seedAlgId, kAllowPrototypedOnly).Value();

    // =====Sign

    auto sigCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    auto voidRes = sigCtx->SetKey(*key.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Start execution by sending IV
    voidRes = sigCtx->Start(*seed);
    if (algId == CtxAlgId::CMAC_AES_128)
    {
        ASSERT_TRUE(voidRes.CheckError(CryptoErrorDomain::Errc::kUnsupported));
        return;
    }
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = sigCtx->Update(*seedMaterial);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Generate the Tag out
    sigCtx->Finish();
    // Get the Tag out
    auto digest = sigCtx->GetDigest().Value();

    // =========Verify

    auto verCtx = provider->CreateMessageAuthCodeCtx(algId).Value();
    verCtx->SetKey(*key.Value(), CryptoTransform::kMacVerify);
    verCtx->Start(*seed);
    verCtx->Update(*seedMaterial);
    verCtx->Finish();
    ReadOnlyMemRegion expected(reinterpret_cast<const uint8_t*>(digest.data()), digest.size());
    bool result = verCtx->GetDigestService()->Compare(expected).Value();

    ASSERT_TRUE(result);
}

} // namespace

TEST(CrypMessageAuthCode, GMACSignAndVerify)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t algId = provider->ConvertToAlgId("GMAC/AES-128");

    auto key =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, "import_data/gmac.bin");
    ASSERT_TRUE(key);

    // ==========Sign

    auto sigCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    auto voidRes = sigCtx->SetKey(*key.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Start execution by sending IV
    voidRes = sigCtx->Start(kMacTestData.Iv);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // test vector
    voidRes = sigCtx->Update(kMacTestData.Message);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    auto finishRes = sigCtx->Finish(true);
    ASSERT_TRUE(finishRes) << finishRes.Error().Message();
    auto& signature = finishRes.Value();
    ASSERT_TRUE(signature);

    // Get the Tag out
    auto digestRes = sigCtx->GetDigest();
    ASSERT_TRUE(digestRes) << digestRes.Error().Message();
    auto& digest = digestRes.Value();

    std::uint8_t expectedDigest[16] = {
        0x20,
        0x9f,
        0xcc,
        0x8d,
        0x36,
        0x75,
        0xed,
        0x93,
        0x8e,
        0x9c,
        0x71,
        0x66,
        0x70,
        0x9d,
        0xd9,
        0x46,
    };
    ReadOnlyMemRegion expectedDigestMem(expectedDigest, sizeof(expectedDigest));
    auto digestServiceUptr = sigCtx->GetDigestService();

    bool compareAPI = digestServiceUptr->Compare(expectedDigestMem).Value();
    EXPECT_TRUE(compareAPI);

    // ============Verify

    auto verCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    voidRes = verCtx->SetKey(*key.Value(), CryptoTransform::kMacVerify);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = verCtx->Start(kMacTestData.Iv);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = verCtx->Update(kMacTestData.Message);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    verCtx->Finish();

    ReadOnlyMemRegion expected(reinterpret_cast<const uint8_t*>(digest.data()), digest.size());

    bool result = false;
    if (signature)
    {
        result = verCtx->GetDigestService()->Compare(expected).Value();
    }

    EXPECT_TRUE(result);
}

TEST(CrypMessageAuthCode, CMAC)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    /****************** GMAC authentication
     *  Create MAC context
     */
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    std::uint64_t algId = provider->ConvertToAlgId("CMAC/AES-128");

    auto macCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    auto key = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                                  *ksp,
                                                                  "import_data/cmac_compare.bin");
    ASSERT_TRUE(key);

    auto voidRes = macCtx->SetKey(*key.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // Start execution,IV not required for CMAC
    voidRes = macCtx->Start();
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    // test vector
    std::uint8_t message[16] = {
        0x5c,
        0x33,
        0x7d,
        0xe5,
        0xca,
        0xf3,
        0x5d,
        0x18,
        0xed,
        0x90,
        0xb5,
        0xcd,
        0xdf,
        0xce,
        0x00,
        0x1c,
    };
    ReadOnlyMemRegion messageMem(message, sizeof(message));
    voidRes = macCtx->Update(messageMem);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    macCtx->Finish(true);

    // Get the Tag out
    auto digest = macCtx->GetDigest().Value();

    const std::vector<std::uint8_t> expectedDigest{
        0xb9,
        0x65,
        0x85,
        0xc1,
        0xd7,
        0x24,
        0xbd,
        0x54,
        0xa9,
        0xb2,
        0x2a,
        0xb6,
        0xab,
        0x11,
        0xef,
        0x66,
    };

    bool compareAPI = api::utils::bytes::eq(digest, expectedDigest);
    EXPECT_TRUE(compareAPI);
}

TEST(CrypMessageAuthCode, MacWithSeedGmacAes128Pkcs7)
{
    MacWithSeed("GMAC/AES-128");
}

TEST(CrypMessageAuthCode, MacWithSeedCmacAes128)
{
    MacWithSeed("CMAC/AES-128");
}

TEST(CrypMessageAuthCode, MacDigestMaterialWithSeedGmacAes128Pkcs7)
{
    MacDigestMaterialWithSeed("GMAC/AES-128");
}

TEST(CrypMessageAuthCode, MacDigestMaterialWithSeedCmacAes128)
{
    MacDigestMaterialWithSeed("CMAC/AES-128");
}

TEST(CrypMessageAuthCode, GmacCompare)
{
    std::uint8_t message[16] = {
        0x7a,
        0x43,
        0xec,
        0x1d,
        0x9c,
        0x0a,
        0x5a,
        0x78,
        0xa0,
        0xb1,
        0x65,
        0x33,
        0xa6,
        0x21,
        0x3c,
        0xab,
    };
    std::uint8_t expectedDigest[16] = {
        0x20,
        0x9f,
        0xcc,
        0x8d,
        0x36,
        0x75,
        0xed,
        0x93,
        0x8e,
        0x9c,
        0x71,
        0x66,
        0x70,
        0x9d,
        0xd9,
        0x46,
    };
    std::uint8_t iv[12] = {0xe0, 0xe0, 0x0f, 0x19, 0xfe, 0xd7, 0xba, 0x01, 0x36, 0xa7, 0x97, 0xf3};

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = provider->ConvertToAlgId("GMAC/AES-128");
    auto macCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, "import_data/gmac.bin");
    ASSERT_TRUE(symmKey);

    auto voidRes = macCtx->SetKey(*symmKey.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion anIV(iv, sizeof(iv));

    // Start execution by sending IV
    LOG_INFO << "sizeof(IV) = " << sizeof(iv);

    voidRes = macCtx->Start(anIV);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion inMessage(message, sizeof(message));
    // Generate the Digest
    voidRes = macCtx->Update(inMessage);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    macCtx->Finish().Value();

    // Get the Tag out
    auto digest = macCtx->GetDigest().Value();

    LOG_INFO << "digest: " << api::utils::bytes::toHex(digest).c_str();

    // Verify Gmac
    ReadOnlyMemRegion expected(expectedDigest, sizeof(expectedDigest));

    auto status = macCtx->GetDigestService()->Compare(expected).Value();
    ASSERT_TRUE(status);
}

TEST(CrypMessageAuthCode, CmacCompare)
{
    std::uint8_t message[16] = {
        0x5c,
        0x33,
        0x7d,
        0xe5,
        0xca,
        0xf3,
        0x5d,
        0x18,
        0xed,
        0x90,
        0xb5,
        0xcd,
        0xdf,
        0xce,
        0x00,
        0x1c,
    };
    std::uint8_t expectedDigest[16] = {
        0xb9,
        0x65,
        0x85,
        0xc1,
        0xd7,
        0x24,
        0xbd,
        0x54,
        0xa9,
        0xb2,
        0x2a,
        0xb6,
        0xab,
        0x11,
        0xef,
        0x66,
    };

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    auto algId = provider->ConvertToAlgId("CMAC/AES-128");
    auto macCtx = provider->CreateMessageAuthCodeCtx(algId).Value();

    auto symmKey =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                           *ksp,
                                                           "import_data/cmac_compare.bin");
    ASSERT_TRUE(symmKey);

    auto voidRes = macCtx->SetKey(*symmKey.Value(), CryptoTransform::kMacGenerate);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    voidRes = macCtx->Start();
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    ReadOnlyMemRegion inMessage(message, sizeof(message));
    // Generate the Tag out
    voidRes = macCtx->Update(inMessage);
    ASSERT_TRUE(voidRes) << voidRes.Error().Message();

    macCtx->Finish();

    // Get the Tag out
    auto digest = macCtx->GetDigest().Value();

    LOG_INFO << "digest: " << api::utils::bytes::toHex(digest).c_str();

    // Verify Gmac
    ReadOnlyMemRegion expected(expectedDigest, sizeof(expectedDigest));

    auto status = macCtx->GetDigestService()->Compare(expected).Value();
    ASSERT_TRUE(status);
}

// based on test vectors from:
// https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_CMAC.pdf
class CrypMessageAuthCodeCmacWithTestVectors : public ::testing::Test
{
protected:
    const std::unordered_map<int, std::string> keysData{
        {128, "import_data/cmac_with_test_vectors_128.bin"},
        {192, "import_data/cmac_with_test_vectors_192.bin"},
        {256, "import_data/cmac_with_test_vectors_256.bin"},
    };

    std::unordered_map<int, ara::crypto::cryp::SymmetricKey::Uptrc> keys;

    const std::vector<std::uint8_t> plaintext{api::utils::bytes::fromHex(
        "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35"
        "ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710")};

    std::unordered_map<int, std::vector<std::uint8_t>> tags{
        {128, api::utils::bytes::fromHex("51f0bebf7e3b9d92fc49741779363cfe")},
        {192, api::utils::bytes::fromHex("a1d5df0eed790f794d77589659f39a11")},
        {256, api::utils::bytes::fromHex("e1992190549f6ed5696a2c056c315410")},
    };

    CrypMessageAuthCodeCmacWithTestVectors()
    {
        auto ksp = LoadKeyStorageProvider();
        EXPECT_TRUE(ksp);

        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

        LOG_INFO << "=========================================================";
        for (auto it = keysData.begin(); it != keysData.end(); ++it)
        {
            auto key =
                util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, it->second);
            EXPECT_TRUE(key);

            keys[it->first] = std::move(key).Value();
        }
        LOG_INFO << "=========================================================";
    }

    int getKeySize(const char* primitiveName)
    {
        std::string name = primitiveName;
        if (name == "CMAC/AES-128")
        {
            return 128;
        }
        if (name == "CMAC/AES-192")
        {
            return 192;
        }
        if (name == "CMAC/AES-256")
        {
            return 256;
        }
        return 0;
    }

    void cmac(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        auto keySize = getKeySize(primitiveName);
        ASSERT_TRUE(keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[keySize];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateMessageAuthCodeCtx(algId).Value();

        auto voidRes = ctx->SetKey(*key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = ctx->Start();
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = ctx->Update(plaintext);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        ctx->Finish();

        auto tag = ctx->GetDigest().Value();

        bool status = api::utils::bytes::eq(tag, tags[keySize]);
        ASSERT_TRUE(status);
    }
};

TEST_F(CrypMessageAuthCodeCmacWithTestVectors, Aes128)
{
    cmac("CMAC/AES-128");
}

TEST_F(CrypMessageAuthCodeCmacWithTestVectors, Aes192)
{
    cmac("CMAC/AES-192");
}

TEST_F(CrypMessageAuthCodeCmacWithTestVectors, Aes256)
{
    cmac("CMAC/AES-256");
}

// based on test vectors from(Example #3):
// https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values
// https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Standards-and-Guidelines/documents/examples/AES_GCM.pdf
class CrypMessageAuthCodeGmacWithTestVectors : public ::testing::Test
{
protected:
    const std::unordered_map<int, std::string> keysData{
        {128, "import_data/gmac_with_test_vectors_128.bin"},
        {192, "import_data/gmac_with_test_vectors_192.bin"},
        {256, "import_data/gmac_with_test_vectors_256.bin"},
    };

    const std::vector<std::uint8_t> iv{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};

    const std::vector<std::uint8_t> additionalData{api::utils::bytes::fromHex(
        "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598"
        "ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4")};

    std::unordered_map<int, std::vector<std::uint8_t>> tags{
        {128, api::utils::bytes::fromHex("5f91d77123ef5eb9997913849b8dc1e9")},
        {192, api::utils::bytes::fromHex("02cc773bc919f4e1c5e9c54313bface0")},
        {256, api::utils::bytes::fromHex("de34b6dcd4cee2fdbec3cea01af1ee44")},
    };

    std::unordered_map<int, ara::crypto::cryp::SymmetricKey::Uptrc> keys;

    CrypMessageAuthCodeGmacWithTestVectors()
    {
        auto ksp = LoadKeyStorageProvider();
        EXPECT_TRUE(ksp);

        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

        LOG_INFO << "=========================================================";
        for (auto it = keysData.begin(); it != keysData.end(); ++it)
        {
            auto key =
                util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider, *ksp, it->second);
            EXPECT_TRUE(key);

            keys[it->first] = std::move(key).Value();
        }
        LOG_INFO << "=========================================================";
    }

    int getKeySize(const char* primitiveName)
    {
        std::string name = primitiveName;
        if (name == "GMAC/AES-128")
        {
            return 128;
        }
        if (name == "GMAC/AES-192")
        {
            return 192;
        }
        if (name == "GMAC/AES-256")
        {
            return 256;
        }
        return 0;
    }

    void gmac(const char* primitiveName)
    {
        auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
        std::uint64_t algId = provider->ConvertToAlgId(primitiveName);

        auto keySize = getKeySize(primitiveName);
        ASSERT_TRUE(keySize != 0) << "unknown primitive name " << primitiveName;

        auto& key = keys[keySize];
        ASSERT_TRUE(key);

        auto ctx = provider->CreateMessageAuthCodeCtx(algId).Value();

        auto voidRes = ctx->SetKey(*key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = ctx->Start(iv);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        voidRes = ctx->Update(additionalData);
        ASSERT_TRUE(voidRes) << voidRes.Error().Message();

        ctx->Finish();

        auto tag = ctx->GetDigest().Value();

        bool status = api::utils::bytes::eq(tag, tags[keySize]);
        ASSERT_TRUE(status);
    }
};

TEST_F(CrypMessageAuthCodeGmacWithTestVectors, Aes128)
{
    gmac("GMAC/AES-128");
}

TEST_F(CrypMessageAuthCodeGmacWithTestVectors, Aes192)
{
    gmac("GMAC/AES-192");
}

TEST_F(CrypMessageAuthCodeGmacWithTestVectors, Aes256)
{
    gmac("GMAC/AES-256");
}

} // namespace qt
} // namespace crypto
} // namespace ara
