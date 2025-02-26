/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "BytesUtil.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

namespace
{

// C1
ara::core::InstanceSpecifier kInstanceSpecifier{api::utils::kWolfsslInstanceSpecifier};

// C2
ara::core::InstanceSpecifier
    keySlotInstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot");
// C3
const auto kDataHexC3 = util::ReadFile("import_data/txt/cbc_aes_128.txt");
// C4
const auto kDataHexC4 = util::ReadFile("import_data/txt/sign_rsa_pkcs1.txt");
// C5
const auto kDataHexC5 = util::ReadFile("import_data/txt/verify_rsa_pkcs1.txt");
// C6
const auto kDataHexC6 = util::ReadFile("import_data/txt/secret_seed.txt");
// C7
const std::string kKeyDataFile7 = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key";
// C8
const std::uint8_t kC8 = 0x00;
// C9
const std::uint8_t kC9 = 0x02;

} // namespace

class CryptoProviderLoadObjectAPIs : public ::testing::Test
{
protected:
    cryp::CryptoProvider::Uptr mProvider;
    keys::KeyStorageProvider::Uptr mKsp;
    cryp::SymmetricKeyWrapperCtx::Uptr mCtxVal;

    void SetUp() override
    {
        // CTS1
        mProvider = LoadCryptoProvider(kInstanceSpecifier);
        ASSERT_TRUE(mProvider);

        // CTS2
        mKsp = LoadKeyStorageProvider();
        ASSERT_TRUE(mKsp);
        // CTS3
        auto algId = mProvider->ConvertToAlgId("KEYWRAP/AES-128");
        ASSERT_NE(kAlgIdUndefined, algId);

        auto keyWrapper = mProvider->CreateSymmetricKeyWrapperCtx(algId);
        ASSERT_TRUE(keyWrapper.HasValue());

        auto kek = util::LoadKeyFromInstance<cryp::SymmetricKey>(*mProvider, *mKsp, kKeyDataFile7);
        ASSERT_TRUE(kek.HasValue());

        auto setKeyResult = keyWrapper.Value()->SetKey(*kek.Value(), CryptoTransform::kDecrypt);
        ASSERT_TRUE(setKeyResult.HasValue());
        mCtxVal = std::move(keyWrapper).Value();
    }
};

