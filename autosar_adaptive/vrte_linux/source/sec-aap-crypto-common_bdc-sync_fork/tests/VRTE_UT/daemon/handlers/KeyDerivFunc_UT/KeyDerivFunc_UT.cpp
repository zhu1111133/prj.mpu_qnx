#include "MockKeyDerivFuncProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/KeyDerivFunc.hpp"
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

class DaemonHandlersKeyDerivFunc : public ::testing::Test
{
public:
    DaemonHandlersKeyDerivFunc():
        mProvider{new NiceMock<MockKeyDerivFuncProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::KeyDerivFunc::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockKeyDerivFuncProvider>* mProvider;
    handlers::KeyDerivFunc mHandler;
};

TEST_F(DaemonHandlersKeyDerivFunc, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyDerivFunc, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::KDFAddSalt,
                                       ipc::ReqID::KDFAddSecretSalt,
                                       ipc::ReqID::KDFSetSourceKeyMaterial,
                                       ipc::ReqID::KDFDerive,
                                       ipc::ReqID::KDFInit,
                                       ipc::ReqID::KDFConfigIterations};

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersKeyDerivFunc, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, AddSalt).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KDFAddSalt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
