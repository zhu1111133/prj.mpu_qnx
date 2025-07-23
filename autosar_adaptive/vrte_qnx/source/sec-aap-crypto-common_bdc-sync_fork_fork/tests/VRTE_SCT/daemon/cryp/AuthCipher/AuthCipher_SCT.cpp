#include "MockKeyStorageProvider.hpp"
#include "handlers/AuthCipher.hpp"
#include "providers/wolfcrypt_provider/AuthCipherImpl.hpp"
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

class SctDaemonCrypAuthCipher : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    ara::crypto::CryptoAlgId algId;

    handlers::AuthCipher handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::AuthCipherImpl>(ksp, algId),
    };
};

static const std::vector<std::uint8_t> kKey{
    api::utils::bytes::fromHex("feffe9928665731c6d6a8f9467308308")};

static const std::vector<std::uint8_t> kTag{
    api::utils::bytes::fromHex("64c0232904af398a5b67c10b53a5024d")};

static const std::vector<std::uint8_t> kPlainText{
    api::utils::bytes::fromHex("d9313225f88406e5a55909c5aff5269a86a7a9531534f7da2e4c303d8a318a721"
                               "c3c0c95956809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255")};

static const std::vector<std::uint8_t> kCipherText{api::utils::bytes::fromHex(
    "42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f"
    "6a5aac84aa051ba30b396a0aac973d58e091473f5985")};

static const std::vector<std::uint8_t> kIv{api::utils::bytes::fromHex("cafebabefacedbaddecaf888")};

TEST_F(SctDaemonCrypAuthCipher, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypAuthCipher, SCT2_AuthenticatedDataEncryption)
{
    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kEncrypt);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kIv.data(), kIv.size());
    shm.buffType.inOutSz_1 = kIv.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Start});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const std::vector<std::uint8_t> associatedData{api::utils::bytes::fromHex(
        "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b"
        "1cd7f598ece23881b00e3ed030688")};

    memcpy(shm.buffType.inOut_1.data(), associatedData.data(), associatedData.size());
    shm.buffType.inOutSz_1 = associatedData.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Update});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const std::vector<std::uint8_t> associatedKeyData{
        api::utils::bytes::fromHex("7b0c785e27e8ad3f8223207104725dd4")};

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([&associatedKeyData](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{associatedKeyData.data(),
                                                               associatedKeyData.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::UpdateWithRestrictedObj});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kPlainText.data(), kPlainText.size());
    shm.buffType.inOutSz_1 = kPlainText.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Encrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kCipherText.data(), kCipherText.size()) == 0);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kTag.data(), kTag.size()) == 0);

    memcpy(shm.buffType.inOut_1.data(), kTag.data(), kTag.size());
    shm.buffType.inOutSz_1 = kTag.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Compare});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
    ASSERT_TRUE(shm.flag_1);
}

TEST_F(SctDaemonCrypAuthCipher, SCT3_AuthenticatedDataDecryption)
{
    shm.offset = static_cast<decltype(shm.offset)>(CryptoTransform::kDecrypt);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kIv.data(), kIv.size());
    shm.buffType.inOutSz_1 = kIv.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Start});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const std::vector<std::uint8_t> kAssociatedData{api::utils::bytes::fromHex(
        "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b"
        "1cd7f598ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4")};

    memcpy(shm.buffType.inOut_1.data(), kAssociatedData.data(), kAssociatedData.size());
    shm.buffType.inOutSz_1 = kAssociatedData.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Update});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kCipherText.data(), kCipherText.size());
    shm.buffType.inOutSz_1 = kCipherText.size();

    memcpy(shm.buffType.inOut_2.data(), kTag.data(), kTag.size());
    shm.buffType.inOutSz_2 = kTag.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Decrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), kPlainText.data(), kPlainText.size()) == 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
