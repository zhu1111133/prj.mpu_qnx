/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// **<Configuration>**

// C1
const ara::core::InstanceSpecifier kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};
// C2
ara::core::InstanceSpecifier
    keySlotISpec("CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
// C3
#define ALGIDWRAP "KEYWRAP/AES-128"
// C4
#define ALGIDAES "AES-128"
// C5
const std::string kKeyDataFile21 = "import_data/txt/key_to_import.txt";
// C6
ara::core::InstanceSpecifier
    keySlotISpecEmpty("CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot");
// C7
const std::string kKeyDataFile22 = "import_data/txt/signature_to_import.txt";
// C8
const std::vector<std::uint8_t> kMemRegion{
    api::utils::bytes::fromHex("303e81010182080692a701a617d8f7830801ef1bb80d0be0b984010085011086010"
                               "48701018801038901008a01008b102b7e151628aed2a6abf7158809cf4f3c")};

namespace ara
{
namespace crypto
{
namespace qt
{
class CryptoProviderExportAPIs : public testing::Test
{
protected:
    cryp::CryptoProvider::Uptr mProvider;
    CryptoAlgId algIdWrap;
    CryptoAlgId algIdAes;
    keys::KeyStorageProvider::Uptr mKsp;
    keys::KeySlot::Uptr mKeySlot;
    IOInterface::Uptr mIoikeySlot;
    cryp::SymmetricKeyWrapperCtx::Uptr mKeyWrapper;
    cryp::SymmetricKey::Uptrc mSymKey;

    void SetUp() override
    {
        // CTS1
        mProvider = LoadCryptoProvider(kInstanceSpecifier);
        ASSERT_TRUE(mProvider);

        algIdWrap = mProvider->ConvertToAlgId(ALGIDWRAP);
        ASSERT_NE(algIdWrap, kAlgIdUndefined);

        algIdAes = mProvider->ConvertToAlgId(ALGIDAES);
        ASSERT_NE(algIdAes, kAlgIdUndefined);

        // CTS2
        mKsp = LoadKeyStorageProvider();
        ASSERT_TRUE(mKsp);

        // CTS3
        auto loadKeySlotResult = mKsp->LoadKeySlot(keySlotISpec);
        ASSERT_TRUE(loadKeySlotResult) << "Error : " << loadKeySlotResult.Error().Message();
        mKeySlot = std::move(loadKeySlotResult).Value();

        auto ioi = mKeySlot->Open(false, true);
        ASSERT_TRUE(ioi) << "Error : " << ioi.Error().Message();
        mIoikeySlot = std::move(ioi).Value();
        ASSERT_NE(mIoikeySlot, nullptr);

        auto symmKey = mProvider->LoadSymmetricKey(*mIoikeySlot);
        ASSERT_TRUE(symmKey) << symmKey.Error().Message();
        mSymKey = std::move(symmKey).Value();

        // CTS4
        auto wrapper = mProvider->CreateSymmetricKeyWrapperCtx(algIdWrap);
        ASSERT_TRUE(wrapper.HasValue()) << "Error : " << wrapper.Error().Message();
        mKeyWrapper = std::move(wrapper).Value();
    }
};

TEST_F(CryptoProviderExportAPIs, QT_1)
{
    // Step 1
    auto symKeyIncompatible =
        mProvider->GenerateSymmetricKey(algIdAes, kAllowDataEncryption, true, false);
    ASSERT_TRUE(symKeyIncompatible.HasValue())
        << "Error : " << symKeyIncompatible.Error().Message();
    auto& symKeyIncRes = symKeyIncompatible.Value();

    // Step 2
    auto result = mProvider->ExportSecuredObject(*symKeyIncRes, *mKeyWrapper);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject));

    // Step 3
    auto symKeyState = mProvider->GenerateSymmetricKey(algIdAes, kAllowKeyExporting, true, true);
    ASSERT_TRUE(symKeyState.HasValue()) << "Error : " << symKeyState.Error().Message();
    auto& symKeyStateRes = symKeyState.Value();

    // Step 4
    result = mProvider->ExportSecuredObject(*symKeyStateRes, *mKeyWrapper);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompleteArgState)) << result.Error().Message();

    // Step 5
    auto setKeyResult = mKeyWrapper->SetKey(*symKeyStateRes, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << symKeyState.Error().Message();

    // Step 6
    setKeyResult = mKeyWrapper->SetKey(*mSymKey, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 7
    auto container = mProvider->AllocVolatileContainer().Value();
    auto& ioi = container->GetIOInterface();

    // Step 8
    auto data = util::ReadFile(kKeyDataFile21);
    ASSERT_TRUE(data);

    const auto dataBytes = api::utils::bytes::fromHex(*data);

    auto importRes = mProvider->ImportSecuredObject(ioi, dataBytes, *mKeyWrapper, true);
    ASSERT_TRUE(importRes.HasValue()) << "Error : " << importRes.Error().Message();

    // Step 9
    auto symmKeyIoi = mProvider->LoadSymmetricKey(ioi);
    ASSERT_TRUE(symmKeyIoi) << "Error : " << symmKeyIoi.Error().Message();

    auto& symmKeyIoiRes = symmKeyIoi.Value();

    // Step 10
    result = mProvider->ExportSecuredObject(*symmKeyIoiRes, *mKeyWrapper);
    ASSERT_TRUE(result) << "Error : " << result.Error().Message();

    // Step 11
    ASSERT_TRUE(api::utils::bytes::eq(result.Value(), dataBytes));
}

TEST_F(CryptoProviderExportAPIs, DISABLED_QT_2)
{
    // Step 1
    auto result = mProvider->ExportSecuredObject(*mIoikeySlot, *mKeyWrapper);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompleteArgState));

    // Step 2

    auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
    ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

    //  Step 3
    auto res = keySlotEmpty.Value()->Clear();

    ASSERT_TRUE(res) << res.Error().Message();

    // Step 4
    auto ioikeySlotEmpty = keySlotEmpty.Value()->Open(false, true);
    ASSERT_TRUE(ioikeySlotEmpty.HasValue()) << "Error : " << ioikeySlotEmpty.Error().Message();
    ASSERT_NE(ioikeySlotEmpty.Value(), nullptr);

    // Step 5
    result = mProvider->ExportSecuredObject(*ioikeySlotEmpty.Value(), *mKeyWrapper);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kEmptyContainer));

    // Step 6
    auto setKeyResult = mKeyWrapper->SetKey(*mSymKey, CryptoTransform::kEncrypt);
    ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

    // Step 7
    auto data21 = util::ReadFile(kKeyDataFile21);
    ASSERT_TRUE(data21);

    const auto dataBytes21 = api::utils::bytes::fromHex(*data21);

    auto importRes =
        mProvider->ImportSecuredObject(*ioikeySlotEmpty.Value(), dataBytes21, *mKeyWrapper);
    ASSERT_TRUE(importRes.HasValue()) << "Error : " << importRes.Error().Message();

    // Step 8
    result = mProvider->ExportSecuredObject(*ioikeySlotEmpty.Value(), *mKeyWrapper);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kModifiedResource));

    // Step 9
    {
        auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

        auto ioikeySlotEmpty = keySlotEmpty.Value()->Open(false, false);
        ASSERT_TRUE(ioikeySlotEmpty.HasValue()) << "Error : " << ioikeySlotEmpty.Error().Message();
        ASSERT_NE(ioikeySlotEmpty.Value(), nullptr);

        // Step 10
        auto symKey = mProvider->GenerateSymmetricKey(algIdAes, kAllowKeyExporting, true, true);
        ASSERT_TRUE(symKey.HasValue()) << "Error : " << symKey.Error().Message();
        auto& symKeyRes = symKey.Value();

        // Step 11
        auto setKeyResult = mKeyWrapper->SetKey(*symKeyRes, CryptoTransform::kEncrypt);
        ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

        // Step 12
        setKeyResult = mKeyWrapper->SetKey(*mSymKey, CryptoTransform::kEncrypt);
        ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

        // Step 13
        auto result = mProvider->ExportSecuredObject(*ioikeySlotEmpty.Value(), *mKeyWrapper);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    }

    // Step 14
    ASSERT_TRUE(api::utils::bytes::eq(result.Value(), dataBytes21));

    // Step 15
    {
        auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();
        auto res = keySlotEmpty.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }
}

