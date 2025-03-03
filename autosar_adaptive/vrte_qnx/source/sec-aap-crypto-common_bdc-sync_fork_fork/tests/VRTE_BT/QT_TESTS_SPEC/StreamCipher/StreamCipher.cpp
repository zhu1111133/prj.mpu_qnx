/// @copyright 2022 DENSO CORPORATION. All rights reserved.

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
const std::vector<uint8_t> mC9Iv{api::utils::bytes::fromHex("7649ABAC8119B246CEE98E9B12E9197D")};
// C10
const std::vector<uint8_t> mC10Empty;
// C11
const char* kC11AlgId{"AES-256"};

// used with C4, C5
const AllowedUsageFlags kC7AllowedUsage{kAllowDataEncryption};
const AllowedUsageFlags kC8AllowedUsage{kAllowExactModeOnly};
const AllowedUsageFlags kC12AllowedUsage{kAllowDataDecryption};

// C13
ara::core::InstanceSpecifier kInstanceSpecifier(kWolfsslInstanceSpecifier);

// C14
const char* kC14AlgId{"AES-128"};

// C15
const std::vector<std::uint8_t> kC15Message{
    api::utils::bytes::fromHex("ae2d8a571e03ac9c9eb76fac45af8e51")};

// C16
const std::vector<std::uint8_t> kC16ExpectedCipher{
    api::utils::bytes::fromHex("5086cb9b507219ee95db113a917678b2")};

// C17
ara::core::InstanceSpecifier kInstanceSpecifierDummy(kDummyCPInstanceSpecifier);

// C18
const std::vector<std::uint8_t> kInput{
    api::utils::bytes::fromHex("6bc1bee22e409f96e93d7e117393172a" // 1st block
                               "ae2d8a571e03ac9c9eb76fac45af8e51" // 2nd block
                               "30c81c46a35ce411e5fbc1191a0a52ef" // 3rd block
                               "f69f2445df4f9b17ad2b417be66c3710" // 4th block
                               )};
// C19
const std::vector<std::uint8_t> kCiphertext1{bytes::fromHex("7649abac8119b246cee98e9b12e9197d")};

// C20
const std::vector<std::uint8_t> kCiphertext2{bytes::fromHex("5086cb9b507219ee95db113a917678b2")};

// C21
const std::vector<std::uint8_t> kCiphertext3{bytes::fromHex("73bed6b8e3c1743b7116e69e22229516")};

// C22
const std::vector<std::uint8_t> kCiphertext4{bytes::fromHex("3ff1caa1681fac09120eca307586e1a7")};

// C23
const std::vector<std::uint8_t> kCiphertextPadding{
    bytes::fromHex("8cb82807230e1321d3fae00d18cc2012")};

// C24
const std::vector<std::uint8_t> kIV{bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

// C25
std::vector<std::uint8_t> kEmptyData(16);

} // namespace

class StreamCipher : public ::testing::Test
{
protected:
    ara::crypto::cryp::CryptoProvider::Uptr mProvider;

