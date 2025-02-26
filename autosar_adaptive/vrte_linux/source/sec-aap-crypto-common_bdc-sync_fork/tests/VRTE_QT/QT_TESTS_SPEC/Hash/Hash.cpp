#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/hash_function_ctx.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace qt
{
/*
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) CryptoAlgId = “SHA-256”
|	C2) ReadOnlyMemRegion = 0x 00010203 04050607 0809A0B0 C0D0E0F0
|	C3) ReadOnlyMemRegion = 0x 00010203 04050607 0809A0B0 C0D0E0A1
|	C4) Expected hash = 0x 6b29310f 532b080d 8bac6365 0a5d047e 7390e7ae ac2bd99b 1f0ffd4a f8421eff
|	C5) Expected hash with offset = 0x 6b29310f 532b080d 8bac6365 0a5d047e 7390e7ae ac2bd99b
1f0ffd4a f8421e |	C6) Offset = 1
|	C7) ReadOnlyMemRegion EmptyIV = {}
|	C8) ReadOnlyMemRegion IV = { 0x01 }
|	C9) CryptoAlgId = “AES-128”
|	C10) AllowedUsageFlags = kAllowDataEncryption
|   C11) ReadOnlyMemRegion = 0x 00010203 04050607
|   C12) std::unit_8 = 0xf0
|   C13) C5) :ref:`KeyData-55`

*/

/* C1 */
std::string kSHA256 = "SHA-256";
/* C2 */
const std::vector<std::uint8_t> kMessage{
    api::utils::bytes::fromHex("00010203040506070809A0B0C0D0E0F0")};
/* C3 */
const std::vector<std::uint8_t> kSecondMessage{
    api::utils::bytes::fromHex("00010203040506070809A0B0C0D0E0A1")};
/* C4 */
const std::vector<std::uint8_t> kExpectedHash{
    api::utils::bytes::fromHex("6b29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff")};
/* C5 */
const std::vector<std::uint8_t> kExpectedHashWithOffset{
    api::utils::bytes::fromHex("29310f532b080d8bac63650a5d047e7390e7aeac2bd99b1f0ffd4af8421eff")};
/* C6 */
std::uint8_t kOffset = 1;
/* C7 */
static const ReadOnlyMemRegion kEmptyIv{};
/* C8 */
const uint8_t kMsgIV[1]{0x01};
ReadOnlyMemRegion kIv{kMsgIV, sizeof(kMsgIV)};

/* C9 */
std::string kAes128 = "AES-128";

/* C10 */
AllowedUsageFlags usage = kAllowDataEncryption;

/* C11 */
const std::vector<std::uint8_t> k3rdMessage{
    api::utils::bytes::fromHex("00010203040506")};

/*  C12 */
const std::string kRestrictedUseObj = "import_data/txt/RestrictedObj_UpdateHash.txt";

/* C13 */
const std::uint8_t kUnitUpdate = 0xf0;



TEST(Hashing, QT_1)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    /* C1 */ const std::uint64_t kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    
    // Step 3
    auto startWithIv = hashCtx->Start(kEmptyIv);
    ASSERT_TRUE(startWithIv) << "Error : " << startWithIv.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());

    // Step 4
    startWithIv = hashCtx->Start(kIv);
    ASSERT_TRUE(startWithIv.CheckError(CryptoErrc::kUnsupported))
        << "Error : " << startWithIv.Error().Message();

    // Step 5
    auto aesAlgId = cryptoProvider->ConvertToAlgId(kAes128);

    auto secredSeed = cryptoProvider->GenerateSeed(aesAlgId, usage);
    ASSERT_TRUE(secredSeed.HasValue()) << "Error : " << secredSeed.Error().Message();

    // Step 6
    auto startSeed = hashCtx->Start(*secredSeed.Value());
    ASSERT_TRUE(startSeed.CheckError(CryptoErrc::kUnsupported))
        << "Error : " << startSeed.Error().Message();
}

