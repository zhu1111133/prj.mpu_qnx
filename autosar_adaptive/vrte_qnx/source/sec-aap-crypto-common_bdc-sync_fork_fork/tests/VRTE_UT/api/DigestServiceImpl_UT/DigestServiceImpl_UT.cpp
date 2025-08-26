/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "DigestServiceImpl.hpp"
#include "MockCryptoHandlerIf.hpp"
#include <vector>

#include "entry_point.h"

#include "UT_Utils.hpp"

static const uint8_t kMessage[9]{0x00};

static const ara::crypto::ReadOnlyMemRegion kMemRegion{&kMessage[0], sizeof(kMessage)};
const size_t kOffset{0};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
const size_t kSymmKeySize16{16U};

TEST(DigestServiceImpl, GetDigestSize)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(16, digestService.GetDigestSize());
}

TEST(DigestServiceImpl, Compare)
{
    const std::vector<CryptoAlgId> algIds{CtxAlgId::GMAC_AES_128,
                                          CtxAlgId::GMAC_AES_192,
                                          CtxAlgId::GMAC_AES_256,
                                          CtxAlgId::CMAC_AES_128,
                                          CtxAlgId::CMAC_AES_192,
                                          CtxAlgId::CMAC_AES_256,
                                          CtxAlgId::GCM_AES_128,
                                          CtxAlgId::GCM_AES_192,
                                          CtxAlgId::GCM_AES_256,
                                          CtxAlgId::SHA_1,
                                          CtxAlgId::SHA_224,
                                          CtxAlgId::SHA_256,
                                          CtxAlgId::SHA_384,
                                          CtxAlgId::SHA_512,
                                          CtxAlgId::HMAC_SHA_1,
                                          CtxAlgId::HMAC_SHA_256,
                                          CtxAlgId::HMAC_SHA_384,
                                          CtxAlgId::HMAC_SHA_512};

    for (auto alg: algIds)
    {
        NiceMock<MockCryptoHandlerIf> handler;
        DigestServiceImpl digestService{alg, handler};

        EXPECT_CALL(handler, digestCompare).WillOnce(Return(core::Result<bool>::FromValue(true)));

        auto result = digestService.Compare(kMemRegion, kOffset);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_EQ(true, *result);
    }
}

TEST(DigestServiceImpl, Compare_UnknownAlgId)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{KeyAlgId::kRsa2048, handler};

    auto result = digestService.Compare(kMemRegion, kOffset);
    ASSERT_FALSE(result.HasValue());
}

TEST(DigestServiceImpl, CompareNullHandler)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{KeyAlgId::kRsa2048, handler};
    auto result = digestService.Compare(kMemRegion, kOffset);
    ASSERT_FALSE(result);
}

TEST(DigestServiceImpl, IsStarted)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_FALSE(digestService.IsStarted());

    digestService.getServiceData().setStarted(true);

    ASSERT_TRUE(digestService.IsStarted());
}

TEST(DigestServiceImpl, IsFinished)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_FALSE(digestService.IsFinished());

    digestService.getServiceData().setFinished(true);

    ASSERT_TRUE(digestService.IsFinished());
}

TEST(DigestServiceImpl, GetIvSize_GMAC_AES_128)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, digestService.GetIvSize());
}

TEST(DigestServiceImpl, GetIvSize_InvalidAlgId)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{KeyAlgId::kRsa3072, handler};

    ASSERT_EQ(std::numeric_limits<size_t>::max(), digestService.GetIvSize());
}

TEST(DigestServiceImpl, GetBlockSize_DefaultValue)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(0, digestService.GetBlockSize());
}

TEST(DigestServiceImpl, GetBlockSize)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, digestService.GetBlockSize());
}

TEST(DigestServiceImpl, IsValidIvSize_True)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    std::size_t ivSize = api::utils::AES_BLOCK_SIZE_16;

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_TRUE(digestService.IsValidIvSize(ivSize));
}

