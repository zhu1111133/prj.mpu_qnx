#include <cstring>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "BytesUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/MacImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;
using namespace ara::crypto;

class DaemonWolfsslMac : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslMac, Cmac)
{
    const std::vector<CryptoAlgId> algIds{
        CtxAlgId::CMAC_AES_128,
        CtxAlgId::CMAC_AES_192,
        CtxAlgId::CMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        providers::wolfcrypt_provider::MacImpl provider{mKsp, algId};

        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
            << "SetKey failed for algId " << algId;

        ara::crypto::ReadOnlyMemRegion iv{};
        ASSERT_EQ(provider.Start(iv), CryptoErrc::kNoError)
            << "Start failed for algId " << algId;

        const std::uint8_t msg[16]{0};
        ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        const std::uint32_t seedId = 1;
        ASSERT_EQ(provider.Update(seedId), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        const auto expectedDigest{api::utils::bytes::fromHex("00112233445566778899aabbccddeeff")};
        auto cmacFinal = [expectedDigest](Cmac*, byte* out, word32*) -> int {
            std::memcpy(out, expectedDigest.data(), expectedDigest.size());
            return 0;
        };

        EXPECT_CALL(mWolfssl, wc_CmacFinal).WillRepeatedly(Invoke(cmacFinal));

        size_t objSize{};

        cryp::CryptoObject::COIdentifier objCoid{};

        // finish without signature

        ASSERT_EQ(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::vector<uint8_t> digest{};
        digest.resize(digestSize);

        ASSERT_EQ(provider.GetDigest(digest.data(), digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest.data(),
                                          digestSize));

        bool res = false;
        const size_t offset = 0;
        ASSERT_EQ(provider.Compare(expectedDigest, offset, res), CryptoErrc::kNoError);
        ASSERT_TRUE(res);

        {
            // offset bigger than expectedDigest size
            ASSERT_EQ(provider.Compare(expectedDigest, 20, res), CryptoErrc::kAboveBoundary);
            ASSERT_TRUE(res);
        }

        // finish with signature

        const std::uint32_t expectedObjId = 23;
        EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedObjId));

        ASSERT_EQ(provider.Finish(true, objSize, objCoid), CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        ASSERT_EQ(objSize, api::utils::AES_BLOCK_SIZE_16);
        ASSERT_FALSE(objCoid.mCouid.IsNil());
    }
}

TEST_F(DaemonWolfsslMac, Gmac)
{
    const std::vector<CryptoAlgId> algIds{
        CtxAlgId::GMAC_AES_128,
        CtxAlgId::GMAC_AES_192,
        CtxAlgId::GMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        providers::wolfcrypt_provider::MacImpl provider{mKsp, algId};

        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
            << "SetKey failed for algId " << algId;

        const std::uint8_t iv[16]{0};
        ASSERT_EQ(provider.Start(iv), CryptoErrc::kNoError) << "Start failed for algId " << algId;

        const auto expectedDigest{api::utils::bytes::fromHex("00112233445566778899aabbccddeeff")};
        auto gmacUpdate =
            [expectedDigest](Gmac*, const byte*, word32, const byte*, word32, byte* authTag, word32)
            -> int {
            std::memcpy(authTag, expectedDigest.data(), expectedDigest.size());
            return 0;
        };

        EXPECT_CALL(mWolfssl, wc_GmacUpdate).WillRepeatedly(Invoke(gmacUpdate));

        const std::uint8_t msg[16]{0};
        ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        const std::uint32_t seedId = 1;
        ASSERT_EQ(provider.Update(seedId), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        size_t objSize{};

        cryp::CryptoObject::COIdentifier objCoid{};

        // finish without signature

        ASSERT_EQ(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::vector<uint8_t> digest{};
        digest.resize(digestSize);

        ASSERT_EQ(provider.GetDigest(digest.data(), digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest.data(),
                                          digestSize));

        bool res = false;
        const size_t offset = 0;
        ASSERT_EQ(provider.Compare(expectedDigest, offset, res), CryptoErrc::kNoError);
        ASSERT_TRUE(res);

        // finish with signature
        const std::uint32_t expectedObjId = 23;
        EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedObjId));

        ASSERT_EQ(provider.Finish(true, objSize, objCoid), CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        ASSERT_EQ(objSize, api::utils::AES_BLOCK_SIZE_16);
        ASSERT_FALSE(objCoid.mCouid.IsNil());
    }
}

TEST_F(DaemonWolfsslMac, GmacWithSeedIv)
{
    const std::vector<CryptoAlgId> algIds{
        CtxAlgId::GMAC_AES_128,
        CtxAlgId::GMAC_AES_192,
        CtxAlgId::GMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        providers::wolfcrypt_provider::MacImpl provider{mKsp, algId};

        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
            << "SetKey failed for algId " << algId;

        const std::size_t seedId = 1;
        ASSERT_EQ(provider.Start(seedId), CryptoErrc::kNoError)
            << "Start failed for algId " << algId;

        const auto expectedDigest{api::utils::bytes::fromHex("00112233445566778899aabbccddeeff")};
        auto gmacUpdate =
            [expectedDigest](Gmac*, const byte*, word32, const byte*, word32, byte* authTag, word32)
            -> int {
            std::memcpy(authTag, expectedDigest.data(), expectedDigest.size());
            return 0;
        };

        EXPECT_CALL(mWolfssl, wc_GmacUpdate).WillRepeatedly(Invoke(gmacUpdate));

        const std::uint8_t msg[16]{0};
        ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        size_t objSize{};

        cryp::CryptoObject::COIdentifier objCoid{};

        ASSERT_EQ(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::uint8_t digest[api::utils::AES_BLOCK_SIZE_16];
        ASSERT_EQ(provider.GetDigest(digest, digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest,
                                          digestSize));
    }
}

TEST_F(DaemonWolfsslMac, Hmac)
{
    const std::map<CryptoAlgId, size_t> algIds{{CtxAlgId::HMAC_SHA_1, 20U},
                                               {CtxAlgId::HMAC_SHA_256, 32U},
                                               {CtxAlgId::HMAC_SHA_384, 48U},
                                               {CtxAlgId::HMAC_SHA_512, 64U}};

    for (auto algId: algIds)
    {
        providers::wolfcrypt_provider::MacImpl provider{mKsp, algId.first};
        {
            const std::uint32_t keyId = 0;
            ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
                << "SetKey failed for algId " << algId.first;

            ara::crypto::ReadOnlyMemRegion iv{};
            ASSERT_EQ(provider.Start(iv), CryptoErrc::kNoError)
                << "Start failed for algId " << algId.first;

            const std::uint8_t msg[16]{0};
            ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError)
                << "Update failed for algId " << algId.first;

            const std::uint32_t seedId = 1;
            ASSERT_EQ(provider.Update(seedId), CryptoErrc::kNoError)
                << "Update failed for algId " << algId.first;

            const auto expectedDigest{
                api::utils::bytes::fromHex("00112233445566778899aabbccddeeff")};
            auto hmacFinal = [expectedDigest](Hmac*, byte* out) -> int {
                std::memcpy(out, expectedDigest.data(), expectedDigest.size());
                return 0;
            };

            EXPECT_CALL(mWolfssl, wc_HmacFinal).WillRepeatedly(Invoke(hmacFinal));

            size_t objSize{};

            cryp::CryptoObject::COIdentifier objCoid{};

            // finish without signature

            ASSERT_EQ(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError)
                << "Finish failed for algId " << algId.first;

            std::size_t digestSize{algId.second};
            std::vector<uint8_t> digest{};
            digest.resize(digestSize);
            ASSERT_EQ(provider.GetDigest(digest.data(), digestSize), CryptoErrc::kNoError)
                << "GetDigest failed for algId " << algId.first;

            // finish with signature

            const std::uint32_t expectedObjId = 23;
            EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedObjId));

            ASSERT_EQ(provider.Finish(true, objSize, objCoid), CryptoErrc::kNoError)
                << "Finish failed for algId " << algId.first;

            ASSERT_FALSE(objCoid.mCouid.IsNil());
        }
    }
}