TEST_F(CryptoProviderLoadObjectAPIs, QT_1)
{
    //[TS1]
    mProvider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(mProvider);

    //[TS2]
    mKsp = LoadKeyStorageProvider();
    ASSERT_TRUE(mKsp);

    //[TS3]
    auto resKeySlot = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlot.HasValue());

    //[TS4]
    auto resIOInterface = resKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterface.HasValue());

    //[TS5]
    auto resTs3 = mProvider->LoadObject(*resIOInterface.Value());
    ASSERT_TRUE(resTs3.CheckError(CryptoErrc::kEmptyContainer));

    //[TS6]
    auto algId = mProvider->ConvertToAlgId("KEYWRAP/AES-128");
    ASSERT_NE(kAlgIdUndefined, algId);

    auto keyWrapper = mProvider->CreateSymmetricKeyWrapperCtx(algId);
    ASSERT_TRUE(keyWrapper.HasValue());

    auto kek = util::LoadKeyFromInstance<cryp::SymmetricKey>(*mProvider, *mKsp, kKeyDataFile7);
    ASSERT_TRUE(kek.HasValue());

    auto setKeyResult = keyWrapper.Value()->SetKey(*kek.Value(), CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyResult.HasValue());
    mCtxVal = std::move(keyWrapper).Value();

    //[TS7]
    ASSERT_TRUE(kDataHexC3);
    const auto c3KeyData = api::utils::bytes::fromHex(*kDataHexC3);

    auto res = mProvider->ImportSecuredObject(*resIOInterface.Value(), c3KeyData, *mCtxVal);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    //[TS8]
    auto resTs5 = mProvider->LoadObject(*resIOInterface.Value());
    ASSERT_FALSE(resTs5.HasValue());
    ASSERT_TRUE(resTs5.CheckError(CryptoErrc::kModifiedResource));

    //[TS9]
    auto resKeySlotTs6 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs6.HasValue());

    auto resIOInterfaceTs6 = resKeySlotTs6.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs6.HasValue());

    //[TS10]
    ASSERT_FALSE(resIOInterfaceTs6.Value()->GetObjectId().IsNil());

    //[TS11]
    auto resTS7 = mProvider->LoadObject(*resIOInterfaceTs6.Value());
    ASSERT_TRUE(resTS7.HasValue());

    //[TS12]
    auto sz = resTS7.Value()->GetPayloadSize();             // 128
    auto objIdType = resTS7.Value()->GetObjectId().mCOType; // kSymmetricKey
    auto objIdMQwordLs =
        resTS7.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordLs; // 139360590778589369
    auto objIdmQwordMs =
        resTS7.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordMs;       // 473624536350710007
    auto objIdVstamp = resTS7.Value()->GetObjectId().mCouid.mVersionStamp; // 0

    auto session = resTS7.Value()->IsSession();       // false
    auto id = resTS7.Value()->GetCryptoPrimitiveId(); // "AES-128"

    ASSERT_EQ(sz, 128 / 8);
    ASSERT_EQ(objIdType, CryptoObjectType::kSymmetricKey);
    ASSERT_EQ(objIdMQwordLs, 139360590778589369);
    ASSERT_EQ(objIdmQwordMs, 473624536350710007);
    ASSERT_EQ(objIdVstamp, 0);
    ASSERT_FALSE(session);
    ASSERT_EQ(id->GetPrimitiveId(), mProvider->ConvertToAlgId("AES-128"));

    //[TS13]
    {
        auto resKeySlotTS9 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
        ASSERT_TRUE(resKeySlotTS9) << resKeySlotTS9.Error().Message();

        auto res = resKeySlotTS9.Value()->Clear();
        ASSERT_TRUE(res) << res.Error().Message();
    }

    //[TS14]
    auto ks = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(ks) << ks.Error().Message();

    auto ioi = ks.Value()->Open(false, false);
    ASSERT_TRUE(ioi) << ioi.Error().Message();

    //[TS15]
    ASSERT_TRUE(ioi.Value()->GetObjectId().IsNil());

    //[TS16]
    // Let the CryptoObject go out of scope
}

TEST_F(CryptoProviderLoadObjectAPIs, QT_2)
{
    //[TS1]
    auto resKeySlot = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlot.HasValue());

    //[TS2]
    auto resIOInterface = resKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterface.HasValue());

    //[TS3]
    auto resErr = mProvider->LoadObject(*resIOInterface.Value());
    ASSERT_TRUE(resErr.CheckError(CryptoErrc::kEmptyContainer));

    //[TS4]
    ASSERT_TRUE(kDataHexC4);
    const auto c4KeyData = api::utils::bytes::fromHex(*kDataHexC4);
    auto res = mProvider->ImportSecuredObject(*resIOInterface.Value(), c4KeyData, *mCtxVal);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    //[TS5]
    {
        auto res = mProvider->LoadSymmetricKey(*resIOInterface.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource));
    }

    //[TS6]
    auto resKeySlotTs6 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs6.HasValue());

    auto resIOInterfaceTs6 = resKeySlotTs6.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs6.HasValue());

    //[TS7]
    {
        auto res = mProvider->LoadSymmetricKey(*resIOInterfaceTs6.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
    }

    //[TS8]
    auto resClearTS8 = resKeySlotTs6.Value()->Clear();
    ASSERT_TRUE(resClearTS8);

    //[TS9]
    auto resIOInterfaceTs9 = resKeySlotTs6.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterfaceTs9.HasValue());

    //[TS10]
    ASSERT_TRUE(kDataHexC3);
    const auto c3KeyData = api::utils::bytes::fromHex(*kDataHexC3);
    auto resTs8 = mProvider->ImportSecuredObject(*resIOInterfaceTs9.Value(), c3KeyData, *mCtxVal);
    ASSERT_TRUE(res.HasValue());

    //[TS11]
    auto resKeySlotTs11 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs11.HasValue());

    auto resIOInterfaceTs11 = resKeySlotTs11.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs11.HasValue());

    //[TS12]
    auto resTs12 = mProvider->LoadSymmetricKey(*resIOInterfaceTs11.Value());
    ASSERT_TRUE(resTs12.HasValue());

    //[TS13]
    // Comments refer to the information of the expected key
    auto sz = resTs12.Value()->GetPayloadSize();             // 128
    auto objIdType = resTs12.Value()->GetObjectId().mCOType; // kSymmetricKey
    auto objIdMQwordLs =
        resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordLs; // 139360590778589369
    auto objIdmQwordMs =
        resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordMs;       // 473624536350710007
    auto objIdVstamp = resTs12.Value()->GetObjectId().mCouid.mVersionStamp; // 0

    auto session = resTs12.Value()->IsSession();       // false
    auto id = resTs12.Value()->GetCryptoPrimitiveId(); // "AES-128"

    ASSERT_EQ(sz, 128 / 8);
    ASSERT_EQ(objIdType, CryptoObjectType::kSymmetricKey);
    ASSERT_EQ(objIdMQwordLs, 139360590778589369);
    ASSERT_EQ(objIdmQwordMs, 473624536350710007);
    ASSERT_EQ(objIdVstamp, 0);
    ASSERT_FALSE(session);
    ASSERT_EQ(id->GetPrimitiveId(), mProvider->ConvertToAlgId("AES-128"));

    //[TS14]
    {
        auto resKeySlotTS14 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
        ASSERT_TRUE(resKeySlotTS14) << resKeySlotTS14.Error().Message();

        auto res = resKeySlotTS14.Value()->Clear();
        ASSERT_TRUE(res);
    }
}

