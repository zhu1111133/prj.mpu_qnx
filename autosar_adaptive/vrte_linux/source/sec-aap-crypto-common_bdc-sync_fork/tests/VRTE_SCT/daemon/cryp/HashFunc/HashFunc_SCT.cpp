#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgIdFuncs.hpp"
#include "BytesUtil.hpp"
#include "MockKeyStorageProvider.hpp"
#include "handlers/HashFunc.hpp"
#include "providers/wolfcrypt_provider/HashFuncImpl.hpp"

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

class SctDaemonCrypHashFunc : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;

    NiceMock<MockKeyStorageProvider> ksp;

    datastore::hashfunc::DataWrapper::Sptr dw{std::make_shared<datastore::hashfunc::DataWrapper>()};

    handlers::HashFunc handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::HashFuncImpl>(dw, ksp),
    };
};

TEST_F(SctDaemonCrypHashFunc, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypHashFunc, SCT2_FullUsecase)
{
    const auto algId = CtxAlgId::SHA_1;

    shm.algId = algId;
    shm.buffType.inOutSz_1 = 64;

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashInit});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    shm.algId = algId;

    const uint8_t input[64]{0};

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(
            Invoke([&input](ResourceId resourceId)
                       -> core::Result<const IKeyStorageProvider::CryptoMaterialDataType> {
                return IKeyStorageProvider::CryptoMaterialDataType{input, sizeof(input)};
            }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashInitWithSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    shm.buffType.inOutSz_1 = 64;

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashUpdate});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashUpdateWithKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashFinish});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    const size_t expectedSize = DigestSizeFromAlgId(algId);

    const uint8_t zeros[expectedSize]{0};
    memcpy(shm.buffType.inOut_2.data(), &zeros, sizeof(zeros));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_FALSE(bytes::eq(shm.buffType.inOut_2.data(), shm.buffType.inOutSz_2, &zeros[0], sizeof(zeros)));

    shm.buffType.inOutSz_1 = shm.buffType.inOutSz_2;
    memcpy(shm.buffType.inOut_1.data(), shm.buffType.inOut_2.data(), shm.buffType.inOutSz_2);

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::HashCompare});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError) << MakeErrorCode(shm.ErrorCode, 0).Message();

    ASSERT_TRUE(shm.flag_1);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
