#include "gtest/gtest.h"

#include "handlers/DecryptorPrivate.hpp"

#include "MockDecryptorPrivateProvider.hpp"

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

class DaemonHandlersDecryptorPrivate : public ::testing::Test
{
public:
    DaemonHandlersDecryptorPrivate():
        mProvider{new NiceMock<MockDecryptorPrivateProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::DecryptorPrivate::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockDecryptorPrivateProvider>* mProvider;
    handlers::DecryptorPrivate mHandler;
};

TEST_F(DaemonHandlersDecryptorPrivate, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersDecryptorPrivate, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RsaDecryptSetPrivateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersDecryptorPrivate, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::RsaDecryptSetPrivateKey,
        ipc::ReqID::RsaDecryptor,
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
