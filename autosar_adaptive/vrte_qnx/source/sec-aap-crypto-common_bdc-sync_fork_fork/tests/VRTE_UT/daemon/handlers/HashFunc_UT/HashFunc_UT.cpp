#include "MockHashFuncProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/HashFunc.hpp"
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
using namespace ara::crypto;

class DaemonHandlersHashFunc : public ::testing::Test
{
public:
    DaemonHandlersHashFunc():
        mProvider{new NiceMock<MockHashFuncProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::HashFunc::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockHashFuncProvider>* mProvider;
    handlers::HashFunc mHandler;
};

TEST_F(DaemonHandlersHashFunc, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersHashFunc, Request_Finish_Fails)
{
    EXPECT_CALL(*mProvider, Finish).WillOnce(Return(CryptoErrc::kRuntimeFault));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Finish});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersHashFunc, Request_Digest_Fails)
{
    EXPECT_CALL(*mProvider, GetDigest).WillOnce(Return(CryptoErrc::kRuntimeFault));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersHashFunc, Request_Compare_Fails)
{
    EXPECT_CALL(*mProvider, Compare).WillOnce(Return(CryptoErrc::kRuntimeFault));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Compare});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersHashFunc, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::Start,
        ipc::ReqID::StartWithSeed,
        ipc::ReqID::UpdateWithRestrictedObj,
        ipc::ReqID::Update,
        ipc::ReqID::Finish,
        ipc::ReqID::GetDigest,
        ipc::ReqID::Compare,
        ipc::ReqID::ProcessSingleShot,
    };

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersHashFunc, SingleShot_WithIV)
{
    mShmObj.flag_1 = true;
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShot});

    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
