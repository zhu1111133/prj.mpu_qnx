#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/stream_cipher_ctx.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{
/*
| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-12`
|   C2) :ref:`KeyData-13`
|   C3) :ref:`KeyData-14`
|   C4) CryptoAlgId = "CBC/AES-128/PKCS7", AllowedUsageFlags = kAllowDataEncryption
|   C5) CryptoAlgId = "CTR/AES-128", AllowedUsageFlags = kAllowDataEncryption
|   C6) const std::int64_t offset = -0x1
|   C7) const std::int64_t offset = 0x0F
|   C8) const std::int64_t offset = 0x10
|   C9) ReadOnlyMemRegion memRegion = {0x7649ABAC8119B246CEE98E9B12E9197D}
|   C10) ReadOnlyMemRegion emptyMemRegion = {}
|   C11) CryptoAlgId = "CTR/AES-256", AllowedUsageFlags = kAllowExactModeOnly
|   C12) AllowedUsageFlags = kAllowDataDecryption
|   C13) InstanceSpecifier = "wolfssl"
|   C15) ReadOnlyMemRegion msg = "0xae2d8a571e03ac9c9eb76fac45af8e51"
|   C16) ReadOnlyMemRegion expectedCipher = "0x5086cb9b507219ee95db113a917678b2"
*/

namespace
{
// C1
const std::string kC1KeyData = "import_data/txt/cbc_aes_128.txt";
// C2
const std::string kC2KeyData = "import_data/txt/cbc_aes_128_2.txt";
// C3
const std::string kC3KeyData = "import_data/txt/ctr_aes_128.txt";

// C4
const char* kC4AlgId{"CBC/AES-128/PKCS7"};
// C5
const char* kC5AlgId{"CTR/AES-128"};
// C6
const std::int64_t kC6offset = -0x1;
// C7
const std::int64_t kC7offset = 0x0F;
// C8
const std::int64_t kC8offset = 0x10;

// C9
const char* kC9Iv{"7649ABAC8119B246CEE98E9B12E9197D"};
// C10
const char* kC11AlgId{"AES-256"};

// used with C4, C5
const AllowedUsageFlags kC7AllowedUsage{kAllowDataEncryption};
const AllowedUsageFlags kC8AllowedUsage{kAllowExactModeOnly};
const AllowedUsageFlags kC12AllowedUsage{kAllowDataDecryption};

// C13
ara::core::InstanceSpecifier kInstanceSpecifier("wolfssl");

// C14
const char* kC14AlgId{"AES-128"};

// C15
const std::vector<std::uint8_t> kC15Message{
    api::utils::bytes::fromHex("ae2d8a571e03ac9c9eb76fac45af8e51")};

// C16
const std::vector<std::uint8_t> kC16ExpectedCipher{
    api::utils::bytes::fromHex("5086cb9b507219ee95db113a917678b2")};

// C17
ara::core::InstanceSpecifier kInstanceSpecifierDummy("dummyCP");

} // namespace

class StreamCipher : public ::testing::Test
{
protected:
    ara::crypto::cryp::CryptoProvider::Uptr mProvider;

    CryptoAlgId mC4AlgId;
    CryptoAlgId mC5AlgId;
    CryptoAlgId mC11AlgId;
    CryptoAlgId mC14AlgId;

    const std::vector<uint8_t> mC9Iv{api::utils::bytes::fromHex(kC9Iv)};
    const std::vector<uint8_t> mC10Empty;

    void SetUp() override
    {
        // CTS
        mProvider = LoadCryptoProvider(kInstanceSpecifier);
        ASSERT_TRUE(mProvider);

        mC4AlgId = mProvider->ConvertToAlgId(kC4AlgId);
        ASSERT_NE(mC4AlgId, kAlgIdUndefined);

        mC5AlgId = mProvider->ConvertToAlgId(kC5AlgId);
        ASSERT_NE(mC5AlgId, kAlgIdUndefined);

        mC11AlgId = mProvider->ConvertToAlgId(kC11AlgId);
        ASSERT_NE(mC11AlgId, kAlgIdUndefined);

        mC14AlgId = mProvider->ConvertToAlgId(kC14AlgId);
        ASSERT_NE(mC14AlgId, kAlgIdUndefined);
    }
};