TEST_F(CryptoProviderLoadObjectAPIs, QT_3)
{
    //[TS1]
    auto resKeySlot = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlot.HasValue());

    //[TS2]
    auto resIOInterface = resKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterface.HasValue());

    //[TS3]
    auto resErr = mProvider->LoadPublicKey(*resIOInterface.Value());
    ASSERT_TRUE(resErr.CheckError(CryptoErrc::kEmptyContainer));

    //[TS4]
    ASSERT_TRUE(kDataHexC4);
    const auto c4KeyData = api::utils::bytes::fromHex(*kDataHexC4);
    auto res = mProvider->ImportSecuredObject(*resIOInterface.Value(), c4KeyData, *mCtxVal);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    //[TS5]
    {
        auto res = mProvider->LoadPublicKey(*resIOInterface.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource));
    }

    //[TS6]
    auto resKeySlotTs6 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs6.HasValue());

    auto resIOInterfaceTs6 = resKeySlotTs6.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs6.HasValue());

    //[TS7]
    {
        auto res = mProvider->LoadPublicKey(*resIOInterfaceTs6.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
    }

    //[TS8]
    auto resClearTS8 = resKeySlotTs6.Value()->Clear();
    ASSERT_TRUE(resClearTS8);

    //[TS9]
    auto resIOInterfaceTs9 = resKeySlotTs6.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterfaceTs9.HasValue());

    //[TS10]
    ASSERT_TRUE(kDataHexC5);
    const auto c5KeyData = api::utils::bytes::fromHex(*kDataHexC5);
    auto resTs10 = mProvider->ImportSecuredObject(*resIOInterfaceTs9.Value(), c5KeyData, *mCtxVal);
    ASSERT_TRUE(resTs10.HasValue());

    //[TS11]
    auto resKeySlotTs11 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs11.HasValue());

    auto resIOInterfaceTs11 = resKeySlotTs11.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs11.HasValue());

    //[TS12]
    auto resTs12 = mProvider->LoadPublicKey(*resIOInterfaceTs11.Value());
    ASSERT_TRUE(resTs12.HasValue());

    //[TS13]
    // Comments refer to the information of the expected key

    auto sz = resTs12.Value()->GetPayloadSize();
    auto objIdType = resTs12.Value()->GetObjectId().mCOType;
    auto objIdMQwordLs = resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordLs;
    auto objIdmQwordMs = resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordMs;
    auto objIdVstamp = resTs12.Value()->GetObjectId().mCouid.mVersionStamp;
    auto session = resTs12.Value()->IsSession();
    auto id = resTs12.Value()->GetCryptoPrimitiveId();

    ASSERT_EQ(sz, 270);
    ASSERT_EQ(objIdType, CryptoObjectType::kPublicKey);
    ASSERT_EQ(objIdMQwordLs, 100000);
    ASSERT_EQ(objIdmQwordMs, 123456);
    ASSERT_EQ(objIdVstamp, 0);
    ASSERT_FALSE(session);
    ASSERT_EQ(id->GetPrimitiveId(), mProvider->ConvertToAlgId("RSA-2048"));

    //[TS14]
    auto resKeySlotTS14 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTS14) << resKeySlotTS14.Error().Message();

    auto resTS14 = resKeySlotTS14.Value()->Clear();
    ASSERT_TRUE(resTS14);
}

