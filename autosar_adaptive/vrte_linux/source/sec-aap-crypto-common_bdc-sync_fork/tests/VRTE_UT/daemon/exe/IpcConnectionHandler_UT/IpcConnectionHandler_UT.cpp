#include "IpcConnectionHandler.hpp"

#include "api/gtest_mocks/MockConnection.hpp"
#include "datastore/DataStore.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

using namespace svc::crypto;

TEST(UtDaemonExeIpcConnectionHandler, GetPeerCredentialsFails)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    ipc::IPCResponse rsp;
    EXPECT_CALL(*conn, Send).WillOnce(Invoke([&rsp](const void* buf, size_t bufSize) -> bool {
        memcpy(&rsp, buf, bufSize);
        return true;
    }));

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(false));

    IpcConnectionHandler::HandleConnection(std::move(conn));

    ASSERT_EQ(rsp.returnCode, ipc::IPCReturnCode::DAEMON_INIT_FAILED);
}

TEST(UtDaemonExeIpcConnectionHandler, GetProvidersFactoryFails)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    ipc::IPCResponse rsp;
    EXPECT_CALL(*conn, Send).WillOnce(Invoke([&rsp](const void* buf, size_t bufSize) -> bool {
        memcpy(&rsp, buf, bufSize);
        return true;
    }));

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

    EXPECT_CALL(*conn, GetServiceProvider).WillOnce(Return(ipc::crypto_providers::PROVIDER_END));

    IpcConnectionHandler::HandleConnection(std::move(conn));

    ASSERT_EQ(rsp.returnCode, ipc::IPCReturnCode::DAEMON_INIT_FAILED);
}

TEST(UtDaemonExeIpcConnectionHandler, UnknownCtxId)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    ipc::IPCResponse rsp;
    EXPECT_CALL(*conn, Send).WillOnce(Invoke([&rsp](const void* buf, size_t bufSize) -> bool {
        memcpy(&rsp, buf, bufSize);
        return true;
    }));

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

    EXPECT_CALL(*conn, GetServiceProvider)
        .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

    EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ipc::CtxID::Invalid));

    IpcConnectionHandler::HandleConnection(std::move(conn));

    ASSERT_EQ(rsp.returnCode, ipc::IPCReturnCode::DAEMON_INIT_FAILED);
}

TEST(UtDaemonExeIpcConnectionHandler, CryptoContexts)
{
    const ipc::CtxID ctxIds[] = {
        ipc::CtxID::RngCtx,
        ipc::CtxID::SignerCtx,
        ipc::CtxID::VerifierCtx,
        ipc::CtxID::CryptoProvider,
        ipc::CtxID::SigEncodeCtx,
        ipc::CtxID::MsgRecoveryCtx,
        ipc::CtxID::KeyAgreeCtx,
        ipc::CtxID::BlockCipherCtx,
        ipc::CtxID::StreamCipherCtx,
        ipc::CtxID::AuthCipherCtx,
        ipc::CtxID::EncryptorPublicCtx,
        ipc::CtxID::DecryptorPrivateCtx,
        ipc::CtxID::MacCtx,
        ipc::CtxID::KeyEncapsulatorCtx,
        ipc::CtxID::KeyDecapsulatorCtx,
        ipc::CtxID::CryptoObject,
    };

    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        IpcConnectionHandler::HandleConnection(std::move(conn));
    }
}

TEST(UtDaemonExeIpcConnectionHandler, CryptoContextsWithDatastore)
{
    const ipc::CtxID ctxIds[] = {
        ipc::CtxID::HashFuncCtx,
        ipc::CtxID::KeyDerivFuncCtx,
        ipc::CtxID::KeyWrapperCtx,
    };

    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        constexpr uint64_t connectionId = 123;
        EXPECT_CALL(*conn, GetConnectionID).WillRepeatedly(Return(connectionId));

        IpcConnectionHandler::HandleConnection(std::move(conn));

        // check if datastore cleanup is done
        ASSERT_FALSE(datastore::GetInstance().HashFunc.Get(connectionId));
    }
}

TEST(UtDaemonExeIpcConnectionHandler, OtherContextsWithUndefinedCryptoProvder)
{
    const ipc::CtxID ctxIds[] = {
        ipc::CtxID::CryptoProviderRegistry,
        ipc::CtxID::KeySlot,
        ipc::CtxID::KeyStorageProvider,
        ipc::CtxID::IoInterface,
        ipc::CtxID::X509Provider,
        ipc::CtxID::X509CertProvider,
    };

    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::PROVIDER_NOT_DEFINED));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        IpcConnectionHandler::HandleConnection(std::move(conn));
    }
}

TEST(UtDaemonExeIpcConnectionHandler, RequestReplyLoop)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

    EXPECT_CALL(*conn, GetServiceProvider)
        .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

    EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ipc::CtxID::RngCtx));

    // first call returns valid request, further calls fail
    int recvCallCount = 0;
    const ipc::IPCRequest req{ipc::ReqID::RngGenerate};
    EXPECT_CALL(*conn, Recv)
        .WillRepeatedly(Invoke([req, &recvCallCount](void* buf, size_t& bufSize) -> bool {
            ++recvCallCount;
            if (recvCallCount == 1)
            {
                memcpy(buf, &req, sizeof(req));
                return true;
            }
            return false;
        }));

    IpcConnectionHandler::HandleConnection(std::move(conn));
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
