#include "AlgId.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/KeyDerivFunc.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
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

class SctDaemonCrypKeyDerivFunc : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;

    std::shared_ptr<svc::crypto::datastore::kdf::DataWrapper> kdfDataWrap =
        std::make_shared<datastore::kdf::DataWrapper>();

    handlers::KeyDerivFunc handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::KeyDerivFuncImpl>(kdfDataWrap,
                                                                          ksp,
                                                                          CtxAlgId::PBKDF2),
    };
};

static const std::vector<std::uint8_t> kSymmKey{
    api::utils::bytes::fromHex("50617353578f726450432353553f524470617373776f7264")};

const std::vector<std::uint8_t> kSalt{api::utils::bytes::fromHex(
    "73313c7453414c9473611c7453414c5473616c7453414c54a3f16c7453414cd473316c74")};

static const uint32_t kIterations = 4096;

TEST_F(SctDaemonCrypKeyDerivFunc, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypKeyDerivFunc, SCT2_KeyDerivation)
{
    contentPropsFromKsp.ContainerProps.TargetProvider= ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillOnce(Invoke([](ResourceId resourceId)
                             -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
            return IKeyStorageProvider::CryptoMaterialDataType{kSymmKey.data(), kSymmKey.size()};
        }));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFSetSourceKeyMaterial});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.Id_1 = KeyAlgId::kAes128;
    shm.KeySz_1 = AES_MAX_KEY_SIZE;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFInit});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kSalt.data(), kSalt.size());
    shm.buffType.inOutSz_1 = kSalt.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFAddSalt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.iterations = kIterations;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFConfigIterations});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.algId = 1;
    kdfDataWrap->SetAlgId(CtxAlgId::SHA_384);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFDerive});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypKeyDerivFunc, SCT3_SeedDerivation)
{
    contentPropsFromKsp.ContainerProps.TargetProvider= ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFSetSourceKeyMaterial});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.Id_1 = KeyAlgId::kAes128;
    shm.KeySz_1 = AES_MAX_KEY_SIZE;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFInit});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kSalt.data(), kSalt.size()};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFAddSecretSalt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.iterations = kIterations;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFConfigIterations});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    shm.algId = 1;
    kdfDataWrap->SetAlgId(CtxAlgId::SHA_384);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFDerive});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
