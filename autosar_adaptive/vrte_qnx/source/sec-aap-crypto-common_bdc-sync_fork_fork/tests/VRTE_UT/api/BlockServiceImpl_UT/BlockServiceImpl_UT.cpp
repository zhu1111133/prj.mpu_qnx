/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "AlgIdMapping.hpp"
#include "BlockServiceImpl.hpp"
#include "IpcHelper.hpp"
#include "MockPrivateKey.hpp"
#include "entry_point.h"

#include "UT_Utils.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(BlockServiceImpl, GetIvSize_CTR_AES_128)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    auto ivSize = blockService.GetIvSize();

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, ivSize);
}

TEST(BlockServiceImpl, GetIvSize_CBC_AES_128)
{
    BlockServiceImpl blockService{CtxAlgId::CBC_AES_128_PKCS7};

    auto ivSize = blockService.GetIvSize();

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, ivSize);
}

TEST(BlockServiceImpl, GetIvSize_InvalidAlgId)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};

    auto ivSize = blockService.GetIvSize();

    ASSERT_EQ(0, ivSize);
}

TEST(BlockServiceImpl, GetBlockSize_CTR_AES_128)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    auto blockSize = blockService.GetIvSize();

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, blockSize);
}

TEST(BlockServiceImpl, GetBlockSize_CBC_AES_128)
{
    BlockServiceImpl blockService{CtxAlgId::CBC_AES_128_PKCS7};

    auto blockSize = blockService.GetIvSize();

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, blockSize);
}

TEST(BlockServiceImpl, GetBlockSize_InvalidAlgId)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};

    auto blockSize = blockService.GetIvSize();

    ASSERT_EQ(0, blockSize);
}

TEST(BlockServiceImpl, CheckSeekOffsetBoundary_BellowBoundary)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};

    const std::int64_t offset = -0x1;
    auto result = blockService.CheckSeekOffsetBoundary(offset, true);
    ASSERT_FALSE(result);
    auto res = blockService.UpdateCurrentSeekOffset(offset, true);
    ASSERT_FALSE(res);
}

TEST(BlockServiceImpl, CheckSeekOffsetBoundary_KBellowBoundary)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};
    blockService.UpdateCurrentSeekOffset(5, true);

    const std::int64_t offset = -0x6;
    auto result = blockService.CheckSeekOffsetBoundary(offset, false);
    ASSERT_FALSE(result);
    auto res = blockService.UpdateCurrentSeekOffset(offset, false);
    ASSERT_FALSE(res);
}

TEST(BlockServiceImpl, CheckSeekOffsetBoundary_AboveBoundary)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};
    blockService.UpdateCurrentSeekOffset(5, false);

    const std::int64_t offset = 9223372036854775792;
    blockService.UpdateCurrentSeekOffset(offset, false);
    auto result = blockService.CheckSeekOffsetBoundary(offset, true);
    result = blockService.CheckSeekOffsetBoundary(offset, false);
    ASSERT_FALSE(result);
    auto res = blockService.UpdateCurrentSeekOffset(offset, false);
    ASSERT_FALSE(res);
}

TEST(BlockServiceImpl, IsValidIvSize_True)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    std::size_t ivSize = api::utils::AES_BLOCK_SIZE_16;

    auto isValid = blockService.IsValidIvSize(ivSize);

    ASSERT_TRUE(isValid);
}

TEST(BlockServiceImpl, IsValidIvSize_False)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    std::size_t ivSize = PRIVATE_KEY_SIZE_3072;

    auto isValid = blockService.IsValidIvSize(ivSize);

    ASSERT_FALSE(isValid);
}

TEST(BlockServiceImpl, GetActualIvBitLengt_SetIvLength)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    Uuid uid;
    uid.mQwordMs = 9;
    uid.mQwordLs = 3;

    CryptoObjectUid cryptoUid;
    cryptoUid.mVersionStamp = 1;
    cryptoUid.mGeneratorUid = uid;

    blockService.getServiceData().setActualIvBitLength(9);

    core::Optional<CryptoObjectUid> ivUid{cryptoUid};

    auto actualIvBitLengt = blockService.GetActualIvBitLength(ivUid);

    ASSERT_EQ(9, actualIvBitLengt);
}
TEST(BlockServiceImpl, SetCtxId_GetCtxId)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setCtxId(CtxAlgId::CTR_AES_256);

    auto id = blockService.getServiceData().getCtxId();

    ASSERT_EQ(id, CtxAlgId::CTR_AES_256);
}

TEST(BlockServiceImpl, IsKeyBitLengthSupported_True)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setMaxKeyBitLength(9);
    blockService.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(blockService.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(blockService.GetMinKeyBitLength(), 1);

    std::size_t ivSize = 3;

    auto length = blockService.IsKeyBitLengthSupported(ivSize);

    ASSERT_TRUE(length);
}

