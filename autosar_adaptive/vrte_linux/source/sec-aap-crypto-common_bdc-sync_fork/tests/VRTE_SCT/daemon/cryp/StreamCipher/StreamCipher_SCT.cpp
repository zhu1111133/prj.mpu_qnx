#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/StreamCipher.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "util/BytesUtil.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace api::utils;

class SctDaemonCrypStreamCipher : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;

    handlers::StreamCipher handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::StreamCipherImpl>(ksp),
    };
};

// C1
static const std::vector<std::uint8_t> kAesKey{
    api::utils::bytes::fromHex("2b7e151628aed2a6abf7158809cf4f3c")};

// C2
static const std::vector<std::uint8_t> kIV{
    api::utils::bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

// C3
static const auto kMsg = bytes::fromHex(
    "f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be"
    "3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e"
    "9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813");

// C4
static const std::uint8_t kZeros[256]{0};

TEST_F(SctDaemonCrypStreamCipher, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypStreamCipher, SCT2_CtrEncrypt)
{
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrKeyEncrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kIV.data(), kIV.size());
    shm.buffType.inOutSz_1 = kIV.size();

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrSetIV});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    shm.buffType.inOutSz_1 = kMsg.size();

    memcpy(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrEncrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

TEST_F(SctDaemonCrypStreamCipher, SCT3_CtrDecrypt_Seed)
{

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrKeyDecrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrSetSeedIV});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    shm.buffType.inOutSz_1 = kMsg.size();

    memcpy(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrDecrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);

    shm.i64_1 = 9;
    shm.flag_1 = true;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrSeek});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypStreamCipher, SCT4_CbcEncrypt)
{
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcKeyEncrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kIV.data(), kIV.size());
    shm.buffType.inOutSz_1 = kIV.size();

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcSetIV});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    shm.buffType.inOutSz_1 = kMsg.size();

    memcpy(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcEncrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

TEST_F(SctDaemonCrypStreamCipher, SCT5_CbcDecrypt_Seed)
{
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcKeyDecrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcSetSeedIV});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    shm.buffType.inOutSz_1 = kMsg.size();

    memcpy(shm.buffType.inOut_1.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcDecrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
