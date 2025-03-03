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
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    std::vector<CryptoAlgId> algIds{
        CtxAlgId::CMAC_AES_128,
        CtxAlgId::CMAC_AES_192,
        CtxAlgId::CMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, algId, CryptoTransform::kMacGenerate),
                  CryptoErrc::kNoError)
            << "SetKey failed for algId " << algId;

        const std::uint8_t msg[16]{0};
        ASSERT_EQ(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError)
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

        std::uint32_t objId;
        size_t objSize;
        ara::crypto::Guid objGenerator;
        std::uint64_t objVersion;

        // finish without signature

        ASSERT_EQ(provider.Finish(false, objId, objSize, objGenerator, objVersion),
                  CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::uint8_t digest[digestSize];
        ASSERT_EQ(provider.GetDigest(digest, digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest,
                                          digestSize));

        bool res = false;
        ASSERT_EQ(provider.Compare(expectedDigest.data(), expectedDigest.size(), res),
                  CryptoErrc::kNoError);
        ASSERT_TRUE(res);

        // finish with signature

        const std::uint32_t expectedObjId = 23;
        EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedObjId));

        ASSERT_EQ(provider.Finish(true, objId, objSize, objGenerator, objVersion),
                  CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        ASSERT_EQ(objId, expectedObjId);
        ASSERT_EQ(objSize, api::utils::AES_BLOCK_SIZE_16);
        ASSERT_FALSE(objGenerator.IsNil());
        ASSERT_NE(objVersion, 0);
    }
}

TEST_F(DaemonWolfsslMac, Gmac)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    std::vector<CryptoAlgId> algIds{
        CtxAlgId::GMAC_AES_128,
        CtxAlgId::GMAC_AES_192,
        CtxAlgId::GMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, algId, CryptoTransform::kMacGenerate),
                  CryptoErrc::kNoError)
            << "SetKey failed for algId " << algId;

        const std::uint8_t iv[16]{0};
        ASSERT_EQ(provider.Start(iv, sizeof(iv)), CryptoErrc::kNoError)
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
        ASSERT_EQ(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        const std::uint32_t seedId = 1;
        ASSERT_EQ(provider.Update(seedId), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        std::uint32_t objId;
        size_t objSize;
        ara::crypto::Guid objGenerator;
        std::uint64_t objVersion;

        // finish without signature

        ASSERT_EQ(provider.Finish(false, objId, objSize, objGenerator, objVersion),
                  CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::uint8_t digest[digestSize];
        ASSERT_EQ(provider.GetDigest(digest, digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest,
                                          digestSize));

        bool res = false;
        ASSERT_EQ(provider.Compare(expectedDigest.data(), expectedDigest.size(), res),
                  CryptoErrc::kNoError);
        ASSERT_TRUE(res);

        // finish with signature
        const std::uint32_t expectedObjId = 23;
        EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedObjId));

        ASSERT_EQ(provider.Finish(true, objId, objSize, objGenerator, objVersion),
                  CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        ASSERT_EQ(objId, expectedObjId);
        ASSERT_EQ(objSize, api::utils::AES_BLOCK_SIZE_16);
        ASSERT_FALSE(objGenerator.IsNil());
        ASSERT_NE(objVersion, 0);
    }
}

TEST_F(DaemonWolfsslMac, GmacWithSeedIv)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    std::vector<CryptoAlgId> algIds{
        CtxAlgId::GMAC_AES_128,
        CtxAlgId::GMAC_AES_192,
        CtxAlgId::GMAC_AES_256,
    };

    for (auto algId: algIds)
    {
        const std::uint32_t keyId = 0;
        ASSERT_EQ(provider.SetKey(keyId, algId, CryptoTransform::kMacGenerate),
                  CryptoErrc::kNoError)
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
        ASSERT_EQ(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError)
            << "Update failed for algId " << algId;

        std::uint32_t objId;
        size_t objSize;
        ara::crypto::Guid objGenerator;
        std::uint64_t objVersion;

        ASSERT_EQ(provider.Finish(false, objId, objSize, objGenerator, objVersion),
                  CryptoErrc::kNoError)
            << "Finish failed for algId " << algId;

        std::size_t digestSize{api::utils::AES_BLOCK_SIZE_16};
        std::uint8_t digest[digestSize];
        ASSERT_EQ(provider.GetDigest(digest, digestSize), CryptoErrc::kNoError)
            << "GetDigest failed for algId " << algId;

        ASSERT_TRUE(api::utils::bytes::eq(expectedDigest.data(),
                                          expectedDigest.size(),
                                          digest,
                                          digestSize));
    }
}

TEST_F(DaemonWolfsslMac, SetKeyInvalidKeyId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CtxAlgId::CMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, SetKeyGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CtxAlgId::CMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(1, CtxAlgId::GMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, FinishSignatureCreationFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_EQ(provider.SetKey(1, CtxAlgId::GMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    std::uint32_t objId;
    size_t objSize;
    ara::crypto::Guid objGenerator;
    std::uint64_t objVersion;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Finish(true, objId, objSize, objGenerator, objVersion),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, InvalidAlgId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_NE(provider.SetKey(1, CtxAlgId::CBC_AES_256_PKCS7, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);
    ASSERT_NE(provider.Start(nullptr, 0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Start(0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(nullptr, 0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);

    std::uint32_t objId;
    size_t objSize;
    ara::crypto::Guid objGenerator;
    std::uint64_t objVersion;
    ASSERT_NE(provider.Finish(true, objId, objSize, objGenerator, objVersion),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GetDigestMemCopyFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};
    size_t outSize = 0;
    ASSERT_NE(provider.GetDigest(nullptr, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GmacInvalidSeedId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_EQ(provider.SetKey(1, CtxAlgId::GMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Start(0), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CmacInvalidSeedId)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_EQ(provider.SetKey(1, CtxAlgId::CMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Update(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, GmacUpdateWolfsslFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_EQ(provider.SetKey(1, CtxAlgId::GMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_GmacUpdate).WillRepeatedly(Return(-1));

    const std::uint8_t iv[16]{0};
    const std::uint8_t msg[16]{0};

    ASSERT_EQ(provider.Start(iv, sizeof(iv)), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError);

    ASSERT_EQ(provider.Start(1), CryptoErrc::kNoError);
    ASSERT_NE(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMac, CmacUpdateWolfsslFails)
{
    providers::wolfcrypt_provider::MacImpl provider{mKsp};

    ASSERT_EQ(provider.SetKey(1, CtxAlgId::CMAC_AES_128, CryptoTransform::kMacGenerate),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillRepeatedly(Return(-1));

    const std::uint8_t msg[16]{0};

    ASSERT_NE(provider.Update(msg, sizeof(msg)), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
