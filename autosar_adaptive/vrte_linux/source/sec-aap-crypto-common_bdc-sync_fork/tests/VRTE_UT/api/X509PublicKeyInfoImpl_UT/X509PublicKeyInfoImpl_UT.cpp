//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  | | /   \   /  /  /_                  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file       X509PublicKeyInfoImpl_UT.cpp
/// @brief      Unit test for X509PublicKeyInfoImpl_UT.cpp
/// @author     VRTE security team
/// @copyright  2022
///

#include "AlgId.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcHelper.hpp"
#include "KeyImpl.hpp"
#include "MockCryptoProvider.hpp"
#include "MockVolatileTrustedContainer.hpp"
#include "ara/core/optional.h"
#include "cryobj/public_key.h"
#include "x509/CertificateHandler.hpp"
#include "x509/CertificateImpl.hpp"
#include "x509/X509DNImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <memory>
#include <vector>

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
using ::testing::An;
using ::testing::NiceMock;
using ::testing::NotNull;
using ::testing::Pointee;

std::vector<std::uint8_t> rawKey1{
    0x03, 0x82, 0x01, 0x0f, 0x00, 0x30, 0x82, 0x01, 0x0a, 0x02, 0x82, 0x01, 0x01, 0x00, 0x90, 0x58,
    0x9a, 0x47, 0x62, 0x8d, 0xfb, 0x5d, 0xf6, 0xfb, 0xa0, 0x94, 0x8f, 0x7b, 0xe5, 0xaf, 0x7d, 0x39,
    0x73, 0x20, 0x6d, 0xb5, 0x59, 0x0e, 0xcc, 0xc8, 0xc6, 0xc6, 0xb4, 0xaf, 0xe6, 0xf2, 0x67, 0xa3,
    0x0b, 0x34, 0x7a, 0x73, 0xe7, 0xff, 0xa4, 0x98, 0x44, 0x1f, 0xf3, 0x9c, 0x0d, 0x23, 0x2c, 0x5e,
    0xaf, 0x21, 0xe6, 0x45, 0xda, 0x04, 0x6a, 0x96, 0x2b, 0xeb, 0xd2, 0xc0, 0x3f, 0xcf, 0xce, 0x9e,
    0x4e, 0x60, 0x6a, 0x6d, 0x5e, 0x61, 0x8f, 0x72, 0xd8, 0x43, 0xb4, 0x0c, 0x25, 0xad, 0xa7, 0xe4,
    0x18, 0xe4, 0xb8, 0x1a, 0xa2, 0x09, 0xf3, 0xe9, 0x3d, 0x5c, 0x62, 0xac, 0xfa, 0xf4, 0x14, 0x5c,
    0x92, 0xac, 0x3a, 0x4e, 0x3b, 0x46, 0xec, 0xc3, 0xe8, 0xf6, 0x6e, 0xa6, 0xae, 0x2c, 0xd7, 0xac,
    0x5a, 0x2d, 0x5a, 0x98, 0x6d, 0x40, 0xb6, 0xe9, 0x47, 0x18, 0xd3, 0xc1, 0xa9, 0x9e, 0x82, 0xcd,
    0x1c, 0x96, 0x52, 0xfc, 0x49, 0x97, 0xc3, 0x56, 0x59, 0xdd, 0xde, 0x18, 0x66, 0x33, 0x65, 0xa4,
    0x8a, 0x56, 0x14, 0xd1, 0xe7, 0x50, 0x69, 0x9d, 0x88, 0x62, 0x97, 0x50, 0xf5, 0xff, 0xf4, 0x7d,
    0x1f, 0x56, 0x32, 0x00, 0x69, 0x0c, 0x23, 0x9c, 0x60, 0x1b, 0xa6, 0x0c, 0x82, 0xba, 0x65, 0xa0,
    0xcc, 0x8c, 0x0f, 0xa5, 0x7f, 0x84, 0x94, 0x53, 0x94, 0xaf, 0x7c, 0xfb, 0x06, 0x85, 0x67, 0x14,
    0xa8, 0x48, 0x5f, 0x37, 0xbe, 0x56, 0x64, 0x06, 0x49, 0x6c, 0x59, 0xc6, 0xf5, 0x83, 0x50, 0xdf,
    0x74, 0x52, 0x5d, 0x2d, 0x2c, 0x4a, 0x4b, 0x82, 0x4d, 0xce, 0x57, 0x15, 0x01, 0xe1, 0x55, 0x06,
    0xb9, 0xfd, 0x79, 0x38, 0x93, 0xa9, 0x82, 0x8d, 0x71, 0x89, 0xb2, 0x0d, 0x3e, 0x65, 0xad, 0xd7,
    0x85, 0x5d, 0x6b, 0x63, 0x7d, 0xca, 0xb3, 0x4a, 0x96, 0x82, 0x46, 0x64, 0xda, 0x8b, 0x02, 0x03,
    0x01, 0x00, 0x01};

