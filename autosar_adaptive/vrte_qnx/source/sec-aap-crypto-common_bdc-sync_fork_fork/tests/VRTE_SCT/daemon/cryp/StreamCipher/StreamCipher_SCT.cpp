#include "AlgId.hpp"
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
    ipc::CryptoDataType mShm;

    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType mContentPropsFromKsp;
};

namespace
{

// C1
const std::vector<std::uint8_t> kAesKey{
    api::utils::bytes::fromHex("2b7e151628aed2a6abf7158809cf4f3c")};

// C2
const std::vector<std::uint8_t> kIV{api::utils::bytes::fromHex("000102030405060708090a0b0c0d0e0f")};

// C3
const auto kMsg = bytes::fromHex(
    "f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be"
    "3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e"
    "9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813");

// C4
const std::uint8_t kZeros[256]{0};

auto CreateHandler(ipc::CryptoDataType* shm, IKeyStorageProvider& ksp, CryptoAlgId algId)
    -> handlers::StreamCipher
{
    return handlers::StreamCipher{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        shm,
        std::make_unique<providers::wolfcrypt_provider::StreamCipherImpl>(ksp, algId),
    };
}

} // namespace

TEST_F(SctDaemonCrypStreamCipher, SCT1_UnsupportedRequest)
{
    auto handler = CreateHandler(&mShm, mKsp, CtxAlgId::CBC_AES_192_PKCS7);
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypStreamCipher, SCT2_CtrEncrypt)
{
    auto handler = CreateHandler(&mShm, mKsp, CtxAlgId::CTR_AES_128);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kIV.data(), kIV.size());
    mShm.buffType.inOutSz_1 = kIV.size();

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Start});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    mShm.buffType.inOutSz_1 = kMsg.size();

    memcpy(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

TEST_F(SctDaemonCrypStreamCipher, SCT3_CtrDecrypt_Seed)
{
    auto handler = CreateHandler(&mShm, mKsp, CtxAlgId::CTR_AES_128);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::StartWithSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    mShm.buffType.inOutSz_1 = kMsg.size();

    memcpy(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);

    mShm.i64_1 = 9;
    mShm.flag_1 = true;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Seek});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypStreamCipher, SCT4_CbcEncrypt)
{
    auto handler = CreateHandler(&mShm, mKsp, CtxAlgId::CBC_AES_128_PKCS7);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kIV.data(), kIV.size());
    mShm.buffType.inOutSz_1 = kIV.size();

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Start});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    mShm.buffType.inOutSz_1 = kMsg.size();

    memcpy(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

TEST_F(SctDaemonCrypStreamCipher, SCT5_CbcDecrypt_Seed)
{
    auto handler = CreateHandler(&mShm, mKsp, CtxAlgId::CBC_AES_128_PKCS7);

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kAesKey.data(), kAesKey.size()};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::StartWithSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    memcpy(mShm.buffType.inOut_1.data(), kMsg.data(), kMsg.size());
    mShm.buffType.inOutSz_1 = kMsg.size();

    memcpy(mShm.buffType.inOut_1.data(), &kZeros, sizeof(kZeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessBlocks});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(mShm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(mShm.buffType.inOut_2.data(), &kZeros, sizeof(kZeros)) != 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
