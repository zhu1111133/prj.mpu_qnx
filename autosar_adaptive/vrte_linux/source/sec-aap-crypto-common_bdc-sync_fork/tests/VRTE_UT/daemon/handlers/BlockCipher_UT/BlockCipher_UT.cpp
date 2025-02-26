#include "gtest/gtest.h"

#include "handlers/BlockCipher.hpp"

#include "MockBlockCipherProvider.hpp"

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

class DaemonHandlersBlockCipher : public ::testing::Test
{
public:
    DaemonHandlersBlockCipher():
        mProvider{new NiceMock<MockBlockCipherProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::BlockCipher::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockBlockCipherProvider>* mProvider;
    handlers::BlockCipher mHandler;
};

TEST_F(DaemonHandlersBlockCipher, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersBlockCipher, RequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(expectedErr));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesEcbKeyEncrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersBlockCipher, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::AesEcbKeyEncrypt,
        ipc::ReqID::AesEcbKeyDecrypt,
        ipc::ReqID::AesEcbEncrypt,
        ipc::ReqID::AesEcbDecrypt,
        ipc::ReqID::AesEcbEncryptBlock,
        ipc::ReqID::AesEcbDecryptBlock,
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