TEST_F(CryptoProviderLoadObjectAPIs, QT_4)
{
    //[TS1]
    auto resKeySlot = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlot.HasValue());

    //[TS2]
    auto resIOInterface = resKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterface.HasValue());

    //[TS3]
    auto resErr = mProvider->LoadPrivateKey(*resIOInterface.Value());
    ASSERT_TRUE(resErr.CheckError(CryptoErrc::kEmptyContainer));

    //[TS4]
    ASSERT_TRUE(kDataHexC3);
    const auto c3KeyData = api::utils::bytes::fromHex(*kDataHexC3);
    auto res = mProvider->ImportSecuredObject(*resIOInterface.Value(), c3KeyData, *mCtxVal);
    ASSERT_TRUE(res.HasValue()) << res.Error().Message();

    //[TS5]
    {
        auto res = mProvider->LoadPrivateKey(*resIOInterface.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource));
    }

    //[TS6]
    auto resKeySlotTs6 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs6.HasValue());

    auto resIOInterfaceTs6 = resKeySlotTs6.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs6.HasValue());

    //[TS7]
    {
        auto res = mProvider->LoadPrivateKey(*resIOInterfaceTs6.Value());
        ASSERT_FALSE(res.HasValue());
        ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompatibleObject));
    }

    //[TS8]
    auto resClearTS8 = resKeySlotTs6.Value()->Clear();
    ASSERT_TRUE(resClearTS8);

    //[TS9]
    auto resIOInterfaceTs9 = resKeySlotTs6.Value()->Open(false, true);
    ASSERT_TRUE(resIOInterfaceTs9.HasValue());

    //[TS10]
    ASSERT_TRUE(kDataHexC4);
    const auto c4KeyData = api::utils::bytes::fromHex(*kDataHexC4);
    auto resTs10 = mProvider->ImportSecuredObject(*resIOInterfaceTs9.Value(), c4KeyData, *mCtxVal);
    ASSERT_TRUE(resTs10.HasValue());

    //[TS11]
    auto resKeySlotTs11 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTs11.HasValue());

    auto resIOInterfaceTs11 = resKeySlotTs11.Value()->Open(false, false);
    ASSERT_TRUE(resIOInterfaceTs11.HasValue());

    //[TS12]
    auto resTs12 = mProvider->LoadPrivateKey(*resIOInterfaceTs11.Value());
    ASSERT_TRUE(resTs12.HasValue());

    //[TS13]
    auto sz = resTs12.Value()->GetPayloadSize();             // 1192
    auto objIdType = resTs12.Value()->GetObjectId().mCOType; // kPrivateKey
    auto objIdMQwordLs =
        resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordLs; // 1164304795031977700
    auto objIdmQwordMs =
        resTs12.Value()->GetObjectId().mCouid.mGeneratorUid.mQwordMs;       // 6092424011496632000
    auto objIdVstamp = resTs12.Value()->GetObjectId().mCouid.mVersionStamp; // 0
    auto session = resTs12.Value()->IsSession();                            // false
    auto id = resTs12.Value()->GetCryptoPrimitiveId();                      // RSA-2048

    ASSERT_EQ(sz, 1192);
    ASSERT_EQ(objIdType, CryptoObjectType::kPrivateKey);
    ASSERT_EQ(objIdMQwordLs, 1164304795031977700);
    ASSERT_EQ(objIdmQwordMs, 6092424011496632000);
    ASSERT_EQ(objIdVstamp, 0);
    ASSERT_FALSE(session);
    ASSERT_EQ(id->GetPrimitiveId(), mProvider->ConvertToAlgId("RSA-2048"));

    //[TS14]
    auto resKeySlotTS14 = mKsp->LoadKeySlot(keySlotInstanceSpecifier);
    ASSERT_TRUE(resKeySlotTS14) << resKeySlotTS14.Error().Message();

    auto resTS14 = resKeySlotTS14.Value()->Clear();
    ASSERT_TRUE(resTS14);
}