TEST_F(DaemonWolfsslMac, SetKeyInvalidKeyId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, HmacSetKeyFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::HMAC_SHA_1};
    EXPECT_CALL(mWolfssl, wc_HmacSetKey).WillRepeatedly(Return(-1));
    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslMac, HmacSetKeyGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::HMAC_SHA_1};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, HmacUpdateFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::HMAC_SHA_1};
    const std::uint32_t keyId = 0;
    ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
        << "SetKey failed ";

    EXPECT_CALL(mWolfssl, wc_HmacUpdate).WillRepeatedly(Return(-1));

    const std::uint8_t msg[16]{0};
    ASSERT_EQ(provider.Update(msg), CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslMac, HmacUpdateGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::HMAC_SHA_1};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    const std::uint32_t keyId = 0;


    ASSERT_NE(provider.Update(keyId), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, HmacFinishFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::HMAC_SHA_1};
    const std::uint32_t keyId = 0;
    ASSERT_EQ(provider.SetKey(keyId, CryptoTransform::kMacGenerate), CryptoErrc::kNoError)
        << "SetKey failed ";

    const std::uint8_t msg[16]{0};
    ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_HmacFinal).WillRepeatedly(Return(-1));

    size_t objSize{};

    cryp::CryptoObject::COIdentifier objCoid{};

    // finish without signature

    ASSERT_EQ(provider.Finish(false, objSize, objCoid), CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslMac, GMACSetKeyGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GMACSetKeyWCSetKeyFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_GmacSetKey).WillRepeatedly(Return(-1));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CMACSetKeyGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CMACSetKeyWCSetKeyFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_InitCmac).WillRepeatedly(Return(-1));

    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CMACFinishFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_CmacFinal).WillRepeatedly(Return(-1));

    size_t objSize{};
    cryp::CryptoObject::COIdentifier objCoid{};

    ASSERT_NE(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, FinishSignatureCreationFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);

    size_t objSize{};

    cryp::CryptoObject::COIdentifier objCoid{};

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Finish(true, objSize, objCoid), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, InvalidAlgId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CBC_AES_256_PKCS7};

    ara::crypto::ReadOnlyMemRegion iv{};
    ASSERT_NE(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);
    ASSERT_NE(provider.Start(iv), CryptoErrc::kNoError);
    ASSERT_NE(provider.Start(0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(iv), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);

    size_t objSize{};
    cryp::CryptoObject::COIdentifier objCoid{};

    ASSERT_NE(provider.Finish(true, objSize, objCoid), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GetDigestMemCopyFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};
    size_t outSize = 0;
    ASSERT_NE(provider.GetDigest(nullptr, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GmacInvalidSeedId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Start(0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CmacInvalidSeedId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GmacUpdateWolfsslFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_GmacUpdate).WillRepeatedly(Return(-1));

    const std::uint8_t iv[16]{0};
    const std::uint8_t msg[16]{0};

    size_t objSize{};
    cryp::CryptoObject::COIdentifier objCoid{};

    ASSERT_EQ(provider.Start(iv), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError);
    ASSERT_NE(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError);

    ASSERT_EQ(provider.Start(1), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Update(msg), CryptoErrc::kNoError);
    ASSERT_NE(provider.Finish(false, objSize, objCoid), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CmacUpdateWolfsslFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    ASSERT_EQ(provider.SetKey(1, CryptoTransform::kMacGenerate), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillRepeatedly(Return(-1));

    const std::uint8_t msg[16]{0};

    ASSERT_NE(provider.Update(msg), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, Generate_TruncationIsZero)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    const auto result = provider.Generate({}, 0, {}, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 0);
}

TEST_F(DaemonWolfsslMac, Generate_TruncationIsNotZero)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    core::Array<uint8_t, 4> out{};
    const auto result = provider.Generate({}, 32, out, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 4);
}

TEST_F(DaemonWolfsslMac, Generate_WithIv)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    core::Array<uint8_t, 4> out{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = provider.Generate({}, 32, out, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 4);
}

TEST_F(DaemonWolfsslMac, Generate_Update_Fails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillOnce(Return(-1));

    core::Array<uint8_t, 4> out{};
    const auto result = provider.Generate({}, 32, out, core::nullopt);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslMac, Generate_Finish_Fails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_CmacFinal).WillOnce(Return(-1));

    core::Array<uint8_t, 4> out{};
    const auto result = provider.Generate({}, 32, out, core::nullopt);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslMac, Verify_TruncationIsZero)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    const auto result = provider.Verify({}, 0, {}, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_FALSE(*result);
}

TEST_F(DaemonWolfsslMac, Verify_TruncationIsNotZero)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    constexpr core::Array<uint8_t, 4> mac{};
    const auto result = provider.Verify({}, 32, mac, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_TRUE(*result);
}

TEST_F(DaemonWolfsslMac, Verify_WithIv)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::GMAC_AES_128};

    constexpr core::Array<uint8_t, 4> mac{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = provider.Verify({}, 32, mac, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_TRUE(*result);
}

TEST_F(DaemonWolfsslMac, Verify_Update_Fails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillOnce(Return(-1));

    constexpr core::Array<uint8_t, 4> mac{};
    const auto result = provider.Verify({}, 32, mac, core::nullopt);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslMac, Verify_Finish_Fails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp, CtxAlgId::CMAC_AES_128};

    EXPECT_CALL(mWolfssl, wc_CmacFinal).WillOnce(Return(-1));

    constexpr core::Array<uint8_t, 4> mac{};
    const auto result = provider.Verify({}, 32, mac, core::nullopt);
    ASSERT_FALSE(result);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
