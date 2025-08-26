/// @copyright 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/entry_point.h"

#include "AlgId.hpp"

#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
ara::core::InstanceSpecifier
    C1_PrivKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");

ara::crypto::keys::KeySlotPrototypeProps C2_PrivKeySlot_PrototypeProps{
    KeySlotType::kApplication,
    kAlgIdAny,
    100U,
    CryptoObjectType::kPrivateKey,
    false,
    false,
    100,
    false,
    kAllowSignature};

ara::crypto::keys::KeySlotContentProps C3_PrivKeySlot_ContentProps{{{1U, 2U}, 0U},
                                                                   KeyAlgId::kEd25519,
                                                                   64U,
                                                                   kAllowSignature,
                                                                   CryptoObjectType::kPrivateKey};

ara::core::InstanceSpecifier
    C4_CryptoProvider("CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");

ara::core::String C5_PrivateKey_OperationAlgId("EDDSA/ED25519");

core::Vector<std::uint8_t> C6_PrivateKey_MessageToSign{0xaf, 0x82};

core::Vector<std::uint8_t> C7_PrivateKey_ExpectedSignature{
    0x62, 0x91, 0xd6, 0x57, 0xde, 0xec, 0x24, 0x02, 0x48, 0x27, 0xe6, 0x9c, 0x3a, 0xbe, 0x01, 0xa3,
    0x0c, 0xe5, 0x48, 0xa2, 0x84, 0x74, 0x3a, 0x44, 0x5e, 0x36, 0x80, 0xd7, 0xdb, 0x5a, 0xc3, 0xac,
    0x18, 0xff, 0x9b, 0x53, 0x8d, 0x16, 0xf2, 0x90, 0xae, 0x67, 0xf7, 0x60, 0x98, 0x4d, 0xc6, 0x59,
    0x4a, 0x7c, 0x15, 0xe9, 0x71, 0x6e, 0xd2, 0x8d, 0xc0, 0x27, 0xbe, 0xce, 0xea, 0x1e, 0xc4, 0x0a};

ara::core::InstanceSpecifier
    C8_PubKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_publicKey2");

ara::crypto::keys::KeySlotPrototypeProps C9_PubKeySlot_PrototypeProps{KeySlotType::kApplication,
                                                                      kAlgIdAny,
                                                                      100U,
                                                                      CryptoObjectType::kPublicKey,
                                                                      false,
                                                                      false,
                                                                      100,
                                                                      true,
                                                                      kAllowVerification};

ara::crypto::keys::KeySlotContentProps C10_PubKeySlot_ContentProps{{{1U, 2U}, 0U},
                                                                   KeyAlgId::kEd25519,
                                                                   32U,
                                                                   kAllowVerification,
                                                                   CryptoObjectType::kPublicKey};

ara::core::InstanceSpecifier
    C11_SymKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey");

ara::crypto::keys::KeySlotPrototypeProps C12_SymKeySlot_PrototypeProps{
    KeySlotType::kApplication,
    KeyAlgId::kAes128,
    256U,
    CryptoObjectType::kSymmetricKey,
    false,
    false,
    10,
    false,
    kAllowVerification | kAllowSignature};

ara::crypto::keys::KeySlotContentProps C13_SymKeySlot_ContentProps{{{1U, 2U}, 0U},
                                                                   KeyAlgId::kAes128,
                                                                   16U,
                                                                   kAllowVerification |
                                                                       kAllowSignature,
                                                                   CryptoObjectType::kSymmetricKey};

ara::core::String C14_CmacAes_AlgId{"CMAC/AES-128"};

const std::vector<std::uint8_t> C15_CmacAes_Message{0x6b,
                                                    0xc1,
                                                    0xbe,
                                                    0xe2,
                                                    0x2e,
                                                    0x40,
                                                    0x9f,
                                                    0x96,
                                                    0xe9,
                                                    0x3d,
                                                    0x7e,
                                                    0x11,
                                                    0x73,
                                                    0x93,
                                                    0x17,
                                                    0x2a};

const std::vector<std::uint8_t> C16_CmacAes_ExpectedTag{0x07,
                                                        0x0a,
                                                        0x16,
                                                        0xb4,
                                                        0x6b,
                                                        0x4d,
                                                        0x41,
                                                        0x44,
                                                        0xf7,
                                                        0x9b,
                                                        0xdd,
                                                        0x9d,
                                                        0xd0,
                                                        0x4a,
                                                        0x28,
                                                        0x7c};

