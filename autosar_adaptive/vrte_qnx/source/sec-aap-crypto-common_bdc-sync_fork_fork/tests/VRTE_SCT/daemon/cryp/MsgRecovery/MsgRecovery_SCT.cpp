#include "AlgIdFuncs.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/MsgRecovery.hpp"
#include "providers/wolfcrypt_provider/MsgRecoveryImpl.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/rsa.h"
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

static const auto kPubKey = bytes::fromHex(
    "30820122300d06092a864886f70d01010105000382010f003082010a0282010100afc9331970a30c88e4d53af8d409"
    "3b005ed73c531731d5d007860f5af7fd0d81d681629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e"
    "51d70da210769e5606d80245348f0970eed67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1"
    "319b273c29af93d8c146f0786d5ca363c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22ca"
    "fb3ba465ce240b00b180acfd9a18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85de"
    "f455b015f3c75da9679ef74b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d"
    "5ab7598e3034970203010001");

class SctDaemonCrypMsgRecovery : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    handlers::MsgRecovery handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::MsgRecoveryImpl>(ksp),
    };
    void SetUp() override
    {
        EXPECT_CALL(ksp, GetCryptoObjectData)
            .WillRepeatedly(Invoke([](ResourceId resourceId)
                                       -> core::Result<
                                           const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{kPubKey.data(), kPubKey.size()};
            }));
    }
};

TEST_F(SctDaemonCrypMsgRecovery, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypMsgRecovery, SCT2_DecodeAndVerify)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    static const auto sigEncodedMsg = bytes::fromHex(
        "7026823aea6442453de3f7f8ee79939097097b5b77b676a9a07eed987ea74bb3e9e1872ca83d496b7ef21b93a8"
        "6d174bc941cb67a310704478c3c62ce71fb9a52f2ac00260a267eb30275e346cae436b2907f2b547d21431eaf5"
        "05e83c7241c4b21f157753be9a2e1b481fa477bff5b0987541af231a2a879822d63d5afcc0bc6c201160887759"
        "8795bfdcbcb16016c972e9dc657f75af5ebd87f38ede29ba95a9072b829d770f04a24b6f5e6b16446b0f693027"
        "fa948816db1b1847d10f3a1929d0bb5574b68570c75a42ef40a3a742f5f28bd5de7faa3af11f1a4a2148a2f4ff"
        "9c49ee4d6330095c943ab602586a628522c4fe5954dbd202270db7908458e4");

    static const auto expectedMsg =
        bytes::fromHex("7bac2b252db447af09b67a55a4e955840ae1d6731075d9eb2a9375783ed553ff");

    memcpy(shm.buffType.inOut_1.data(), sigEncodedMsg.data(), sigEncodedMsg.size());
    shm.buffType.inOutSz_1 = sigEncodedMsg.size();

    const uint8_t zeros[32]{0};
    memcpy(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros));
    shm.buffType.inOutSz_2 = sigEncodedMsg.size();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::MsgRecoveryPublic});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(memcmp(shm.buffType.inOut_2.data(), expectedMsg.data(), expectedMsg.size()) == 0);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
