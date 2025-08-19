#include "gtest/gtest.h"

#include "ara/crypto/common/crypto_error_domain.h"

#include "handlers/MsgRecovery.hpp"

#include "MockMsgRecoveryProvider.hpp"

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

class DaemonHandlersMsgRecovery : public ::testing::Test
{
public:
    DaemonHandlersMsgRecovery():
        mProvider{new NiceMock<MockMsgRecoveryProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::MsgRecovery::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockMsgRecoveryProvider>* mProvider;
    handlers::MsgRecovery mHandler;
};

TEST_F(DaemonHandlersMsgRecovery, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersMsgRecovery, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::MsgRecoverySetPublicKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersMsgRecovery, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::MsgRecoverySetPublicKey,
                                       ipc::ReqID::MsgRecoveryPublic};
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
