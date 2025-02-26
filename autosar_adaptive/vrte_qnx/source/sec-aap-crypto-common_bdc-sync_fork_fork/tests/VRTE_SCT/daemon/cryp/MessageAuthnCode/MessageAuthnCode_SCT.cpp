#include "MockKeyStorageProvider.hpp"
#include "handlers/Mac.hpp"
#include "providers/wolfcrypt_provider/MacImpl.hpp"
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

class SctDaemonCrypMac : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;
};

static const std::vector<std::uint8_t> kKey{
    api::utils::bytes::fromHex("2b7e151628aed2a6abf7158809cf4f3c")};

const std::vector<std::uint8_t> kPlainText{api::utils::bytes::fromHex(
    "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52"
    "eff69f2445df4f9b17ad2b417be66c3710")};

static const std::vector<std::uint8_t> kZeros{api::utils::bytes::fromHex(
    "000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
    "00000000000000000000000000000000000000000000")};

const std::vector<std::uint8_t> kExpectedMac{
    api::utils::bytes::fromHex("51f0bebf7e3b9d92fc49741779363cfe")};

static const std::vector<std::uint8_t> kIv{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};

TEST_F(SctDaemonCrypMac, SCT1_UnsupportedRequest)
{
    handlers::Mac handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::MacImpl>(ksp, CtxAlgId::CMAC_AES_128),
    };

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypMac, SCT2_MacGenerate_Gmac)
{
    handlers::Mac handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::MacImpl>(ksp, CtxAlgId::GMAC_AES_128),
    };

    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kMacGenerate);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kIv.data(), kIv.size());
    shm.buffType.inOutSz_1 = kIv.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Start});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kPlainText.data(), kPlainText.size());
    shm.buffType.inOutSz_1 = kPlainText.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Update});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::FinishWithSignature});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size());
    shm.buffType.inOutSz_2 = kZeros.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size()) != 0);
}

TEST_F(SctDaemonCrypMac, SCT3_MacGenerate_Cmac)
{
    handlers::Mac handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::MacImpl>(ksp, CtxAlgId::CMAC_AES_128),
    };

    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kMacGenerate);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_1.data(), kPlainText.data(), kPlainText.size());
    shm.buffType.inOutSz_1 = kPlainText.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Update});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Finish});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size());
    shm.buffType.inOutSz_2 = kZeros.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size()) != 0);

    memcpy(shm.buffType.inOut_1.data(), kExpectedMac.data(), kExpectedMac.size());
    shm.buffType.inOutSz_1 = kExpectedMac.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Compare});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
    ASSERT_TRUE(shm.flag_1);
}

TEST_F(SctDaemonCrypMac, SCT4_MacGenerate_Gmac_Seed)
{
    handlers::Mac handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::MacImpl>(ksp, CtxAlgId::GMAC_AES_128),
    };

    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kMacGenerate);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
            }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    shm.KeyHandleId = 1;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::StartWithSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::UpdateWithRestrictedObj});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::FinishWithSignature});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    memcpy(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size());
    shm.buffType.inOutSz_2 = kZeros.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kZeros.data(), kZeros.size()) != 0);
}

} // namespace test

} // namespace daemon
} // namespace crypto
} // namespace ara
// namespace ara
