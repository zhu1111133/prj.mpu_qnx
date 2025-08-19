#include "IpcErrorCode.hpp"
#include "MockKeyWrapperProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/KeyWrapper.hpp"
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

class DaemonHandlersKeyWrapper : public ::testing::Test
{
public:
    DaemonHandlersKeyWrapper():
        mProvider{new NiceMock<MockKeyWrapperProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::KeyWrapper::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockKeyWrapperProvider>* mProvider;
    handlers::KeyWrapper mHandler;
};

TEST_F(DaemonHandlersKeyWrapper, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersKeyWrapper, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::KeyWrapAes,
                                       ipc::ReqID::KeyUnwrapAesSeed,
                                       ipc::ReqID::KeyUnwrapAes,
                                       ipc::ReqID::KeyWrapSetKey};

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersKeyWrapper, Request_KeyWrapAes_Fails)
{
    EXPECT_CALL(*mProvider, WrapKeyMaterial)
        .WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyWrapAes});
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyWrapper, Request_KeyUnwrapAesSeed_Fails)
{
    EXPECT_CALL(*mProvider, UnwrapSeed).WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyUnwrapAesSeed});
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyWrapper, Request_KeyUnwrapAes_Fails)
{
    EXPECT_CALL(*mProvider, UnwrapKey).WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyUnwrapAes});
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersKeyWrapper, Request_KeyWrapSetKey_Fails)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(ara::crypto::CryptoErrc::kRuntimeFault));

    mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KeyWrapSetKey});
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
