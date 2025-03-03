#include "gtest/gtest.h"

#include "handlers/KeyEncapsulator.hpp"

#include "MockKeyEncapsulatorProvider.hpp"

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

class DaemonHandlersKeyEncapsulator : public ::testing::Test
{
public:
    DaemonHandlersKeyEncapsulator():
        mProvider{new NiceMock<MockKeyEncapsulatorProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::KeyEncapsulator::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockKeyEncapsulatorProvider>* mProvider;
    handlers::KeyEncapsulator mHandler;
};

TEST_F(DaemonHandlersKeyEncapsulator, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyEncapsulator, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyEncapsulateSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyEncapsulator, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::KeyEncapsulateSetKey,
                                       ipc::ReqID::KeyEncapsulateWrapMaterial,
                                       ipc::ReqID::KeyEncapsulateAddKeyingData};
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