std::vector<std::uint8_t> rawKey2{
    0x03, 0x82, 0x01, 0x0f, 0x00, 0x30, 0x82, 0x01, 0x0a, 0x02, 0x82, 0x01, 0x01, 0x00, 0x90, 0x58,
    0x9a, 0x47, 0x62, 0x8d, 0xfb, 0x5d, 0xf6, 0xfb, 0xa0, 0x94, 0x8f, 0x7b, 0xe5, 0xaf, 0x7d, 0x39,
    0x73, 0x20, 0x6d, 0xb5, 0x59, 0x0e, 0xcc, 0xc8, 0xc6, 0xc6, 0xb4, 0xaf, 0xe6, 0xf2, 0x67, 0xa3,
    0x0b, 0x34, 0x7a, 0x73, 0xe7, 0xff, 0xa4, 0x98, 0x44, 0x1f, 0xf3, 0x9c, 0x0d, 0x23, 0x2c, 0x5e,
    0xaf, 0x21, 0xe6, 0x45, 0xda, 0x04, 0x6a, 0x96, 0x2b, 0xeb, 0xd2, 0xc0, 0x3f, 0xcf, 0xce, 0x9e,
    0x4e, 0x60, 0x6a, 0x6d, 0x5e, 0x61, 0x8f, 0x72, 0xd8, 0x43, 0xb4, 0x0c, 0x25, 0xad, 0xa7, 0xe4,
    0x18, 0xe4, 0xb8, 0x1a, 0xa2, 0x09, 0xf3, 0xe9, 0x3d, 0x5c, 0x62, 0xac, 0xfa, 0xf4, 0x14, 0x5c,
    0x92, 0xac, 0x3a, 0x4e, 0x3b, 0x46, 0xec, 0xc3, 0xe8, 0xf6, 0x6e, 0xa6, 0xae, 0x2c, 0xd7, 0xac,
    0x5a, 0x2d, 0x5a, 0x98, 0x6d, 0x40, 0xb6, 0xe9, 0x47, 0x18, 0xd3, 0xc1, 0xa9, 0x9e, 0x82, 0xcd,
    0x1c, 0x96, 0x52, 0xfc, 0x49, 0x97, 0xc3, 0x56, 0x59, 0xdd, 0xde, 0x18, 0x66, 0x33, 0x65, 0xa4,
    0x8a, 0x56, 0x14, 0xd1, 0xe7, 0x50, 0x69, 0x9d, 0x88, 0x62, 0x97, 0x50, 0xf5, 0xff, 0xf4, 0x7d,
    0x1f, 0x56, 0x32, 0x00, 0x69, 0x0c, 0x23, 0x9c, 0x60, 0x1b, 0xa6, 0x0c, 0x82, 0xba, 0x65, 0xa0,
    0xcc, 0x8c, 0x0f, 0xa5, 0x7f, 0x84, 0x94, 0x53, 0x94, 0xaf, 0x7c, 0xfb, 0x06, 0x85, 0x67, 0x14,
    0xa8, 0x48, 0x5f, 0x37, 0xbe, 0x56, 0x64, 0x06, 0x49, 0x6c, 0x59, 0xc6, 0xf5, 0x83, 0x50, 0xdf,
    0x74, 0x52, 0x5d, 0x2d, 0x2c, 0x4a, 0x4b, 0x82, 0x4d, 0xce, 0x57, 0x15, 0x01, 0xe1, 0x55, 0x06,
    0xb9, 0xfd, 0x79, 0x38, 0x93, 0xa9, 0x82, 0x8d, 0x71, 0x89, 0xb2, 0x0d, 0x3e, 0x65, 0xad, 0xd7,
    0x85, 0x5d, 0x6b, 0x63, 0x7d, 0xca, 0xb3, 0x4a, 0x96, 0x82, 0x46, 0x64, 0xda, 0x8b, 0x02, 0x03,
    0x01, 0x00, 0x01};