TEST(DigestServiceImpl, IsValidIvSize_False)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    std::size_t ivSize = PRIVATE_KEY_SIZE_3072;

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_FALSE(digestService.IsValidIvSize(ivSize));
}

TEST(DigestServiceImpl, GetActualIvBitLengt_SetIvLength)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    Uuid uid;
    uid.mQwordMs = 9;
    uid.mQwordLs = 3;

    CryptoObjectUid cryptoUid;
    cryptoUid.mVersionStamp = 1;
    cryptoUid.mGeneratorUid = uid;

    digestService.getServiceData().setActualIvBitLength(9);
    core::Optional<CryptoObjectUid> ivUid{cryptoUid};

    ASSERT_EQ(9, digestService.GetActualIvBitLength(ivUid));
}

TEST(DigestServiceImpl, IsKeyBitLengthSupported_true)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    digestService.getServiceData().setMinKeyBitLength(kSymmKeySize16);

    ASSERT_EQ(digestService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(digestService.GetMinKeyBitLength(), kSymmKeySize16);

    std::size_t ivSize = SYMM_KEY_SIZE_24;

    auto length = digestService.IsKeyBitLengthSupported(ivSize);

    ASSERT_TRUE(length);
}

TEST(DigestServiceImpl, IsKeyBitLengthSupported_false)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    digestService.getServiceData().setMinKeyBitLength(kSymmKeySize16);

    ASSERT_EQ(digestService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(digestService.GetMinKeyBitLength(), kSymmKeySize16);

    std::size_t ivSize = 0;

    auto length = digestService.IsKeyBitLengthSupported(ivSize);

    ASSERT_FALSE(length);
}

TEST(DigestServiceImpl, GetMinKeyBitLength_DefaultValue)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(0, digestService.GetMinKeyBitLength());
}

TEST(DigestServiceImpl, GetMinKeyBitLength)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setMinKeyBitLength(kSymmKeySize16);

    ASSERT_EQ(kSymmKeySize16, digestService.GetMinKeyBitLength());
}

TEST(DigestServiceImpl, GetMaxKeyBitLength_DefaultValue)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(0, digestService.GetMaxKeyBitLength());
}

TEST(DigestServiceImpl, GetMaxKeyBitLength)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);

    ASSERT_EQ(SYMM_KEY_SIZE_32, digestService.GetMaxKeyBitLength());
}

TEST(DigestServiceImpl, GetActualKeyBitLength)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setKeyLength(SYMM_KEY_SIZE_24);

    ASSERT_EQ(SYMM_KEY_SIZE_24, digestService.GetActualKeyBitLength());
}

TEST(DigestServiceImpl, GetAllowedUsage_defaultValue)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(ara::crypto::kAllowPrototypedOnly, digestService.GetAllowedUsage());
}

TEST(DigestServiceImpl, GetAllowedUsage)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setAllowedFlags(ara::crypto::kAlgIdDefault);

    ASSERT_EQ(ara::crypto::kAlgIdDefault, digestService.GetAllowedUsage());
}

TEST(DigestServiceImpl, GetActualKeyCOUID)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(CryptoObjectUid{}, digestService.GetActualKeyCOUID());
}

TEST(DigestServiceImpl, IsKeyAvailable_false)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    ASSERT_EQ(false, digestService.IsKeyAvailable());
}

TEST(DigestServiceImpl, IsKeyAvailable_true)
{
    NiceMock<MockCryptoHandlerIf> handler;
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128, handler};

    digestService.getServiceData().setKeyAvailable(true);

    ASSERT_EQ(true, digestService.IsKeyAvailable());
}

TEST(DigestServiceImpl, OperatorNewDelete)
{
    NiceMock<MockCryptoHandlerIf> handler;
    auto* srv = new DigestServiceImpl{CtxAlgId::GMAC_AES_128, handler};
    ASSERT_TRUE(srv);
    delete srv;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
