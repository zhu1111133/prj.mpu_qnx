#include "MockStreamCipherProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/StreamCipher.hpp"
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

class DaemonHandlersStreamCipher : public ::testing::Test
{
public:
    DaemonHandlersStreamCipher():
        mProvider{new NiceMock<MockStreamCipherProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::StreamCipher ::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockStreamCipherProvider>* mProvider;
    handlers::StreamCipher mHandler;
};

TEST_F(DaemonHandlersStreamCipher, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersStreamCipher, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::AesCtrSeek,
                                       ipc::ReqID::AesCtrEncrypt,
                                       ipc::ReqID::AesCtrDecrypt,
                                       ipc::ReqID::AesCbcEncrypt,
                                       ipc::ReqID::AesCbcDecrypt,
                                       ipc::ReqID::AesCbcKeyEncrypt,
                                       ipc::ReqID::AesCbcKeyDecrypt,
                                       ipc::ReqID::AesCbcSetIV,
                                       ipc::ReqID::AesCbcSetSeedIV,
                                       ipc::ReqID::AesCtrSetIV,
                                       ipc::ReqID::AesCtrSetSeedIV,
                                       ipc::ReqID::AesCtrKeyEncrypt,
                                       ipc::ReqID::AesCtrKeyDecrypt};

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersStreamCipher, handleClientRequestFails)
{
    EXPECT_CALL(*mProvider, CtrSeek).WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCtrSeek});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
