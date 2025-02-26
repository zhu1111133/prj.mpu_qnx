/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "SignatureServiceImpl.hpp"
#include "entry_point.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(SignatureServiceImpl, IsKeyBitLengthSupported_True)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    signature.getServiceData().setMaxKeyBitLength(9);
    signature.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(signature.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(signature.GetMinKeyBitLength(), 1);

    std::size_t length = 3;

    auto isSupported = signature.IsKeyBitLengthSupported(length);

    ASSERT_TRUE(isSupported);
}

TEST(SignatureServiceImpl, IsKeyBitLengthSupported_False)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    signature.getServiceData().setMaxKeyBitLength(9);
    signature.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(signature.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(signature.GetMinKeyBitLength(), 1);

    std::size_t length = 0;

    auto isSupported = signature.IsKeyBitLengthSupported(length);

    ASSERT_FALSE(isSupported);
}

TEST(SignatureServiceImpl, GetMinKeyBitLength_SetMinLength)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(signature.GetMinKeyBitLength(), 0);

    signature.getServiceData().setMinKeyBitLength(3);

    auto minKeyBitLength = signature.GetMinKeyBitLength();

    ASSERT_EQ(minKeyBitLength, 3);
}

TEST(SignatureServiceImpl, GetMaxKeyBitLength_SetMaxLength)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(signature.GetMaxKeyBitLength(), 0);

    signature.getServiceData().setMaxKeyBitLength(99);

    auto maxKeyBitLength = signature.GetMaxKeyBitLength();

    ASSERT_EQ(maxKeyBitLength, 99);
}

TEST(SignatureServiceImpl, GetActualKeyBitLength_SetKeyBitLength)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(signature.GetActualKeyBitLength(), 0);

    signature.getServiceData().setKeyLength(99);

    auto keyBitLength = signature.GetActualKeyBitLength();

    ASSERT_EQ(keyBitLength, 99);
}

TEST(SignatureServiceImpl, GetAllowedUsage)
{
    SignatureServiceImpl signature{CtxAlgId::kCtxAlgIdStart};

    auto allowedUsage = signature.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, ara::crypto::kAlgIdDefault);

    signature.getServiceData().setAllowedFlags(ara::crypto::kAllowSignature);

    allowedUsage = signature.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, ara::crypto::kAllowSignature);
}

TEST(SignatureServiceImpl, GetActualKeyCOUID)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    auto couid = signature.GetActualKeyCOUID();

    ASSERT_EQ(couid, CryptoObjectUid{});
}

TEST(SignatureServiceImpl, GetRequiredHashSize_SetHashSize)
{
    SignatureServiceImpl signature{CtxAlgId::kCtxAlgIdStart};

    ASSERT_EQ(signature.GetRequiredHashSize(), 0);

    std::size_t size = 39;

    signature.getServiceData().setRequiredHashSize(size);

    auto hashSize = signature.GetRequiredHashSize();

    ASSERT_EQ(hashSize, size);
}

TEST(SignatureServiceImpl, GetRequiredHashAlgId_SetHashAlgIdSize)
{
    SignatureServiceImpl signature{CtxAlgId::kCtxAlgIdStart};

    ASSERT_EQ(signature.GetRequiredHashAlgId(), 0);

    std::size_t size = 39;

    signature.getServiceData().setRequiredHashAlgId(size);

    auto hashAlgIdSize = signature.GetRequiredHashAlgId();

    ASSERT_EQ(hashAlgIdSize, size);
}

TEST(SignatureServiceImpl, GetSignatureSize_SetSignatureSize)
{
    SignatureServiceImpl signature{CtxAlgId::kCtxAlgIdEnd};

    ASSERT_EQ(signature.getServiceData().getSignatureSize(), 0);

    std::size_t size = 39;

    signature.getServiceData().setSignatureSize(size);

    auto signatureSize = signature.GetSignatureSize();

    ASSERT_EQ(signatureSize, size);
}

TEST(SignatureServiceImpl, IsKeyAvailable_SetKeyAvailable)
{
    SignatureServiceImpl signature{CtxAlgId::CTR_AES_128};

    auto isKeyAvailable = signature.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, false);

    signature.getServiceData().setKeyAvailable(true);

    isKeyAvailable = signature.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, true);
}

TEST(SignatureServiceImpl, OperatorNewDelete)
{
    auto signature = new SignatureServiceImpl{CtxAlgId::CTR_AES_128};
    ASSERT_TRUE(signature);
    delete signature;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