ara::core::InstanceSpecifier
    C17_UnknownKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_UnknownInstanceSpecifier");

ara::core::InstanceSpecifier
    C18_MachineKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_MachineKey");

ara::crypto::keys::KeySlotPrototypeProps C19_MachineKeySlot_PrototypeProps{
    KeySlotType::kMachine,
    KeyAlgId::kAes128,
    100U,
    CryptoObjectType::kSymmetricKey,
    false,
    false,
    1,
    true,
    kAllowVerification | kAllowSignature};

ara::core::InstanceSpecifier C20_EmptyKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile");

ara::core::InstanceSpecifier C21_BrokenKeySlot("CryptoQTExecutable/RSCP_CryptoQTUser/RP_NoKeyVal");

ara::core::InstanceSpecifier
    C22_KeySlotToModify("CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");

// value ImportFormat ::= {
// metadataVersionNumber 0,
// mObjectUidQwordMs 124,
// mObjectUidQwordLs  344,
// mObjectUidVersionStamp 564,
// mObjectSize 16,
// mObjectType kSymmetricKey,
// mAlgId 1,
// mContentAllowedUsage 4,
// mObjectEncoding raw,
// mSessionFlag FALSE,
// mObject '2b7e151628aed2a6abf7158809cf4f3c'
// }
const std::vector<std::uint8_t> C23_ImportData{
    0x30, 0x32, 0x81, 0x01, 0x00, 0x82, 0x01, 0x7c, 0x83, 0x02, 0x01, 0x58, 0x84,
    0x02, 0x02, 0x34, 0x85, 0x01, 0x10, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88,
    0x01, 0x04, 0x89, 0x01, 0x00, 0x8a, 0x01, 0x00, 0x8b, 0x10, 0x2b, 0x7e, 0x15,
    0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

const std::vector<std::uint8_t> C24_CmacAes_Message{0x6b,
                                                    0xc1,
                                                    0xbe,
                                                    0xe2,
                                                    0x2e,
                                                    0x40,
                                                    0x9f,
                                                    0x96,
                                                    0xe9,
                                                    0x3d,
                                                    0x7e,
                                                    0x11,
                                                    0x73,
                                                    0x93,
                                                    0x17,
                                                    0x2a};

const std::vector<std::uint8_t> C25_CmacAes_ExpectedTag{0x07,
                                                        0x0a,
                                                        0x16,
                                                        0xb4,
                                                        0x6b,
                                                        0x4d,
                                                        0x41,
                                                        0x44,
                                                        0xf7,
                                                        0x9b,
                                                        0xdd,
                                                        0x9d,
                                                        0xd0,
                                                        0x4a,
                                                        0x28,
                                                        0x7c};

ara::core::InstanceSpecifier
    C26_OneTimeUpdateable("CryptoQTExecutable/RSCP_CryptoQTUser/RP_OneTimeUpdatable");

// value ImportFormat ::= {
// metadataVersionNumber 1,
// mObjectUidQwordMs 124,
// mObjectUidQwordLs  344,
// mObjectUidVersionStamp 564,
// mObjectSize 0,
// mObjectType kSymmetricKey,
// mAlgId 1,
// mContentAllowedUsage 4,
// mObjectEncoding raw,
// mSessionFlag FALSE,
// mObject '2b7e151628aed2a6abf7158809cf4f3c'
// }
const std::vector<std::uint8_t> C27_ImportData_metaDataVersion1{
    0x30, 0x32, 0x81, 0x01, 0x01, 0x82, 0x01, 0x7c, 0x83, 0x02, 0x01, 0x58, 0x84,
    0x02, 0x02, 0x34, 0x85, 0x01, 0x00, 0x86, 0x01, 0x01, 0x87, 0x01, 0x01, 0x88,
    0x01, 0x04, 0x89, 0x01, 0x00, 0x8a, 0x01, 0x00, 0x8b, 0x10, 0x2b, 0x7e, 0x15,
    0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

TEST(QT_Flatcfg_KeyStore, QT1_LoadKeySlot_Success_PrivateKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    ASSERT_NE(nullptr, keyStr);

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C1_PrivKeySlot);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    auto protoPropsResult = keySlot->GetPrototypedProps();
    ASSERT_TRUE(protoPropsResult);
    auto protoProps = protoPropsResult.Value();
    EXPECT_EQ(C2_PrivKeySlot_PrototypeProps, protoProps);

    // [TS3]
    auto contentPropsResult = keySlot->GetContentProps();
    ASSERT_TRUE(contentPropsResult);
    auto contentProps = contentPropsResult.Value();
    EXPECT_EQ(C3_PrivKeySlot_ContentProps, contentProps);

    // [TS4]
    auto cryptoProvider = LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    auto algIdCtx = cryptoProvider->ConvertToAlgId(C5_PrivateKey_OperationAlgId);
    auto signerCtxResult = cryptoProvider->CreateSignerPrivateCtx(algIdCtx);
    ASSERT_TRUE(signerCtxResult);
    auto signerCtx = std::move(signerCtxResult).Value();

    auto ioiResult = keySlot->Open(false, false);
    ASSERT_TRUE(ioiResult);
    auto ioi = std::move(ioiResult).Value();

    auto keyResult = cryptoProvider->LoadPrivateKey(*ioi);
    ASSERT_TRUE(keyResult);
    auto key = std::move(keyResult).Value();

    ASSERT_TRUE(signerCtx->SetKey(*key));

    auto signatureResult = signerCtx->Sign(C6_PrivateKey_MessageToSign);
    ASSERT_TRUE(signatureResult);
    auto signature = std::move(signatureResult).Value();

    core::Vector<core::Byte> expectedSignatureBytes{C7_PrivateKey_ExpectedSignature.begin(),
                                                    C7_PrivateKey_ExpectedSignature.end()};
    EXPECT_EQ(expectedSignatureBytes, signature);
}

TEST(QT_Flatcfg_KeyStore, QT2_LoadKeySlot_Success_PublicKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C8_PubKeySlot);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    auto protoPropsResult = keySlot->GetPrototypedProps();
    ASSERT_TRUE(protoPropsResult);
    auto protoProps = protoPropsResult.Value();
    EXPECT_EQ(C9_PubKeySlot_PrototypeProps, protoProps);

    // [TS3]
    auto contentPropsResult = keySlot->GetContentProps();
    ASSERT_TRUE(contentPropsResult);
    auto contentProps = contentPropsResult.Value();
    EXPECT_EQ(C10_PubKeySlot_ContentProps, contentProps);

    // [TS4]
    auto cryptoProvider = LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    auto algIdCtx = cryptoProvider->ConvertToAlgId(C5_PrivateKey_OperationAlgId);
    auto verifierCtxResult = cryptoProvider->CreateVerifierPublicCtx(algIdCtx);
    ASSERT_TRUE(verifierCtxResult);
    auto verifierCtx = std::move(verifierCtxResult).Value();

    auto ioiResult = keySlot->Open(false, false);
    ASSERT_TRUE(ioiResult);
    auto ioi = std::move(ioiResult).Value();

    auto keyResult = cryptoProvider->LoadPublicKey(*ioi);
    ASSERT_TRUE(keyResult);
    auto key = std::move(keyResult).Value();

    ASSERT_TRUE(verifierCtx->SetKey(*key));

    auto signatureResult =
        verifierCtx->Verify(C6_PrivateKey_MessageToSign, C7_PrivateKey_ExpectedSignature);
    ASSERT_TRUE(signatureResult);
    EXPECT_TRUE(signatureResult.Value());
}