static std::unique_ptr<X509PublicKeyInfoImpl::PublicKeyInfoProps>
GetPublicKeyProps(ara::crypto::CryptoAlgId algId,
                  cryp::CryptoPrimitiveId::AlgId hashAlgId,
                  cryp::CryptoPrimitiveId::AlgId signatureAlgId,
                  size_t hashSize,
                  size_t signatureSize,
                  size_t rawKeySize)
{
    std::unique_ptr<X509PublicKeyInfoImpl::PublicKeyInfoProps> publicKeyProps =
        std::make_unique<X509PublicKeyInfoImpl::PublicKeyInfoProps>();
    publicKeyProps->keySlotContentProps.mContentAllowedUsage =
        kAllowSignature | kAllowVerification | kAllowDataDecryption | kAllowDataEncryption |
        kAllowKeyAgreement;
    publicKeyProps->keySlotContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
    // since key is session and cannot be exported, all mObjectUid are 0
    publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordLs = 0ULL;
    publicKeyProps->keySlotContentProps.mObjectUid.mGeneratorUid.mQwordMs = 0ULL;
    publicKeyProps->keySlotContentProps.mObjectUid.mVersionStamp = 0U;

    publicKeyProps->keySlotContentProps.mAlgId = algId;
    publicKeyProps->keySlotContentProps.mObjectSize = rawKeySize;
    publicKeyProps->hashAlgId = hashAlgId;
    publicKeyProps->signatureAlgId = signatureAlgId;
    publicKeyProps->hashSize = hashSize;
    publicKeyProps->signatureSize = signatureSize;
    return std::unique_ptr<X509PublicKeyInfoImpl::PublicKeyInfoProps>{std::move(publicKeyProps)};
}

TEST(X509PublicKeyInfoImpl, constructor)
{
    {
        auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                          CtxAlgId::SHA_256,
                                          CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                          1,
                                          1,
                                          rawKey1.size());

        X509PublicKeyInfoImpl publicKeyInfo(std::move(nullptr), std::move(keyProps), rawKey1);

        auto algIdPtr = publicKeyInfo.GetAlgorithmId();
        ASSERT_EQ(algIdPtr->GetPrimitiveId(), CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048);

        auto hashAlgId = publicKeyInfo.GetRequiredHashAlgId();
        ASSERT_EQ(hashAlgId, CtxAlgId::SHA_256);

        auto hashSize = publicKeyInfo.GetRequiredHashSize();
        ASSERT_EQ(hashSize, 1);

        auto signatureSize = publicKeyInfo.GetSignatureSize();
        ASSERT_EQ(signatureSize, 1);
    }
    {
        auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa3072,
                                          CtxAlgId::SHA_512,
                                          CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
                                          0,
                                          0,
                                          rawKey2.size());

        X509PublicKeyInfoImpl publicKeyInfo(std::move(nullptr), std::move(keyProps), rawKey2);

        auto algIdPtr = publicKeyInfo.GetAlgorithmId();
        ASSERT_EQ(algIdPtr->GetPrimitiveId(), CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072);

        auto hashAlgId = publicKeyInfo.GetRequiredHashAlgId();
        ASSERT_EQ(hashAlgId, CtxAlgId::SHA_512);

        auto hashSize = publicKeyInfo.GetRequiredHashSize();
        ASSERT_EQ(hashSize, 0);

        auto signatureSize = publicKeyInfo.GetSignatureSize();
        ASSERT_EQ(signatureSize, 0);
    }
}

TEST(X509PublicKeyInfoImpl, GettersReturningAraObjects)
{
    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo(std::move(nullptr),
                                        std::move(keyProps),

                                        rawKey1);
}

