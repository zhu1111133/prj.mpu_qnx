#include "gtest/gtest.h"

#include "handlers/EncryptorPublic.hpp"

#include "MockEncryptorPublicProvider.hpp"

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

class DaemonHandlersEncryptorPublic : public ::testing::Test
{
public:
    DaemonHandlersEncryptorPublic():
        mProvider{new NiceMock<MockEncryptorPublicProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::EncryptorPublic::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockEncryptorPublicProvider>* mProvider;
    handlers::EncryptorPublic mHandler;
};

TEST_F(DaemonHandlersEncryptorPublic, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersEncryptorPublic, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RsaEncryptSetPublicKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersEncryptorPublic, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::RsaEncryptSetPublicKey,
        ipc::ReqID::RsaEncryptor,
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
