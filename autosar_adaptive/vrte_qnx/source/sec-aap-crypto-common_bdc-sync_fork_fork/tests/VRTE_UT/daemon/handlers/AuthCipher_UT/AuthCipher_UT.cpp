#include "gtest/gtest.h"

#include "handlers/AuthCipher.hpp"

#include "MockAuthCipherProvider.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace ara::crypto;

class DaemonHandlersAuthCipher : public ::testing::Test
{
public:
    DaemonHandlersAuthCipher():
        mProvider{new NiceMock<MockAuthCipherProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::AuthCipher::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockAuthCipherProvider>* mProvider;
    handlers::AuthCipher mHandler;
};

TEST_F(DaemonHandlersAuthCipher, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersAuthCipher, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersAuthCipher, SingleShotDec)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kNoError));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    mShmObj.flag_1 = true;
    EXPECT_CALL(*mProvider, SingleShotDecrypt).WillOnce(Return(CryptoErrc::kNoError));
    rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotDec});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(DaemonHandlersAuthCipher, SingleShotEnc)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kNoError));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    {
        mShmObj.flag_1 = true;
        EXPECT_CALL(*mProvider, SingleShotEncrypt).WillOnce(Return(CryptoErrc::kNoError));
        rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotEnc});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    }
    {
        mShmObj.flag_2 = true;
        EXPECT_CALL(*mProvider, SingleShotEncrypt).WillOnce(Return(CryptoErrc::kNoError));
        rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotEnc});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    }
}

TEST_F(DaemonHandlersAuthCipher, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::SetKey,
        ipc::ReqID::Start,
        ipc::ReqID::StartWithSeed,
        ipc::ReqID::Encrypt,
        ipc::ReqID::Decrypt,
        ipc::ReqID::Update,
        ipc::ReqID::UpdateWithRestrictedObj,
        ipc::ReqID::GetDigest,
        ipc::ReqID::ProcessSingleShotDec,
        ipc::ReqID::ProcessSingleShotEnc,

    };
    mShmObj.buffType.inOutSz_1 = 10;
    mShmObj.buffType.inOutSz_2 = 10;
    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
