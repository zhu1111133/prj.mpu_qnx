#include "gtest/gtest.h"

#include "handlers/Mac.hpp"

#include "MockMacProvider.hpp"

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

class DaemonHandlersMac : public ::testing::Test
{
public:
    DaemonHandlersMac():
        mProvider{new NiceMock<MockMacProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::Mac::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockMacProvider>* mProvider;
    handlers::Mac mHandler;
};

TEST_F(DaemonHandlersMac, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersMac, RequestFails)
{
    EXPECT_CALL(*mProvider, SetKey).WillOnce(Return(CryptoErrc::kRuntimeFault));
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GmacSetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonHandlersMac, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::GmacSetKey,
                                       ipc::ReqID::CmacSetKey,
                                       ipc::ReqID::GmacSetIV,
                                       ipc::ReqID::GmacSecretSeedSetIV,
                                       ipc::ReqID::GmacUpdate,
                                       ipc::ReqID::CmacUpdate,
                                       ipc::ReqID::CmacUpdateMaterial,
                                       ipc::ReqID::GmacUpdateMaterial,
                                       ipc::ReqID::GmacDigest,
                                       ipc::ReqID::CmacDigest,
                                       ipc::ReqID::GmacGetSignature,
                                       ipc::ReqID::CmacFinish,
                                       ipc::ReqID::CmacFinishGetSignature,
                                       ipc::ReqID::GmacCompare,
                                       ipc::ReqID::CmacCompare};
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