TEST_F(CryptoProviderExportAPIs, QT_3)
{
    // Step 1
    auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
    ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

    //  Step 2
    auto res = keySlotEmpty.Value()->Clear();
    ASSERT_TRUE(res) << res.Error().Message();

    // Step 3
    {
        auto ioikeySlotEmpty = keySlotEmpty.Value()->Open(false, true);
        ASSERT_TRUE(ioikeySlotEmpty.HasValue()) << "Error : " << ioikeySlotEmpty.Error().Message();
        ASSERT_NE(ioikeySlotEmpty.Value(), nullptr);

        // Step 4
        auto result = mProvider->ExportPublicObject(*ioikeySlotEmpty.Value());
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kEmptyContainer));

        // Step 5
        auto setKeyResult = mKeyWrapper->SetKey(*mSymKey, CryptoTransform::kEncrypt);
        ASSERT_TRUE(setKeyResult.HasValue()) << "Error : " << setKeyResult.Error().Message();

        // Step 6
        auto data21 = util::ReadFile(kKeyDataFile21);
        ASSERT_TRUE(data21);

        const auto dataBytes21 = api::utils::bytes::fromHex(*data21);

        auto importRes = mProvider->ImportSecuredObject(*ioikeySlotEmpty.Value(),
                                                        dataBytes21,
                                                        *mKeyWrapper,
                                                        true);
        ASSERT_TRUE(importRes.HasValue()) << "Error : " << importRes.Error().Message();

        // Step 7
        result = mProvider->ExportPublicObject(*ioikeySlotEmpty.Value());
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kModifiedResource));
    }
    {
        auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

        auto ioikeySlotEmpty = keySlotEmpty.Value()->Open(false, true);
        ASSERT_TRUE(ioikeySlotEmpty.HasValue()) << "Error : " << ioikeySlotEmpty.Error().Message();
        ASSERT_NE(ioikeySlotEmpty.Value(), nullptr);

        // Step 9
        auto result = mProvider->ExportPublicObject(*ioikeySlotEmpty.Value());
        ASSERT_FALSE(result);
        ASSERT_TRUE(result.CheckError(CryptoErrc::kUnexpectedValue));

        // Step 10
        auto data22 = util::ReadFile(kKeyDataFile22);
        ASSERT_TRUE(data22);
        const auto dataBytes22 = api::utils::bytes::fromHex(*data22);

        auto importRes = mProvider->ImportSecuredObject(*ioikeySlotEmpty.Value(),
                                                        dataBytes22,
                                                        *mKeyWrapper,
                                                        true);
        ASSERT_TRUE(importRes.HasValue()) << "Error : " << importRes.Error().Message();
    }
    // Step 11
    {
        auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();

        auto ioikeySlotEmpty = keySlotEmpty.Value()->Open(false, true);
        ASSERT_TRUE(ioikeySlotEmpty.HasValue()) << "Error : " << ioikeySlotEmpty.Error().Message();
        ASSERT_NE(ioikeySlotEmpty.Value(), nullptr);

        // Step 12
        auto result = mProvider->ExportPublicObject(*ioikeySlotEmpty.Value());
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();

        // Step 13
        ASSERT_TRUE(api::utils::bytes::eq(result.Value(), kMemRegion));
    }
    {
        auto keySlotEmpty = mKsp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(keySlotEmpty.HasValue()) << "Error : " << keySlotEmpty.Error().Message();
        auto res = keySlotEmpty.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }
}
} // namespace qt
} // namespace crypto
} // namespace ara