TEST(BlockServiceImpl, IsKeyBitLengthSupported_False)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setMaxKeyBitLength(9);
    blockService.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(blockService.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(blockService.GetMinKeyBitLength(), 1);

    std::size_t ivSize = 0;

    auto length = blockService.IsKeyBitLengthSupported(ivSize);

    ASSERT_FALSE(length);
}

TEST(BlockServiceImpl, GetMinKeyBitLength_SetMinLength)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setMinKeyBitLength(3);

    auto minKeyBitLength = blockService.GetMinKeyBitLength();

    ASSERT_EQ(minKeyBitLength, 3);
}

TEST(BlockServiceImpl, GetMaxKeyBitLength_SetMaxLength)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setMaxKeyBitLength(99);

    auto maxKeyBitLength = blockService.GetMaxKeyBitLength();

    ASSERT_EQ(maxKeyBitLength, 99);
}

TEST(BlockServiceImpl, GetActualKeyBitLength_SetKeyBitLength)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    blockService.getServiceData().setKeyLength(99);

    auto keyBitLength = blockService.GetActualKeyBitLength();

    ASSERT_EQ(keyBitLength, 99);
}

TEST(BlockServiceImpl, GetAllowedUsage)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    auto allowedUsage = blockService.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, ara::crypto::kAllowPrototypedOnly);

    blockService.getServiceData().setAllowedFlags(ara::crypto::kAlgIdDefault);

    allowedUsage = blockService.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, ara::crypto::kAlgIdDefault);
}

TEST(BlockServiceImpl, GetActualKeyCOUID)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    auto couid = blockService.GetActualKeyCOUID();

    ASSERT_EQ(couid, CryptoObjectUid{});
}

TEST(BlockServiceImpl, IsKeyAvailable_SetKeyAvailable)
{
    BlockServiceImpl blockService{CtxAlgId::CTR_AES_128};

    auto isKeyAvailable = blockService.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, false);

    blockService.getServiceData().setKeyAvailable(true);

    isKeyAvailable = blockService.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, true);
}

TEST(BlockServiceImpl, Init)
{
    struct TestInput
    {
        std::vector<CryptoAlgId> CtxAlgIds;
        size_t BlockSize;
        size_t IvSize;
        bool IsBytewiseMode;
        bool IsSeekableMode;
        bool IsIVNeeded;
        bool IsPaddingNeeded;
    };

    const std::vector<TestInput> inputs{
        TestInput{
            {CtxAlgId::CTR_AES_128, CtxAlgId::CTR_AES_192, CtxAlgId::CTR_AES_256},
            api::utils::AES_BLOCK_SIZE_16,
            api::utils::AES_BLOCK_SIZE_16,
            true,
            true,
            true,
            false,
        },
        TestInput{
            {CtxAlgId::CBC_AES_128_PKCS7, CtxAlgId::CBC_AES_192_PKCS7, CtxAlgId::CBC_AES_256_PKCS7},
            api::utils::AES_BLOCK_SIZE_16,
            api::utils::AES_BLOCK_SIZE_16,
            false,
            false,
            true,
            true,
        },
    };

    for (const auto& in: inputs)
    {
        for (const auto algId: in.CtxAlgIds)
        {
            BlockServiceImpl bs{algId};

            ASSERT_EQ(bs.GetBlockSize(), in.BlockSize) << AlgNameFromId(algId);
            ASSERT_EQ(bs.GetIvSize(), in.IvSize) << AlgNameFromId(algId);
            ASSERT_EQ(bs.IsBytewiseMode, in.IsBytewiseMode) << AlgNameFromId(algId);
            ASSERT_EQ(bs.IsSeekableMode, in.IsSeekableMode) << AlgNameFromId(algId);
            ASSERT_EQ(bs.IsIVNeeded, in.IsIVNeeded) << AlgNameFromId(algId);
            ASSERT_EQ(bs.HasPadding, in.IsPaddingNeeded) << AlgNameFromId(algId);
        }
    }
}

TEST(BlockServiceImpl, Init_InvalidAlgId)
{
    BlockServiceImpl blockService{KeyAlgId::kRsa3072};

    ASSERT_EQ(blockService.GetBlockSize(), 0);
    ASSERT_EQ(blockService.GetIvSize(), 0);
    ASSERT_FALSE(blockService.IsBytewiseMode);
    ASSERT_FALSE(blockService.IsSeekableMode);
    ASSERT_FALSE(blockService.IsIVNeeded);
}

TEST(BlockServiceImpl, OperatorNewDelete)
{
    auto blk = new BlockServiceImpl{CtxAlgId::CTR_AES_128};
    ASSERT_TRUE(blk);
    delete blk;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