TEST(Hashing, QT_2)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    /* C1 */ const std::uint64_t kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);
    ASSERT_NE(kAlgId, kAlgIdUndefined);

    auto validSeedGeneration =
        cryptoProvider->GenerateSeed(KeyAlgId::kAes128, kAllowDataEncryption);
    ASSERT_TRUE(validSeedGeneration.HasValue())
        << "Error : " << validSeedGeneration.Error().Message();

    auto& kValidSeed = validSeedGeneration.Value();

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    auto& hashCtx = hash.Value();

    // Step 2
    {
        auto updateResult = hashCtx->Update(kMessage);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 3
    {
        auto updateResult = hashCtx->Update(kOffset);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 4
    {
        auto updateResult = hashCtx->Update(*kValidSeed);
        ASSERT_TRUE(updateResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    }

    // Step 5
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 6
    {
        auto updateResult = hashCtx->Update(kMessage);
        ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();
    }

    // Step 7
    {
        auto updateResult = hashCtx->Update(kSecondMessage);
        ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();
    }
}

TEST(Hashing, QT_3)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    /* C1 */ const std::uint64_t kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    auto& hashCtx = hash.Value();

    // Step 2
    auto finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));

    // Step 3
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 4
    finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.CheckError(CryptoErrorDomain::Errc::kInvalidUsageOrder));
}

TEST(Hashing, QT_4)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    /* C1 */ const std::uint64_t kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 3
    auto updateResult = hashCtx->Update(kMessage);
    ASSERT_TRUE(updateResult.HasValue()) << "Error : " << updateResult.Error().Message();

    // Step 4
    auto digest = hashCtx->GetDigest();
    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));

    // Step 5
    auto finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsFinished());
    ASSERT_TRUE(api::utils::bytes::eq(finishResult.Value(), kExpectedHash));

    // Step 6
    digest = hashCtx->GetDigest(kOffset);
    ASSERT_TRUE(digest.HasValue()) << "Error : " << digest.Error().Message();

    ASSERT_TRUE(api::utils::bytes::eq(digest.Value(), kExpectedHashWithOffset))
        << "Digest =" << api::utils::bytes::toHex(digest.Value());
}

TEST(Hashing, QT_5)
{
    auto cryptoProvider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);

    ASSERT_TRUE(cryptoProvider);

    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    /* C1 */ const std::uint64_t kAlgId = cryptoProvider->ConvertToAlgId(kSHA256);

    ASSERT_NE(kAlgId, kAlgIdUndefined);

    // Step 1
    auto hash = cryptoProvider->CreateHashFunctionCtx(kAlgId);
    ASSERT_TRUE(hash.HasValue()) << "Error : " << hash.Error().Message();
    auto& hashCtx = hash.Value();

    // Step 2
    auto startWithoutIv = hashCtx->Start();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
    ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();

    // Step 3
    auto updateResult = hashCtx->Update(k3rdMessage);
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();

    // Step 4
    auto restrictedObj =
        util::ImportSecuredObjFromFile<cryp::SecretSeed>(*cryptoProvider, *ksp, kRestrictedUseObj);
    ASSERT_TRUE(restrictedObj);
    ASSERT_TRUE(restrictedObj.HasValue());
    
    // Step 5
    updateResult = hashCtx->Update(*restrictedObj.Value());
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();

    // Step 6
    updateResult = hashCtx->Update(kUnitUpdate);
    ASSERT_TRUE(updateResult) << "Error : " << updateResult.Error().Message();
    
    // Step 7
    auto finishResult = hashCtx->Finish();
    ASSERT_TRUE(finishResult.HasValue()) << "Error : " << finishResult.Error().Message();
    ASSERT_TRUE(hashCtx->GetDigestService()->IsFinished());

    ASSERT_TRUE(api::utils::bytes::eq(finishResult.Value(), kExpectedHash));

    // Step 8
    {
        auto startWithoutIv = hashCtx->Start();
        ASSERT_TRUE(hashCtx->GetDigestService()->IsStarted());
        ASSERT_TRUE(startWithoutIv) << "Error : " << startWithoutIv.Error().Message();
        ASSERT_FALSE(hashCtx->GetDigestService()->IsFinished());
    }
}
} // namespace qt
} // namespace crypto
} // namespace ara
