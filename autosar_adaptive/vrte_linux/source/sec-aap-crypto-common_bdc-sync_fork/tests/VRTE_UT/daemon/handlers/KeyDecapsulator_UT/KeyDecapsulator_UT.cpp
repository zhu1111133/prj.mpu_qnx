#include "gtest/gtest.h"

#include "handlers/KeyDecapsulator.hpp"

#include "MockKeyDecapsulatorProvider.hpp"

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

class DaemonHandlersKeyDecapsulator : public ::testing::Test
{
public:
    DaemonHandlersKeyDecapsulator():
        mProvider{new NiceMock<MockKeyDecapsulatorProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::KeyDecapsulator::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockKeyDecapsulatorProvider>* mProvider;
    handlers::KeyDecapsulator mHandler;
};

TEST_F(DaemonHandlersKeyDecapsulator, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyDecapsulator, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyDecapsulateSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyDecapsulator, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::KeyDecapsulateSetKey,
                                       ipc::ReqID::KeyDecapsulateKey,
                                       ipc::ReqID::KeyDecapsulateSeed};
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
