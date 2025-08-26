/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockIKeyManagerConfig.hpp"
#include "config/IKeyManagerConfig.hpp"
#include "handlers/CryptoProviderRegistry.hpp"

using namespace svc::crypto;
using namespace ara::crypto;
using namespace ::testing;

static NiceMock<svc::crypto::config::test::MockIKeyManagerConfig> configMock;

namespace svc
{
namespace crypto
{
namespace config
{

IKeyManagerConfig& GetInstance()
{
    return configMock;
}

} // namespace config
} // namespace crypto
} // namespace svc

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

class DaemonHandlersCryptoProviderRegistry : public ::testing::Test
{
public:
    uid_t peerUid;
    DaemonHandlersCryptoProviderRegistry(): mHandler(&mShmObj, peerUid)
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    handlers::CryptoProviderRegistry mHandler;
};

TEST_F(DaemonHandlersCryptoProviderRegistry, UnknownRequest)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersCryptoProviderRegistry, GetCryptoProvider)
{
    std::string iSpec("a/b/c");
    memcpy(mShmObj.buffType.inOut_1.data(), iSpec.data(), iSpec.size());
    mShmObj.buffType.inOutSz_1 = iSpec.size();

    EXPECT_CALL(configMock, GetCryptoProviderId)
        .WillOnce(
            Return(core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue(
                ara::crypto::ipc::crypto_providers::CryptoProviderId(1))));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProviderRegistry, GetCryptoProvider_Error)
{
    std::string iSpec("a/b/c");
    memcpy(mShmObj.buffType.inOut_1.data(), iSpec.data(), iSpec.size());
    mShmObj.buffType.inOutSz_1 = iSpec.size();

    EXPECT_CALL(configMock, GetCryptoProviderId)
        .WillOnce(
            Return(core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromError(
                CryptoErrc::kUnreservedResource)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kUnreservedResource);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