TEST(QT_Flatcfg_KeyStore, QT3_LoadKeySlot_Success_SymmetricKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C11_SymKeySlot);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    auto protoPropsResult = keySlot->GetPrototypedProps();
    ASSERT_TRUE(protoPropsResult);
    auto protoProps = protoPropsResult.Value();
    EXPECT_EQ(C12_SymKeySlot_PrototypeProps, protoProps);

    // [TS3]
    auto contentPropsResult = keySlot->GetContentProps();
    ASSERT_TRUE(contentPropsResult);
    auto contentProps = contentPropsResult.Value();
    EXPECT_EQ(C13_SymKeySlot_ContentProps, contentProps);

    // [TS4]
    auto cryptoProvider = LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    auto algIdCtx = cryptoProvider->ConvertToAlgId(C14_CmacAes_AlgId);
    auto symCtxResult = cryptoProvider->CreateMessageAuthCodeCtx(algIdCtx);
    ASSERT_TRUE(symCtxResult);
    auto symCtx = std::move(symCtxResult).Value();

    auto ioiResult = keySlot->Open(false, false);
    ASSERT_TRUE(ioiResult);
    auto ioi = std::move(ioiResult).Value();

    auto keyResult = cryptoProvider->LoadSymmetricKey(*ioi);
    ASSERT_TRUE(keyResult);
    auto key = std::move(keyResult).Value();

    ASSERT_TRUE(symCtx->SetKey(*key));

    ASSERT_TRUE(symCtx->Start());
    ASSERT_TRUE(symCtx->Update(C15_CmacAes_Message));
    ASSERT_TRUE(symCtx->Finish());
    auto computedCmacResult = symCtx->GetDigest();
    ASSERT_TRUE(computedCmacResult);
    auto computedCmac = std::move(computedCmacResult).Value();

    core::Vector<core::Byte> expectedCmac{C16_CmacAes_ExpectedTag.begin(),
                                          C16_CmacAes_ExpectedTag.end()};
    EXPECT_EQ(expectedCmac, computedCmac);
}

