#include "gtest/gtest.h"

#include "handlers/Mac.hpp"

#include "MockMacProvider.hpp"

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

class DaemonHandlersMac : public ::testing::Test
{
public:
    DaemonHandlersMac():
        mProvider{new NiceMock<MockMacProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::Mac::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockMacProvider>* mProvider;
    handlers::Mac mHandler;
};

TEST_F(DaemonHandlersMac, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersMac, RequestFails)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kRuntimeFault));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersMac, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::SetKey,
        ipc::ReqID::Start,
        ipc::ReqID::StartWithSeed,
        ipc::ReqID::Update,
        ipc::ReqID::UpdateWithRestrictedObj,
        ipc::ReqID::GetDigest,
        ipc::ReqID::Finish,
        ipc::ReqID::FinishWithSignature,
        ipc::ReqID::Compare,
        ipc::ReqID::ProcessSingleShotEnc,
        ipc::ReqID::ProcessSingleShotDec,
    };
    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersMac, VerifyFails)
{
    EXPECT_CALL(*mProvider, Verify)
        .WillOnce(Return(core::Result<bool>::FromError(CryptoErrc::kRuntimeFault)));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotDec});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersMac, VerifyWithIv)
{
    mShmObj.flag_1 = true;
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotDec});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersMac, GenerateFails)
{
    EXPECT_CALL(*mProvider, Generate)
        .WillOnce(Return(core::Result<size_t>::FromError(CryptoErrc::kRuntimeFault)));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotEnc});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersMac, GenerateWithIv)
{
    mShmObj.flag_1 = true;
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShotEnc});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