TEST_F(StreamCipher, QT_1)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKeyWrong =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC2KeyData);
    ASSERT_TRUE(symmKeyWrong);
    ASSERT_TRUE(symmKeyWrong.HasValue());

    // [TS3]
    auto setWrongKeyResult = streamCtx->SetKey(*symmKeyWrong.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setWrongKeyResult.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // [TS4]
    auto symmKeyCtr =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC3KeyData);
    ASSERT_TRUE(symmKeyCtr);
    ASSERT_TRUE(symmKeyCtr.HasValue());
    // [TS5]
    auto setKeyResult = streamCtx->SetKey(*symmKeyCtr.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

}

TEST_F(StreamCipher, QT_3)
{
    // [TS1]
    auto streamCbcResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCbcResult);
    ASSERT_TRUE(streamCbcResult.HasValue()) << "[TS1] " << streamCbcResult.Error().Message();
    auto& streamCbcCtx = streamCbcResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKey = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // [TS3]
    auto setKeyResult = streamCbcCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);
    ASSERT_TRUE(setKeyResult.HasValue());

    // [TS4]
    auto seekCbcResult = streamCbcCtx->Seek(kC8offset);
    ASSERT_TRUE(seekCbcResult.CheckError(CryptoErrorDomain::Errc::kUnsupported));

    // [TS5]
    auto streamCtrResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtrResult);
    ASSERT_TRUE(streamCtrResult.HasValue()) << "[TS5] " << streamCtrResult.Error().Message();
    auto& streamCtx = streamCtrResult.Value();

    // [TS6]
    auto symmKeyForCtx =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC3KeyData);
    ASSERT_TRUE(symmKeyForCtx);
    ASSERT_TRUE(symmKeyForCtx.HasValue());

    // [TS7]
    auto setKeyCtxResult = streamCtx->SetKey(*symmKeyForCtx.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyCtxResult);
    ASSERT_TRUE(setKeyCtxResult.HasValue()) << "[TS7] " << setKeyCtxResult.Error().Message();

    // [TS8]
    auto seekResultNotStarted = streamCtx->Seek(kC8offset);
    ASSERT_TRUE(seekResultNotStarted.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS9]
    auto startResult = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startResult.HasValue()) << "[TS9] " << startResult.Error().Message();

    // [TS10]
    auto seekResultBoundary = streamCtx->Seek(kC6offset);
    ASSERT_TRUE(seekResultBoundary.CheckError(CryptoErrorDomain::Errc::kBelowBoundary));

    // [TS11]
    auto seekResultInvalid = streamCtx->Seek(kC7offset);
    ASSERT_TRUE(seekResultInvalid.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));

    // [TS12]
    auto seekResult = streamCtx->Seek(kC8offset);
    ASSERT_TRUE(seekResult.HasValue()) << "[TS12] " << seekResult.Error().Message();
}

