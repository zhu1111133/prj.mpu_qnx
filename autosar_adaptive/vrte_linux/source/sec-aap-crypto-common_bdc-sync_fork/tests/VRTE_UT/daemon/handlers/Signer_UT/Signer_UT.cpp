#include "gtest/gtest.h"

#include "ara/crypto/common/crypto_error_domain.h"

#include "handlers/Signer.hpp"

#include "MockSignerProvider.hpp"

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

class DaemonHandlersSigner : public ::testing::Test
{
public:
    DaemonHandlersSigner():
        mProvider{new NiceMock<MockSignerProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::Signer::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockSignerProvider>* mProvider;
    handlers::Signer mHandler;
};

TEST_F(DaemonHandlersSigner, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersSigner, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersSigner, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::Sign,
        ipc::ReqID::SignPreHashedWithHashCtx,
        ipc::ReqID::SignPreHashedWithHashValue,
        ipc::ReqID::SetKey,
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
