#include "gtest/gtest.h"

#include "ara/crypto/common/crypto_error_domain.h"

#include "handlers/Verifier.hpp"

#include "MockVerifierProvider.hpp"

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

class DaemonHandlersVerifier : public ::testing::Test
{
public:
    DaemonHandlersVerifier():
        mProvider{new NiceMock<MockVerifierProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::Verifier::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockVerifierProvider>* mProvider;
    handlers::Verifier mHandler;
};

TEST_F(DaemonHandlersVerifier, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersVerifier, RequestFails)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kRuntimeFault));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersVerifier, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::SetKey,
        ipc::ReqID::Verify,
        ipc::ReqID::VerifyPreHashedWithHashCtxAndSigObj,
        ipc::ReqID::VerifyPreHashedWithHashCtxAndSigVal,
        ipc::ReqID::VerifyPreHashedWithHashValAndSigObj,
    };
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
