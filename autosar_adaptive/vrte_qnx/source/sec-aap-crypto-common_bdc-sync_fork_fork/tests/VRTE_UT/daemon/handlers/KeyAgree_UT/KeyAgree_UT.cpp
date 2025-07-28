#include "gtest/gtest.h"

#include "handlers/KeyAgree.hpp"

#include "MockKeyAgreeProvider.hpp"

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

class DaemonHandlersKeyAgree : public ::testing::Test
{
public:
    DaemonHandlersKeyAgree():
        mProvider{new NiceMock<MockKeyAgreeProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::KeyAgree::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockKeyAgreeProvider>* mProvider;
    handlers::KeyAgree mHandler;
};

TEST_F(DaemonHandlersKeyAgree, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyAgree, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyAgree, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::SetKey,
                                       ipc::ReqID::AgreeKeyWithKdf,
                                       ipc::ReqID::AgreeKey,
                                       ipc::ReqID::AgreeSeed};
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