    CryptoAlgId mC4AlgId;
    CryptoAlgId mC5AlgId;
    CryptoAlgId mC11AlgId;
    CryptoAlgId mC14AlgId;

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

TEST_F(StreamCipher, QT_2)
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

TEST_F(StreamCipher, QT_3)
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
    ASSERT_TRUE(streamTS5Result.HasValue()) << "[TS5] " << streamTS5Result.Error().Message();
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
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS3]
    auto transform = streamCtx->GetTransformation();
    ASSERT_TRUE(transform.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));

    // [TS4]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS5]
    auto transformation = streamCtx->GetTransformation();
    auto transformRes = transformation.Value();
    ASSERT_EQ(CryptoTransform::kEncrypt, transformRes);

    // [TS6]
    auto processTS6Result = streamCtx->ProcessBlocks(mC9Iv);
    ASSERT_TRUE(processTS6Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS7]
    auto startTS7Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS7Result.HasValue()) << "[TS7] : " << startTS7Result.Error().Message();

    // [TS8]
    auto processTS8Result = streamCtx->ProcessBlocks(mC10Empty);
    ASSERT_TRUE(processTS8Result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    // [TS9]
    ReadOnlyMemRegion plainTxt(kC15Message.data(), kC15Message.size());
    ReadOnlyMemRegion expectedCipherTxt(kC16ExpectedCipher.data(), kC16ExpectedCipher.size());

    auto processTS9Result = streamCtx->ProcessBlocks(plainTxt);
    ASSERT_TRUE(processTS9Result.HasValue());

    // [TS10]
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processTS9Result.Value().data()),
        processTS9Result.Value().size(),
        kC16ExpectedCipher.data(),
        kC16ExpectedCipher.size()));

    // [TS11]
    symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC2KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS12]
    setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS13]
    transformation = streamCtx->GetTransformation();
    transformRes = transformation.Value();
    ASSERT_EQ(CryptoTransform::kDecrypt, transformRes);

    // [TS14]
    startTS7Result = streamCtx->Start(mC9Iv);
    ASSERT_TRUE(startTS7Result.HasValue()) << "[TS14] : " << startTS7Result.Error().Message();

    // [TS15]
    processTS9Result = streamCtx->ProcessBlocks(kC16ExpectedCipher);
    ASSERT_TRUE(processTS9Result.HasValue());

    // [TS16]
    ASSERT_TRUE(api::utils::bytes::eq(
        reinterpret_cast<const std::uint8_t*>(processTS9Result.Value().data()),
        processTS9Result.Value().size(),
        kC15Message.data(),
        kC15Message.size()));

    // [TS17]
    auto processTS17Result = streamCtx->ProcessBytes(mC9Iv);
    ASSERT_TRUE(processTS17Result.HasValue()) << "[TS17] : " << processTS17Result.Error().Message();

    // [TS18]
    auto processTS18Result = streamCtx->ProcessBlocks(mC9Iv);
    ASSERT_TRUE(processTS18Result.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));

    // [TS19]
    auto reset = streamCtx->Reset();
    ASSERT_FALSE(streamCtx->IsInitialized());

    // [TS20]
    auto maxInputSize = streamCtx->EstimateMaxInputSize(plainTxt.size());
    ASSERT_EQ(maxInputSize, 16);

    // [TS21]
    auto requiredCapacity = streamCtx->EstimateRequiredCapacity(plainTxt.size());
    ASSERT_EQ(requiredCapacity, 16);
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
    auto processTS4Result = streamCtx->ProcessBytes(kInput);
    ASSERT_TRUE(processTS4Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // [TS5]
    auto startTS5Result = streamCtx->Start(kIV);
    ASSERT_TRUE(startTS5Result.HasValue()) << "[TS5] : " << startTS5Result.Error().Message();

    // [TS6] Process part of  of 1st block
    auto res = streamCtx->ProcessBytes({kInput.data(), 4});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 0);
    ASSERT_EQ(streamCtx->CountBytesInCache(), 4);

    // [TS7] process remaing bytes of 1st block
    res = streamCtx->ProcessBytes({kInput.data() + 4, 12});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(streamCtx->CountBytesInCache(), 0);

    // [TS8] Compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, kCiphertext1))
            << "expected = " << bytes::toHex(kCiphertext1) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // [TS9] process 2nd block + some of the 3rd block
    res = streamCtx->ProcessBytes({kInput.data() + 16, 28});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 16);
    ASSERT_EQ(streamCtx->CountBytesInCache(), 12);

    // [TS10] Compare
    {
        ReadOnlyMemRegion result{(const uint8_t*)res->data(), res->size()};
        ASSERT_TRUE(bytes::eq(result, kCiphertext2))
            << "expected = " << bytes::toHex(kCiphertext2) << "\n"
            << "result   = " << bytes::toHex(result);
    }

    // [TS11] Finish with remaining bytes of 3rd block + 4th block
    res = streamCtx->FinishBytes({kInput.data() + 44, 20});
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(res->size(), 48);
    ASSERT_EQ(streamCtx->CountBytesInCache(), 0);

    // compare
    {
        { // [TS12]
            ReadOnlyMemRegion result{(const uint8_t*)res->data(), 16};
            ASSERT_TRUE(bytes::eq(result, kCiphertext3))
                << "expected = " << bytes::toHex(kCiphertext3) << "\n"
                << "result   = " << bytes::toHex(result);
        }

        {
            // [TS13]
            ReadOnlyMemRegion result{(const uint8_t*)res->data() + 16, 16};
            ASSERT_TRUE(bytes::eq(result, kCiphertext4))
                << "expected = " << bytes::toHex(kCiphertext4) << "\n"
                << "result   = " << bytes::toHex(result);
        }

        {
            // [TS14]
            ReadOnlyMemRegion result{(const uint8_t*)res->data() + 32, 16};
            ASSERT_TRUE(bytes::eq(result, kCiphertextPadding))
                << "expected = " << bytes::toHex(kCiphertextPadding) << "\n"
                << "result   = " << bytes::toHex(result);
        }
    }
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
    auto processTS4Result = streamCtx->FinishBytes(mC9Iv);
    ASSERT_TRUE(processTS4Result.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
}

TEST_F(StreamCipher, QT_7)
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

TEST_F(StreamCipher, QT_8)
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

