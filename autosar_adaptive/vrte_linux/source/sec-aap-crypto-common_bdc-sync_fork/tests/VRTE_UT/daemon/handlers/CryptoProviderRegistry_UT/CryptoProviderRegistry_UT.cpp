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
    DaemonHandlersCryptoProviderRegistry(): mHandler{&mShmObj}
    {
    }

protected:
    ipc::CryptoDataType mShmObj;
    handlers::CryptoProviderRegistry mHandler;
};

TEST_F(DaemonHandlersCryptoProviderRegistry, UnknownRequest)
{
    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::AesCbcDecrypt});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(DaemonHandlersCryptoProviderRegistry, GetProviders)
{
    const config::CryptoProviderConfigMapping mapping{
        {"a/b/c", "foo"},
        {"d/e/f", "bar"},
    };

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(
            core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(mapping)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviders});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

TEST_F(DaemonHandlersCryptoProviderRegistry, GetProviders_GetCryptoProviderConfigMappingFails)
{
    const auto expectedErr = CryptoErrc::kRuntimeFault;
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
            expectedErr)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviders});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj.ErrorCode, expectedErr);
}

TEST_F(DaemonHandlersCryptoProviderRegistry, GetProviders_MemCopyFails)
{
    svc::crypto::config::CryptoProviderConfigMapping mapping;

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(
            core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromValue(mapping)));

    auto rc = mHandler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviders});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_NE(mShmObj.ErrorCode, CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