TEST(QT_Flatcfg_KeyStore, QT4_LoadKeySlot_UnknownInstanceSpecifier)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C17_UnknownKeySlot);
    ASSERT_FALSE(keySlotResult);
    EXPECT_EQ(CryptoErrc::kUnreservedResource, keySlotResult.Error());
}

TEST(QT_Flatcfg_KeyStore, QT5_LoadKeySlot_MachineKey)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();
    ASSERT_NE(nullptr, keyStr);

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C18_MachineKeySlot);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    auto protoPropsResult = keySlot->GetPrototypedProps();
    ASSERT_TRUE(protoPropsResult);
    auto protoProps = protoPropsResult.Value();
    EXPECT_EQ(C19_MachineKeySlot_PrototypeProps, protoProps);
}

TEST(QT_Flatcfg_KeyStore, QT6_LoadKeySlot_KeySlotEmpty)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // [TS1]
    auto keySlotResult = keyStr->LoadKeySlot(C20_EmptyKeySlot);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    EXPECT_TRUE(keySlot->IsEmpty());
}

TEST(QT_Flatcfg_KeyStore, QT7_LoadKeySlot_BrokenKeyFile)
{
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    auto NoKeyValSlot = keyStr->LoadKeySlot(C21_BrokenKeySlot);
    ASSERT_FALSE(NoKeyValSlot.HasValue());
}

// TODO: Here we actually have a problem in the code
// The issue is visible via the GetContentProps and IsEmpty on the KeySlot
// We have here multiple problems:
// 1. KeySlot::Clear does not clear the Cached ContentProps -> Easy to fix -> Just delete it during
// the Clear call
// 2. KeySlot::SaveCopy does not update the Cached ContentProps -> Propably also easy to fix -> Just
// update it during the SaveCopy call
// 3. When adressing a KeySlot via an IOInterface e.g. via CryptoProvider::ImportPublicObject, the
//    contentProps of the KeySlot are not updated
//    -> This is harder to fix, since here we would need a link from the IOI (lib side) to the
//    keySlot (lib-side) and then update the contentProps in the KeySlot
// -> Implementation effort & Propably some issues with lifetime handling between both objects (IOI
// can exist after the KeySlot object was closed)
// - Alternatively, we could simply not cache the ContentProps on the KeySlot, and always querry it
// on-demand from the backend
// - KeySlot::Open AR defines it may return kModifiedResource (KeySlot has been modified after
// KeySlot has been opened).
//   The check is implemented in the backend For KeySlot::GetContentProps this error is not defined
//   by AR. From first glance this assymtry looks a bit off. But not sure.
TEST(QT_Flatcfg_KeyStore, QT8_KeySlotClear)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();

    // [TS1]
    auto targetKeySlotResult = ksp->LoadKeySlot(C22_KeySlotToModify);
    ASSERT_TRUE(targetKeySlotResult);
    auto targetKeySlot = std::move(targetKeySlotResult).Value();

    // [TS2]
    ASSERT_TRUE(targetKeySlot->Clear().HasValue());

    // [TS3] Diasbled (see Limitations)
    // EXPECT_TRUE(targetKeySlot->IsEmpty());

    // [TS4]
    // TODO: Workaround due to bug in current impl
    targetKeySlotResult = ksp->LoadKeySlot(C22_KeySlotToModify);
    ASSERT_TRUE(targetKeySlotResult);
    auto targetKeySlot2 = std::move(targetKeySlotResult).Value();
    EXPECT_TRUE(targetKeySlot2->IsEmpty());
}

