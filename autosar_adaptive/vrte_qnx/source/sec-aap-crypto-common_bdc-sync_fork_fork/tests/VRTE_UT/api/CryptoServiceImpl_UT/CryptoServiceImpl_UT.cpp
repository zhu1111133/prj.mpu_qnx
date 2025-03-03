/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoServiceImpl.hpp"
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
const size_t SYMM_KEY_SIZE_16{16U};

TEST(CryptoServiceImpl, GetMaxInputSize_DefaultValue)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(0, cryptoService.GetMaxInputSize());
}

TEST(CryptoServiceImpl, GetMaxInputSize)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    cryptoService.getServiceData().setMaxInputSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, cryptoService.GetMaxInputSize());
}

TEST(CryptoServiceImpl, GetMaxOutputSize_DefaultValue)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(0, cryptoService.GetMaxOutputSize());
}

TEST(CryptoServiceImpl, GetMaxOutputSize)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    cryptoService.getServiceData().setMaxOutputSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, cryptoService.GetMaxOutputSize());
}

TEST(CryptoServiceImpl, GetBlockSize_DefaultValue)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(0, cryptoService.GetBlockSize());
}

TEST(CryptoServiceImpl, GetBlockSize)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);

    ASSERT_EQ(api::utils::AES_BLOCK_SIZE_16, cryptoService.GetBlockSize());
}

TEST(CryptoServiceImpl, IsKeyBitLengthSupported_true)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    cryptoService.getServiceData().setMinKeyBitLength(SYMM_KEY_SIZE_16);

    ASSERT_EQ(cryptoService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(cryptoService.GetMinKeyBitLength(), SYMM_KEY_SIZE_16);

    std::size_t ivSize = SYMM_KEY_SIZE_24;

    auto length = cryptoService.IsKeyBitLengthSupported(ivSize);

    ASSERT_TRUE(length);
}

TEST(CryptoServiceImpl, IsKeyBitLengthSupported_false)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);
    cryptoService.getServiceData().setMinKeyBitLength(SYMM_KEY_SIZE_16);

    ASSERT_EQ(cryptoService.GetMaxKeyBitLength(), SYMM_KEY_SIZE_32);
    ASSERT_EQ(cryptoService.GetMinKeyBitLength(), SYMM_KEY_SIZE_16);

    std::size_t ivSize = 0;

    auto length = cryptoService.IsKeyBitLengthSupported(ivSize);

    ASSERT_FALSE(length);
}

TEST(CryptoServiceImpl, GetMinKeyBitLength_DefaultValue)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(0, cryptoService.GetMinKeyBitLength());
}

TEST(CryptoServiceImpl, GetMinKeyBitLength)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setMinKeyBitLength(SYMM_KEY_SIZE_16);

    ASSERT_EQ(SYMM_KEY_SIZE_16, cryptoService.GetMinKeyBitLength());
}

TEST(CryptoServiceImpl, GetMaxKeyBitLength_DefaultValue)
{
    CryptoServiceImpl cryptoService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(0, cryptoService.GetMaxKeyBitLength());
}

TEST(CryptoServiceImpl, GetMaxKeyBitLength)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setMaxKeyBitLength(SYMM_KEY_SIZE_32);

    ASSERT_EQ(SYMM_KEY_SIZE_32, cryptoService.GetMaxKeyBitLength());
}

TEST(CryptoServiceImpl, GetActualKeyBitLength)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setKeyLength(SYMM_KEY_SIZE_24);

    ASSERT_EQ(SYMM_KEY_SIZE_24, cryptoService.GetActualKeyBitLength());
}

TEST(CryptoServiceImpl, GetAllowedUsage_defaultValue)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    ASSERT_EQ(ara::crypto::kAllowPrototypedOnly, cryptoService.GetAllowedUsage());
}

TEST(CryptoServiceImpl, GetAllowedUsage)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setAllowedFlags(ara::crypto::kAlgIdDefault);

    ASSERT_EQ(ara::crypto::kAlgIdDefault, cryptoService.GetAllowedUsage());
}

TEST(CryptoServiceImpl, GetActualKeyCOUID)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    ASSERT_EQ(CryptoObjectUid{}, cryptoService.GetActualKeyCOUID());
}

TEST(CryptoServiceImpl, IsKeyAvailable_false)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    ASSERT_EQ(false, cryptoService.IsKeyAvailable());
}

TEST(CryptoServiceImpl, IsKeyAvailable_true)
{
    CryptoServiceImpl cryptoService{KeyAlgId::kRsa2048};

    cryptoService.getServiceData().setKeyAvailable(true);

    ASSERT_EQ(true, cryptoService.IsKeyAvailable());
}

TEST(CryptoServiceImpl, OperatorNewDelete)
{
    auto serv = new CryptoServiceImpl{KeyAlgId::kRsa2048};
    ASSERT_TRUE(serv);
    delete serv;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