TEST(X509PublicKeyInfoImpl, GetPublicKey_encodePublicKey_Encode_Failure)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();

    std::vector<uint8_t> badKey{};

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      badKey.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         badKey);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_FALSE(publicKey1.HasValue());
}

TEST(X509PublicKeyInfoImpl, GetPublicKey_AllocVolatileContainer_Failure)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(core::Result<VolatileTrustedContainer::Uptr>::FromError(
            CryptoErrc::kInsufficientResource))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_FALSE(publicKey1.HasValue());
}

TEST(X509PublicKeyInfoImpl, GetPublicKey_ImportPublicObject_Failure)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto result = ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).WillOnce(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(result))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kLogicFault))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_FALSE(publicKey1.HasValue());
}

TEST(X509PublicKeyInfoImpl, GetPublicKey_LoadPublicKey_Failure)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto result = ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).Times(2).WillRepeatedly(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(result))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromValue())));

    EXPECT_CALL(*cryptoProvider, LoadPublicKey)
        .WillOnce(Return(
            ByMove(core::Result<cryp::PublicKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_FALSE(publicKey1.HasValue());
}

TEST(X509PublicKeyInfoImpl, GetPublicKey_LoadPublicKey_Success)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto ioInterfaceRes =
        ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).Times(2).WillRepeatedly(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(ioInterfaceRes))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromValue())));

    auto loadedKeyRes =
        core::Result<cryp::PublicKey::Uptrc>::FromValue(static_cast<cryp::PublicKey*>(nullptr));

    EXPECT_CALL(*cryptoProvider, LoadPublicKey).WillOnce(Return(ByMove(std::move(loadedKeyRes))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_TRUE(publicKey1.HasValue());
}

TEST(X509PublicKeyInfoImpl, IsSameKey_GetPublicKey_Failed)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto ioInterfaceRes =
        ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).Times(3).WillRepeatedly(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(ioInterfaceRes))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromValue())));

    auto loadedKeyRes1 =
        core::Result<cryp::PublicKey::Uptrc>::FromValue(static_cast<cryp::PublicKey*>(nullptr));
    auto loadedKeyRes2 =
        core::Result<cryp::PublicKey::Uptrc>::FromValue(static_cast<cryp::PublicKey*>(nullptr));

    EXPECT_CALL(*cryptoProvider, LoadPublicKey)
        .Times(2)
        .WillOnce(Return(ByMove(std::move(loadedKeyRes1))))
        .WillOnce(Return(
            ByMove(core::Result<cryp::PublicKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider), std::move(keyProps), rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_TRUE(publicKey1.HasValue());
    auto publicKey2 = (publicKey1.Value().get());

    ASSERT_FALSE(publicKeyInfo1.IsSameKey(*publicKey2));
}

TEST(X509PublicKeyInfoImpl, IsSameKey_CreateHashFunctionCtx_Failed)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto ioInterfaceRes =
        ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).Times(3).WillRepeatedly(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(ioInterfaceRes))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromValue())));

    auto loadedKeyRes1 =
        core::Result<cryp::PublicKey::Uptrc>::FromValue(static_cast<cryp::PublicKey*>(nullptr));
    auto loadedKeyRes2 =
        core::Result<cryp::PublicKey::Uptrc>::FromValue(static_cast<cryp::PublicKey*>(nullptr));

    EXPECT_CALL(*cryptoProvider, LoadPublicKey)
        .Times(2)
        .WillOnce(Return(ByMove(std::move(loadedKeyRes1))))
        .WillOnce(Return(ByMove(std::move(loadedKeyRes2))));

    EXPECT_CALL(*cryptoProvider, ConvertToAlgId).WillOnce(Return(CtxAlgId::SHA_256));

    EXPECT_CALL(*cryptoProvider, CreateHashFunctionCtx)
        .WillOnce(Return(ByMove(
            core::Result<cryp::HashFunctionCtx::Uptr>::FromError(CryptoErrc::kUnknownIdentifier))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_TRUE(publicKey1.HasValue());
    auto publicKey2 = (publicKey1.Value().get());

    ASSERT_FALSE(publicKeyInfo1.IsSameKey(*publicKey2));
}

TEST(X509PublicKeyInfoImpl, IsSameKey_Success)
{
    auto cryptoProvider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto trustedContainer = new NiceMock<cryp::ut::MockVolatileTrustedContainer>();

    ipc::ut::IpcHelper ipc{ipc::CtxID::CryptoObject};
    IOInterfaceImpl interface {
        ipc::Connection::Uptr{ipc.mMock}, 0, 0
    };

    auto ioInterfaceRes =
        ara::core::Result<VolatileTrustedContainer::Uptr>::FromValue(trustedContainer);

    // expectations before moving cryptoProvider!
    EXPECT_CALL(*trustedContainer, GetIOInterface).Times(3).WillRepeatedly(ReturnRef(interface));

    EXPECT_CALL(*cryptoProvider, AllocVolatileContainer(An<std::size_t>()))
        .WillOnce(Return(ByMove(std::move(ioInterfaceRes))));

    EXPECT_CALL(*cryptoProvider, ImportPublicObject)
        .WillOnce(Return(ByMove(core::Result<void>::FromValue())));

    ipc::ut::IpcHelper ipc2{ipc::CtxID::IoInterface};
    auto loadedKeyRes1 = core::Result<cryp::PublicKey::Uptrc>::FromValue(
        new cryp::KeyImpl(KeyAlgId::kRsa3072,
                          kAllowDataEncryption,
                          nullptr,
                          "String",
                          ipc::Connection::Uptr{ipc2.mMock}));

    ipc::ut::IpcHelper ipc3{ipc::CtxID::IoInterface};
    auto loadedKeyRes2 = core::Result<cryp::PublicKey::Uptrc>::FromValue(
        new cryp::KeyImpl(KeyAlgId::kRsa3072,
                          kAllowDataEncryption,
                          nullptr,
                          "String",
                          ipc::Connection::Uptr{ipc3.mMock}));

    EXPECT_CALL(*cryptoProvider, LoadPublicKey)
        .Times(2)
        .WillOnce(Return(ByMove(std::move(loadedKeyRes1))))
        .WillOnce(Return(ByMove(std::move(loadedKeyRes2))));

    EXPECT_CALL(*cryptoProvider, ConvertToAlgId).WillOnce(Return(CtxAlgId::SHA_256));

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    ipc::Connection::Uptr hashConn{ipcHash.mMock};

    auto hashCtx = new cryp::HashFunctionCtxImpl{CtxAlgId::SHA_256, nullptr, std::move(hashConn)};

    auto createHashCtxRes = ara::core::Result<cryp::HashFunctionCtx::Uptr>::FromValue(hashCtx);

    EXPECT_CALL(*cryptoProvider, CreateHashFunctionCtx)
        .WillOnce(Return(ByMove(std::move(createHashCtxRes))));

    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());
    X509PublicKeyInfoImpl publicKeyInfo1(std::move(cryptoProvider),
                                         std::move(keyProps),

                                         rawKey1);

    auto publicKey1 = publicKeyInfo1.GetPublicKey();
    ASSERT_TRUE(publicKey1.HasValue());

    // generate a dummy key and compare
    ipc::ut::IpcHelper ipcPubKey2{ipc::CtxID::IoInterface};
    cryp::KeyImpl publicKey2(KeyAlgId::kRsa3072,
                             kAllowDataEncryption,
                             nullptr,
                             "String",
                             ipc::Connection::Uptr{ipcPubKey2.mMock});
    ASSERT_FALSE(publicKeyInfo1.IsSameKey(publicKey2));
}

TEST(X509PublicKeyInfoImpl, notImplementedApisOnlyCoverage)
{
    auto keyProps = GetPublicKeyProps(KeyAlgId::kRsa2048,
                                      CtxAlgId::SHA_256,
                                      CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                      1,
                                      1,
                                      rawKey1.size());

    X509PublicKeyInfoImpl publicKeyInfo(std::move(nullptr),
                                        std::move(keyProps),

                                        rawKey1);

    auto exportRes = publicKeyInfo.ExportPublicly(Serializable::kFormatDerEncoded);
    ASSERT_FALSE(exportRes.HasValue());
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
