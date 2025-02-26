#include "MockSigEncodeProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/SigEncode.hpp"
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

class DaemonHandlersSigEncode : public ::testing::Test
{
public:
    DaemonHandlersSigEncode():
        mProvider{new NiceMock<MockSigEncodeProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::SigEncode ::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockSigEncodeProvider>* mProvider;
    handlers::SigEncode mHandler;
};

TEST_F(DaemonHandlersSigEncode, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersSigEncode, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::SigEncodePrivate,
                                       ipc::ReqID::SigEncodeSetPrivateKey};

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersSigEncode, handleClientRequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SigEncodeSetPrivateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