TEST_F(StreamCipher, QT_4)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKey = util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC3KeyData);
    ASSERT_TRUE(symmKey);
    ASSERT_TRUE(symmKey.HasValue());

    // [TS3]
    auto setKeyResult = streamCtx->SetKey(*symmKey.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue());

    // [TS4]
    // Test step can't be implement
    // Currently we don't support a Stream Cipher mode that don't support IV

    // [TS5]
    auto streamTS5Result = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamTS5Result);
    ASSERT_TRUE(streamTS5Result.HasValue()) << "[TS1] " << streamTS5Result.Error().Message();
    auto& streamTS5 = streamTS5Result.Value();

    // [TS6]
    auto symmKeyTS6 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC2KeyData);
    ASSERT_TRUE(symmKeyTS6);
    ASSERT_TRUE(symmKeyTS6.HasValue());

    // [TS7]
    auto startTS7Result = streamTS5->Start(mC9Iv);
    ASSERT_TRUE(startTS7Result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // [TS8]
    auto setKeyTS8Result = streamTS5->SetKey(*symmKeyTS6.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyTS8Result.HasValue());

    // [TS9]
    auto startTS9Result = streamTS5->Start(mC10Empty);
    ASSERT_TRUE(startTS9Result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // [TS10]
    auto seedCtr256 = mProvider->GenerateSeed(mC11AlgId, kC8AllowedUsage);
    ASSERT_TRUE(seedCtr256.HasValue()) << "Error : " << seedCtr256.Error().Message();
    auto& seed = seedCtr256.Value();

    // [TS11]
    auto streamTS11Result = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamTS11Result);
    ASSERT_TRUE(streamTS11Result.HasValue()) << "[TS11] " << streamTS5Result.Error().Message();
    auto& streamTS11 = streamTS11Result.Value();

    // [TS12]
    auto startTS12Result = streamTS11->Start(*seed);
    ASSERT_TRUE(startTS12Result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // [TS13]
    auto setKeyTS13Result = streamTS11->SetKey(*symmKeyTS6.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyTS13Result.HasValue()) << "[TS13] " << streamTS5Result.Error().Message();

    // [TS14]
    auto startTS14Result = streamTS11->Start(*seed);
    ASSERT_TRUE(startTS14Result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // [TS15]
    auto seedCtr128 = mProvider->GenerateSeed(mC14AlgId, kC8AllowedUsage);
    ASSERT_TRUE(seedCtr128.HasValue()) << "[TS15] : " << seedCtr128.Error().Message();
    auto& seed128 = seedCtr128.Value();

    // [TS16]
    auto startTS16Result = streamTS11->Start(*seed128);
    ASSERT_TRUE(startTS16Result.CheckError(CryptoErrorDomain::Errc::kUsageViolation));

    // [TS17]
    // Test step can't be implement
    // Currently we don't support a Stream Cipher mode that don't support IV

    // [TS18]
    auto startTS18Result = streamTS11->Start(mC9Iv);
    ASSERT_TRUE(startTS18Result.HasValue()) << "[TS18] : " << startTS18Result.Error().Message();

    // [TS19]
    auto seedTS19Result = mProvider->GenerateSeed(mC14AlgId, kC12AllowedUsage);
    ASSERT_TRUE(seedTS19Result.HasValue()) << "[TS19] : " << seedTS19Result.Error().Message();
    auto& seedTS19 = seedTS19Result.Value();

    // [TS20]
    auto startTS20Result = streamTS11->Start(*seedTS19);
    ASSERT_TRUE(startTS20Result.HasValue()) << "[TS20] : " << startTS20Result.Error().Message();
}

TEST_F(StreamCipher, QT_5)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS3]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS4]
    auto processTS4Result = streamCtx->ProcessBlocks(mC9Iv);
    ASSERT_TRUE(processTS4Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS5]
    auto startTS5Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS5Result.HasValue()) << "[TS5] : " << startTS5Result.Error().Message();

    // [TS6]
    auto processTS6Result = streamCtx->ProcessBlocks(mC10Empty);
    ASSERT_TRUE(processTS6Result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // [TS7]
    ReadOnlyMemRegion plainTxt(kC15Message.data(), kC15Message.size());
    ReadOnlyMemRegion expectedCipherTxt(kC16ExpectedCipher.data(), kC16ExpectedCipher.size());
    
    auto processTS7Result = streamCtx->ProcessBlocks(plainTxt);
    ASSERT_TRUE(processTS7Result.HasValue());

    //[TS8]
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processTS7Result.Value().data()),
        processTS7Result.Value().size(),
        kC16ExpectedCipher.data(),
        kC16ExpectedCipher.size()));

    // [TS9]
    symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC2KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS10]
    setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS11]
    startTS5Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS5Result.HasValue()) << "[TS5] : " << startTS5Result.Error().Message();

    //[TS12]
    processTS7Result = streamCtx->ProcessBlocks(kC16ExpectedCipher);
    ASSERT_TRUE(processTS7Result.HasValue());

    //[TS13]
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processTS7Result.Value().data()),
        processTS7Result.Value().size(),
        kC15Message.data(),
        kC15Message.size()));

    // [TS14]
    auto processTS8Result = streamCtx->ProcessBytes(mC9Iv);
    ASSERT_TRUE(processTS8Result.HasValue()) << "[TS8] : " << processTS8Result.Error().Message();

    // [TS15]
    auto processTS9Result = streamCtx->ProcessBlocks(mC9Iv);
    ASSERT_TRUE(processTS9Result.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));

    // [TS16]
    auto transfoarmation = streamCtx->GetTransformation();
    ASSERT_EQ(transfoarmation.Value(), CryptoTransform::kDecrypt);

    // [TS17]
    auto reset = streamCtx->Reset();
    ASSERT_FALSE(streamCtx->IsInitialized());

    // [TS18]
    auto maxInputSize = streamCtx->EstimateMaxInputSize(plainTxt.size());
    ASSERT_EQ(maxInputSize, 16);

    // [TS19]
    auto requiredCapacity = streamCtx->EstimateRequiredCapacity(plainTxt.size());
    ASSERT_EQ(requiredCapacity, 16);
}

