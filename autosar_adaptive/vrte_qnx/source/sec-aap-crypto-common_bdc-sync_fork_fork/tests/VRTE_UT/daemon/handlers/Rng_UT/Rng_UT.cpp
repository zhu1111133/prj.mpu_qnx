#include "MockRngProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/Rng.hpp"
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

class DaemonHandlersRng : public ::testing::Test
{
public:
    DaemonHandlersRng():
        mProvider{new NiceMock<MockRngProvider>},
        mHandler{ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                 &mShmObj,
                 providers::Rng::Uptr{mProvider}}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    NiceMock<MockRngProvider>* mProvider;
    handlers::Rng mHandler;
};

TEST_F(DaemonHandlersRng, UnknownReq)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersRng, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::RngInit,
                                       ipc::ReqID::RngGlobalInit,
                                       ipc::ReqID::RngGenerate,
                                       ipc::ReqID::RngFree,
                                       ipc::ReqID::RngSeedROM,
                                       ipc::ReqID::RngSeed,
                                       ipc::ReqID::RngAddEntropy};

    for (auto reqId: requestIds)
    {
        auto rc = mHandler.handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}

TEST_F(DaemonHandlersRng, handleClientRequestFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(*mProvider, Free).WillOnce(Return(expectedErr));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::RngFree});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
