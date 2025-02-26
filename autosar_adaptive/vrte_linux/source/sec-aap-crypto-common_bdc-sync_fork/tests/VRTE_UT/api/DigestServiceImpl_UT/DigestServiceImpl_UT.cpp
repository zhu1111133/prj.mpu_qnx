#include "AlgId.hpp"
#include "DigestServiceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockCryptoHandlerIf.hpp"
#include <vector>

#include "entry_point.h"

#include "UT_Utils.hpp"

static const uint8_t kMessage[9]{0x00};

static const ara::crypto::ReadOnlyMemRegion kMemRegion{kMessage, sizeof(kMessage)};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(DigestServiceImpl, GetDigestSize)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(16, digestService.GetDigestSize());
}

TEST(DigestServiceImpl, Compare)
{
    const std::vector<CryptoAlgId> algIds{
        CtxAlgId::GMAC_AES_128,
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
    };

    for (auto alg: algIds)
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::HashFuncCtx};

        DigestServiceImpl digestService{alg};

        std::shared_ptr<CryptoHandlerIf> handler =
            std::make_shared<CryptoHandlerCommon>(ipc::Connection::Uptr{ipc.mMock});

        digestService.SetHandler(handler);

        ipc.mTargetMem->flag_1 = true;

        auto result = digestService.Compare(kMemRegion);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_EQ(true, *result);
    }
}

TEST(DigestServiceImpl, Compare_UnknownAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::VerifierCtx};

    DigestServiceImpl digestService{KeyAlgId::kRsa2048};

    auto handler = std::make_shared<CryptoHandlerCommon>(ipc::Connection::Uptr{ipc.mMock});

    digestService.SetHandler(handler);

    auto result = digestService.Compare(kMemRegion);
    ASSERT_FALSE(result);
}

TEST(DigestServiceImpl, CompareNullHandler)
{
    DigestServiceImpl digestService{KeyAlgId::kRsa2048};
    auto result = digestService.Compare(kMemRegion);
    ASSERT_FALSE(result);
}

TEST(DigestServiceImpl, IsStarted)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_FALSE(digestService.IsStarted());

    digestService.getServiceData().setStarted(true);

    ASSERT_TRUE(digestService.IsStarted());
}

TEST(DigestServiceImpl, IsFinished)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_FALSE(digestService.IsFinished());

    digestService.getServiceData().setFinished(true);

    ASSERT_TRUE(digestService.IsFinished());
}

TEST(DigestServiceImpl, GetIvSize_GMAC_AES_128)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, digestService.GetIvSize());
}

TEST(DigestServiceImpl, GetIvSize_InvalidAlgId)
{
    DigestServiceImpl digestService{KeyAlgId::kRsa3072};

    ASSERT_EQ(std::numeric_limits<size_t>::max(), digestService.GetIvSize());
}

TEST(DigestServiceImpl, GetBlockSize_DefaultValue)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(0, digestService.GetBlockSize());
}

TEST(DigestServiceImpl, GetBlockSize)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, digestService.GetBlockSize());
}

TEST(DigestServiceImpl, IsValidIvSize_True)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    std::size_t ivSize = api::utils::AES_BLOCK_SIZE_16;

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_TRUE(digestService.IsValidIvSize(ivSize));
}

TEST(DigestServiceImpl, IsValidIvSize_False)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    std::size_t ivSize = PRIVATE_KEY_SIZE_3072;

    digestService.getServiceData().setIvSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_FALSE(digestService.IsValidIvSize(ivSize));
}

TEST(DigestServiceImpl, GetActualIvBitLengt_SetIvLength)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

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
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    digestService.getServiceData().setMinKeyBitLength(api::utils::SYMM_KEY_SIZE_16);

    ASSERT_EQ(digestService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(digestService.GetMinKeyBitLength(), api::utils::SYMM_KEY_SIZE_16);

    std::size_t ivSize = SYMM_KEY_SIZE_24;

    auto length = digestService.IsKeyBitLengthSupported(ivSize);

    ASSERT_TRUE(length);
}

TEST(DigestServiceImpl, IsKeyBitLengthSupported_false)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    digestService.getServiceData().setMinKeyBitLength(api::utils::SYMM_KEY_SIZE_16);

    ASSERT_EQ(digestService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(digestService.GetMinKeyBitLength(), api::utils::SYMM_KEY_SIZE_16);

    std::size_t ivSize = 0;

    auto length = digestService.IsKeyBitLengthSupported(ivSize);

    ASSERT_FALSE(length);
}

TEST(DigestServiceImpl, GetMinKeyBitLength_DefaultValue)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(0, digestService.GetMinKeyBitLength());
}

TEST(DigestServiceImpl, GetMinKeyBitLength)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setMinKeyBitLength(api::utils::SYMM_KEY_SIZE_16);

    ASSERT_EQ(api::utils::SYMM_KEY_SIZE_16, digestService.GetMinKeyBitLength());
}

TEST(DigestServiceImpl, GetMaxKeyBitLength_DefaultValue)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(0, digestService.GetMaxKeyBitLength());
}

TEST(DigestServiceImpl, GetMaxKeyBitLength)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);

    ASSERT_EQ(SYMM_KEY_SIZE_32, digestService.GetMaxKeyBitLength());
}

TEST(DigestServiceImpl, GetActualKeyBitLength)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setKeyLength(SYMM_KEY_SIZE_24);

    ASSERT_EQ(SYMM_KEY_SIZE_24, digestService.GetActualKeyBitLength());
}

TEST(DigestServiceImpl, GetAllowedUsage_defaultValue)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(ara::crypto::kAllowPrototypedOnly, digestService.GetAllowedUsage());
}

TEST(DigestServiceImpl, GetAllowedUsage)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setAllowedFlags(ara::crypto::kAlgIdDefault);

    ASSERT_EQ(ara::crypto::kAlgIdDefault, digestService.GetAllowedUsage());
}

TEST(DigestServiceImpl, GetActualKeyCOUID)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(CryptoObjectUid{}, digestService.GetActualKeyCOUID());
}

TEST(DigestServiceImpl, IsKeyAvailable_false)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    ASSERT_EQ(false, digestService.IsKeyAvailable());
}

TEST(DigestServiceImpl, IsKeyAvailable_true)
{
    DigestServiceImpl digestService{CtxAlgId::GMAC_AES_128};

    digestService.getServiceData().setKeyAvailable(true);

    ASSERT_EQ(true, digestService.IsKeyAvailable());
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
