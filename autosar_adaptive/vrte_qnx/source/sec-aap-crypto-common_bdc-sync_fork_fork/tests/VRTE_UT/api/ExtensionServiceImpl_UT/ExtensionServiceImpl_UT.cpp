/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "ExtensionServiceImpl.hpp"
#include "IpcHelper.hpp"
#include "entry_point.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(ExtensionServiceImpl, IsKeyBitLengthSupported_True)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    extensionService.getServiceData().setMaxKeyBitLength(9);
    extensionService.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(extensionService.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(extensionService.GetMinKeyBitLength(), 1);

    std::size_t length = 3;

    auto isSupported = extensionService.IsKeyBitLengthSupported(length);

    ASSERT_TRUE(isSupported);
}

TEST(ExtensionServiceImpl, IsKeyBitLengthSupported_False)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    extensionService.getServiceData().setMaxKeyBitLength(9);
    extensionService.getServiceData().setMinKeyBitLength(1);

    ASSERT_EQ(extensionService.GetMaxKeyBitLength(), 9);
    ASSERT_EQ(extensionService.GetMinKeyBitLength(), 1);

    std::size_t length = 0;

    auto isSupported = extensionService.IsKeyBitLengthSupported(length);

    ASSERT_FALSE(isSupported);
}

TEST(ExtensionServiceImpl, GetMinKeyBitLength_SetMinLength)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    extensionService.getServiceData().setMinKeyBitLength(3);

    auto minKeyBitLength = extensionService.GetMinKeyBitLength();

    ASSERT_EQ(minKeyBitLength, 3);
}

TEST(ExtensionServiceImpl, GetMaxKeyBitLength_SetMaxLength)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    extensionService.getServiceData().setMaxKeyBitLength(99);

    auto maxKeyBitLength = extensionService.GetMaxKeyBitLength();

    ASSERT_EQ(maxKeyBitLength, 99);
}

TEST(ExtensionServiceImpl, GetActualKeyBitLength_SetKeyBitLength)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    extensionService.getServiceData().setKeyLength(99);

    auto keyBitLength = extensionService.GetActualKeyBitLength();

    ASSERT_EQ(keyBitLength, 99);
}

TEST(ExtensionServiceImpl, GetAllowedUsage)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    ASSERT_EQ(extensionService.getServiceData().getAllowedFlags(), ara::crypto::kAlgIdUndefined);

    extensionService.getServiceData().setAllowedFlags(ara::crypto::kAllowDataEncryption);

    auto allowedUsage = extensionService.GetAllowedUsage();

    ASSERT_EQ(allowedUsage, ara::crypto::kAllowDataEncryption);
}

TEST(ExtensionServiceImpl, GetActualKeyCOUID)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    auto couid = extensionService.GetActualKeyCOUID();

    ASSERT_EQ(couid, CryptoObjectUid{});
}

TEST(ExtensionServiceImpl, IsKeyAvailable_SetKeyAvailable)
{
    ExtensionServiceImpl extensionService{CtxAlgId::CTR_AES_128};

    auto isKeyAvailable = extensionService.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, false);

    extensionService.getServiceData().setKeyAvailable(true);

    isKeyAvailable = extensionService.IsKeyAvailable();

    ASSERT_EQ(isKeyAvailable, true);
}

TEST(ExtensionServiceImpl, OperatorNewDelete)
{
    auto srv = new ExtensionServiceImpl{CtxAlgId::CTR_AES_128};
    ASSERT_TRUE(srv);
    delete srv;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
