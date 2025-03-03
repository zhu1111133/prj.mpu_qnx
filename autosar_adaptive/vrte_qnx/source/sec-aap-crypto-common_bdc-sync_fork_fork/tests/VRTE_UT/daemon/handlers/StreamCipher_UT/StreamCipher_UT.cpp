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
    std::vector<ipc::ReqID> requestIds{
        ipc::ReqID::Seek,
        ipc::ReqID::ProcessBlocks,
        ipc::ReqID::SetKey,
        ipc::ReqID::Start,
        ipc::ReqID::StartWithSeed,
        ipc::ReqID::ProcessSingleShot,
        ipc::ReqID::Finish,
    };

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersStreamCipher, handleClientRequestFails)
{
    EXPECT_CALL(*mProvider, Seek).WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::Seek});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersStreamCipher, SingleShot_ivHasValue)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kNoError));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    mShmObj.flag_1 = true;
    EXPECT_CALL(*mProvider, ProcessSingleShot).WillOnce(Return(CryptoErrc::kNoError));
    rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::ProcessSingleShot});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
