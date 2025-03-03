#include "AlgId.hpp"
#include "MockKeyStorageProvider.hpp"
#include "datastore/DataStore.hpp"
#include "handlers/KeyAgree.hpp"
#include "providers/wolfcrypt_provider/KeyAgreeImpl.hpp"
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

class SctDaemonCrypKeyAgree : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;

    handlers::KeyAgree handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::KeyAgreeImpl>(ksp, CtxAlgId::ECDH_256),
    };
};

static const std::vector<std::uint8_t> kKey{
    api::utils::bytes::fromHex("11036d0a7318a57d3c16c17251b23335df4c2f87abc0992ab777fba51db92d3d")};

TEST_F(SctDaemonCrypKeyAgree, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypKeyAgree, SCT2_AgreeKey)
{
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
            }));

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.algId = CtxAlgId::ECDH_256;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AgreeKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypKeyAgree, SCT3_AgreeSeed)
{
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
            }));

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.algId = CtxAlgId::ECDH_256;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AgreeSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypKeyAgree, SCT4_AgreeKeyWithKdf)
{
    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kKey.data(), kKey.size()};
            }));

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    const std::vector<std::uint8_t> salt{api::utils::bytes::fromHex(
        "73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74")};

    const std::uint64_t kdfId = 1;

    shm.algId = CtxAlgId::ECDH_256;
    shm.Id_1 = KeyAlgId::kAes128;
    shm.Id_2 = CtxAlgId::PBKDF2_SHA_1;
    shm.Id_4 = kdfId;

    datastore::GetInstance().Kdf.Add(kdfId);

    memcpy(shm.buffType.inOut_1.data(), salt.data(), salt.size());
    shm.buffType.inOutSz_1 = salt.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AgreeKeyWithKdf});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