TEST_F(CryptoProviderLoadObjectAPIs, QT_5)
{
    // [TS1]
    auto container = mProvider->AllocVolatileContainer().Value();
    auto& ioi = container->GetIOInterface();

    // [TS2]
    ASSERT_TRUE(kDataHexC4);
    const auto c4KeyData = api::utils::bytes::fromHex(*kDataHexC4);
    auto resTs10 = mProvider->ImportSecuredObject(ioi, c4KeyData, *mCtxVal);
    ASSERT_TRUE(resTs10.HasValue()) << "Error : " << resTs10.Err()->Message();

    // [TS3]
    auto cryptoObj = mProvider->LoadObject(ioi);
    ASSERT_TRUE(cryptoObj.HasValue()) << "Error : " << cryptoObj.Error().Message();

    //[TS4]
    auto cryptoObjPtr = std::move(cryptoObj).Value();
    ASSERT_TRUE(cryptoObjPtr);

    auto privateKey = cryp::CryptoObject::Downcast<cryp::PrivateKey>(std::move(cryptoObjPtr));

    ASSERT_TRUE(privateKey.HasValue()) << "Error : " << privateKey.Error().Message();

    // [TS5]
    auto container2 = mProvider->AllocVolatileContainer().Value();
    auto& ioi2 = container2->GetIOInterface();

    // [TS6]
    auto saveRes = privateKey.Value()->Save(ioi2);
    ASSERT_TRUE(saveRes.HasValue());

    // [TS7]
    ASSERT_EQ(privateKey.Value()->GetAllowedUsage(), ioi2.GetAllowedUsage());
    ASSERT_EQ(privateKey.Value()->GetPayloadSize(), ioi2.GetPayloadSize());
    ASSERT_EQ(privateKey.Value()->IsSession(), ioi2.IsObjectSession());
    ASSERT_EQ(privateKey.Value()->GetCryptoPrimitiveId()->GetPrimitiveId(), ioi2.GetPrimitiveId());
}

TEST_F(CryptoProviderLoadObjectAPIs, QT_6)
{
    // Test Step 1
    ara::crypto::Uuid uid1;
    uid1.mQwordLs = kC8;
    uid1.mQwordMs = kC8;

    // Test Step 2
    ASSERT_TRUE(uid1.IsNil());

    // Test Step 3
    ara::crypto::Uuid uid2;
    uid2.mQwordLs = kC9;
    uid2.mQwordMs = kC9;

    // Test Step 4
    ASSERT_FALSE(uid2.IsNil());

    // Test Step 5
    ASSERT_FALSE((uid1.mQwordLs == uid2.mQwordLs) && (uid1.mQwordMs == uid2.mQwordMs));
    ASSERT_FALSE(uid1 == uid2);

    // Test Step 6
    ASSERT_TRUE((uid1.mQwordLs < uid2.mQwordLs) && (uid1.mQwordMs < uid2.mQwordMs));
    ASSERT_TRUE(uid1 < uid2);

    // Test Step 7
    ASSERT_FALSE((uid1.mQwordLs > uid2.mQwordLs) && (uid1.mQwordMs > uid2.mQwordMs));
    ASSERT_FALSE(uid1 > uid2);

    // Test Step 8
    ASSERT_TRUE((uid1.mQwordLs != uid2.mQwordLs) && (uid1.mQwordMs != uid2.mQwordMs));
    ASSERT_TRUE(uid1 != uid2);

    // Test Step 9
    ASSERT_TRUE((uid1.mQwordLs <= uid2.mQwordLs) && (uid1.mQwordMs <= uid2.mQwordMs));
    ASSERT_TRUE(uid1 <= uid2);

    // Test Step 10
    ASSERT_FALSE((uid1.mQwordLs >= uid2.mQwordLs) && (uid1.mQwordMs >= uid2.mQwordMs));
    ASSERT_FALSE(uid1 >= uid2);
}

} // namespace qt
} // namespace crypto
} // namespace ara