TEST_F(StreamCipher, QT_9)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC5AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();

    // [TS2]
    ASSERT_TRUE(streamCtx->IsBytewiseMode()) << "[TS2] Unexpected value";
}

TEST_F(StreamCipher, QT_10)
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

TEST_F(StreamCipher, QT_11)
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
    ASSERT_TRUE(resSetDummyKey.CheckError(CryptoErrc::kIncompatibleObject))
        << resSetDummyKey.Error().Message();
    ;
}

TEST_F(StreamCipher, QT_12)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    std::vector<std::uint8_t> out(4);
    ReadWriteMemRegion writeMemRegion{out};

    // [TS3]
    auto singleShot = streamCtx->ProcessSingleShot(kC15Message, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidUsageOrder))
        << singleShot.Error().Message();

    // [TS4]
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC1KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS5]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kDecrypt);
    ASSERT_FALSE(setKeyResult);
    ASSERT_TRUE(setKeyResult.CheckError(CryptoErrc::kUsageViolation)) << setKeyResult.Error().Message();

    // [TS6]
    singleShot = streamCtx->ProcessSingleShot(kC15Message, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kUsageViolation)) << singleShot.Error().Message();

    // [TS7]
    setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS8]
    singleShot = streamCtx->ProcessSingleShot(kC15Message, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kMissingArgument))
        << singleShot.Error().Message();

    // [TS9]
    singleShot = streamCtx->ProcessSingleShot(kC15Message, writeMemRegion, writeMemRegion);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidInputSize))
        << singleShot.Error().Message();

    // [TS10]
    singleShot = streamCtx->ProcessSingleShot(kC15Message, writeMemRegion, mC9Iv);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInsufficientCapacity))
        << singleShot.Error().Message();

    // [TS11]
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());

    // [TS12]
    singleShot = streamCtx->ProcessSingleShot({}, outData, mC9Iv);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidInputSize))
        << singleShot.Error().Message();

    // [TS13]
    singleShot = streamCtx->ProcessSingleShot(kC15Message, outData, mC9Iv);
    ASSERT_TRUE(singleShot.HasValue()) << "Error : " << singleShot.Error().Message();

    // [TS14]
    ASSERT_TRUE(bytes::eq(outData, kC16ExpectedCipher))
        << "expected = " << bytes::toHex(kC16ExpectedCipher) << "\n"
        << "outData   = " << bytes::toHex(outData);
}

TEST_F(StreamCipher, QT_13)
{
    // [TS1]
    auto streamCtxResult = mProvider->CreateStreamCipherCtx(mC4AlgId);
    ASSERT_TRUE(streamCtxResult);
    ASSERT_TRUE(streamCtxResult.HasValue()) << "[TS1] " << streamCtxResult.Error().Message();
    auto& streamCtx = streamCtxResult.Value();
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // [TS2]
    std::vector<std::uint8_t> out(4);
    ReadWriteMemRegion writeMemRegion{out};

    // [TS3]
    auto singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidUsageOrder))
        << singleShot.Error().Message();

    // [TS4]
    auto symmKeyResult =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*mProvider, *ksp, kC2KeyData);
    ASSERT_TRUE(symmKeyResult);
    ASSERT_TRUE(symmKeyResult.HasValue());

    // [TS5]
    auto setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kEncrypt);
    ASSERT_FALSE(setKeyResult);

    // [TS6]
    singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kUsageViolation)) << singleShot.Error().Message();

    // [TS7]
    setKeyResult = streamCtx->SetKey(*symmKeyResult.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult);

    // [TS8]
    singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, writeMemRegion, ara::core::nullopt);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kMissingArgument))
        << singleShot.Error().Message();

    // [TS9]
    singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, writeMemRegion, writeMemRegion);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidInputSize))
        << singleShot.Error().Message();

    // [TS10]
    singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, writeMemRegion, mC9Iv);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInsufficientCapacity))
        << singleShot.Error().Message();

    // [TS11]
    ReadWriteMemRegion outData(kEmptyData.data(), kEmptyData.size());

    // [TS12]
    singleShot = streamCtx->ProcessSingleShot({}, outData, mC9Iv);
    ASSERT_TRUE(singleShot.CheckError(CryptoErrc::kInvalidInputSize))
        << singleShot.Error().Message();

    // [TS13]
    singleShot = streamCtx->ProcessSingleShot(kC16ExpectedCipher, outData, mC9Iv);
    ASSERT_TRUE(singleShot.HasValue());

    // [TS14]
    ASSERT_TRUE(bytes::eq(outData, kC15Message))
        << "expected = " << bytes::toHex(kC15Message) << "\n"
        << "outData   = " << bytes::toHex(outData);
}

} // namespace qt
} // namespace crypto
} // namespace ara