TEST_F(StreamCipher, QT_6)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS3]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS4]
    auto processTS4Result = streamCtx->ProcessBytes(mC9Iv);
    ASSERT_TRUE(processTS4Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS5]
    auto startTS5Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS5Result.HasValue()) << "[TS5] : " << startTS5Result.Error().Message();

    // [TS6]
    auto processTS6Result = streamCtx->ProcessBytes(mC9Iv);
    ASSERT_TRUE(processTS6Result.HasValue()) << "[TS6] : " << processTS6Result.Error().Message();
}

TEST_F(StreamCipher, QT_7)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS3]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS4]
    auto processTS4Result = streamCtx->FinishBytes(mC9Iv);
    ASSERT_TRUE(processTS4Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS5]
    auto startTS5Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS5Result.HasValue()) << "[TS5] : " << startTS5Result.Error().Message();

    // [TS6]
    auto processTS6Result = streamCtx->FinishBytes(mC9Iv);
    ASSERT_TRUE(processTS6Result.HasValue()) << "[TS6] : " << processTS6Result.Error().Message();
}

TEST_F(StreamCipher, QT_8)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();

    // [TS2]
    auto blockService = streamCtx->GetBlockService();
    ASSERT_TRUE(blockService) << "[TS2] unexpected nullptr";

    // [TS3]
    auto ivSize = blockService->GetIvSize();
    ASSERT_EQ(ivSize, 16);

    // [TS4]
    auto blockSize = blockService->GetBlockSize();
    ASSERT_EQ(blockSize, 16);

    // [TS4]
    auto isValidIv = blockService->IsValidIvSize(16);
    ASSERT_TRUE(isValidIv);

}

TEST_F(StreamCipher, QT_9)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();

    // [TS2]
    auto res = streamCtx->CountBytesInCache();
    ASSERT_EQ(res, 0) << "[TS2] - Unexpected size";
}

TEST_F(StreamCipher, QT_10)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();

    // [TS2]
    ASSERT_TRUE(streamCtx->IsBytewiseMode()) << "[TS2] Unexpected value";
}

TEST_F(StreamCipher, QT_11)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();

    // [TS2]
    auto res = streamCtx->IsSeekableMode();
    ASSERT_FALSE(res) << "[TS2] Unexpected value";

    // [TS3]
    streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS3] " << streamCtxResult.Error().Message();

    // [TS4]
    res = streamCtxResult.Value()->IsSeekableMode();
    ASSERT_TRUE(res) << "[TS4] Unexpected value";
}

TEST_F(StreamCipher, QT_12)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    auto aesAlgId = mProvider->ConvertToAlgId(kC14AlgId);
    ASSERT_NE(aesAlgId, kAlgIdUndefined);

    // [TS2]
    auto dummyProvider = LoadCryptoProvider(kInstanceSpecifierDummy);
    ASSERT_TRUE(dummyProvider);

    // [TS3]
    auto dummySymmKey = dummyProvider->GenerateSymmetricKey(aesAlgId, kAllowDataEncryption);
    ASSERT_TRUE(dummySymmKey.HasValue());

    // [TS8]
    auto& dummyKeyValue = dummySymmKey.Value();
    auto resSetDummyKey = streamCtx->SetKey(*dummyKeyValue);
    ASSERT_FALSE(resSetDummyKey.HasValue());
    ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject))<< resSetDummyKey.Error().Message();;

}

} // namespace qt
} // namespace crypto
} // namespace ara