TEST(QT_Flatcfg_KeyStore, QT9_SaveCopy)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    {
        // [TS1]
        auto keySlotResult = ksp->LoadKeySlot(C22_KeySlotToModify);
        ASSERT_TRUE(keySlotResult);
        auto keySlot = std::move(keySlotResult).Value();

        // [TS2]
        ASSERT_TRUE(keySlot->Clear().HasValue());

        // [TS3]
        auto ioiResult = keySlot->Open(false, true);
        ASSERT_TRUE(ioiResult);
        auto ioi = std::move(ioiResult).Value();

        // [TS4]
        ara::crypto::ReadOnlyMemRegion inData{C23_ImportData.data(), C23_ImportData.size()};
        auto importResult =
            cryptoProvider->ImportPublicObject(*ioi,
                                               inData,
                                               ara::crypto::CryptoObjectType::kSymmetricKey);
        ASSERT_TRUE(importResult);
    }
    {
        // [TS5]
        auto keySlotResult = ksp->LoadKeySlot(C22_KeySlotToModify);
        ASSERT_TRUE(keySlotResult);
        auto keySlot = std::move(keySlotResult).Value();

        // [TS6]
        auto ioiResult = keySlot->Open(false, false);
        ASSERT_TRUE(ioiResult);
        auto ioi = std::move(ioiResult).Value();

        auto algIdCtx = cryptoProvider->ConvertToAlgId(C14_CmacAes_AlgId);
        auto symCtxResult = cryptoProvider->CreateMessageAuthCodeCtx(algIdCtx);
        ASSERT_TRUE(symCtxResult);
        auto symCtx = std::move(symCtxResult).Value();

        auto keyResult = cryptoProvider->LoadSymmetricKey(*ioi);
        ASSERT_TRUE(keyResult);
        auto key = std::move(keyResult).Value();

        ASSERT_TRUE(symCtx->SetKey(*key));

        ASSERT_TRUE(symCtx->Start());
        ASSERT_TRUE(symCtx->Update(C24_CmacAes_Message));
        ASSERT_TRUE(symCtx->Finish());
        auto computedCmacResult = symCtx->GetDigest();
        ASSERT_TRUE(computedCmacResult);
        auto computedCmac = std::move(computedCmacResult).Value();

        core::Vector<core::Byte> expectedCmac{C25_CmacAes_ExpectedTag.begin(),
                                              C25_CmacAes_ExpectedTag.end()};
        EXPECT_EQ(expectedCmac, computedCmac);
    }
}

TEST(QT_Flatcfg_KeyStore, QT10_LimitedNumberOfUpdates)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    // [TS1]
    auto keySlotResult = ksp->LoadKeySlot(C26_OneTimeUpdateable);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    auto ioiResult = keySlot->Open(false, true);
    ASSERT_TRUE(ioiResult);
    auto ioi = std::move(ioiResult).Value();

    // [TS3]
    ara::crypto::ReadOnlyMemRegion inData{C23_ImportData.data(), C23_ImportData.size()};
    auto importResult =
        cryptoProvider->ImportPublicObject(*ioi,
                                           inData,
                                           ara::crypto::CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importResult);

    // [TS4]
    importResult = cryptoProvider->ImportPublicObject(*ioi,
                                                      inData,
                                                      ara::crypto::CryptoObjectType::kSymmetricKey);
    ASSERT_FALSE(importResult);
    ASSERT_EQ(CryptoErrc::kContentRestrictions, importResult.Error());
}

TEST(QT_Flatcfg_KeyStore, QT11_ImportPublicObject_metaDataVersion1)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(C4_CryptoProvider);
    ASSERT_NE(nullptr, cryptoProvider);

    // [TS1]
    auto keySlotResult = ksp->LoadKeySlot(C22_KeySlotToModify);
    ASSERT_TRUE(keySlotResult);
    auto keySlot = std::move(keySlotResult).Value();

    // [TS2]
    ASSERT_TRUE(keySlot->Clear().HasValue());

    // [TS3]
    auto ioiResult = keySlot->Open(false, true);
    ASSERT_TRUE(ioiResult);
    auto ioi = std::move(ioiResult).Value();

    // [TS4]
    ara::crypto::ReadOnlyMemRegion inData{C27_ImportData_metaDataVersion1.data(),
                                          C27_ImportData_metaDataVersion1.size()};
    auto importResult =
        cryptoProvider->ImportPublicObject(*ioi,
                                           inData,
                                           ara::crypto::CryptoObjectType::kSymmetricKey);
    ASSERT_TRUE(importResult);
}

} // namespace qt
} // namespace crypto
} // namespace ara
