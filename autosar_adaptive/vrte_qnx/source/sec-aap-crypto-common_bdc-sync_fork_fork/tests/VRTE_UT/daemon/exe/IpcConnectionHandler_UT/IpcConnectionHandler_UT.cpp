#include "CryptoProvidersIds.hpp"
#include "IpcConnectionHandler.hpp"
#include "MockIKeyStorageProvider.hpp"
#include "MockKeyStorageProviderFactory.hpp"
#include "api/gtest_mocks/MockConnection.hpp"
#include "datastore/DataStore.hpp"
#include "providers/Entrypoint.hpp"
#include "gtest/gtest.h"
#include <cstddef>

using namespace svc::crypto;
using namespace svc::crypto::ksp;
using namespace ara::crypto;
using namespace ara::crypto::daemon::test;

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

using namespace svc::crypto;
using namespace ara::crypto;
using namespace svc::crypto::ksp::test;

TEST(UtDaemonExeIpcConnectionHandler, HandleInitFails)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));
    EXPECT_CALL(*conn, GetServiceProvider).WillOnce(Return(ipc::crypto_providers::DUMMY_LCP));

    ASSERT_NE(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
}

TEST(UtDaemonExeIpcConnectionHandler, GetPeerCredentialsFails)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(false));

    ASSERT_NE(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
}

TEST(UtDaemonExeIpcConnectionHandler, GetProvidersFactoryFails)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));
    EXPECT_CALL(*conn, GetServiceProvider).WillOnce(Return(ipc::crypto_providers::PROVIDER_END));

    ASSERT_NE(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
}

TEST(UtDaemonExeIpcConnectionHandler, UnknownCtxId)
{
    auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

    EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

    EXPECT_CALL(*conn, GetServiceProvider)
        .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

    EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ipc::CtxID::Invalid));

    ASSERT_NE(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
}

TEST(UtDaemonExeIpcConnectionHandler, CryptoContexts)
{
    const std::array<ipc::CtxID, 16> ctxIds{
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

        auto err = IpcConnectionHandler::HandleInit(*conn);
        ASSERT_EQ(err, CryptoErrc::kNoError) << MakeErrorCode(err, 0).Message();
        IpcConnectionHandler::HandleConnection(std::move(conn));
    }
}

TEST(UtDaemonExeIpcConnectionHandler, CryptoContextsWithDatastore)
{
    const std::array<ipc::CtxID, 3> ctxIds{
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

        ASSERT_EQ(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
        IpcConnectionHandler::HandleConnection(std::move(conn));
    }

    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        constexpr uint64_t connectionId = 123;
        EXPECT_CALL(*conn, GetConnectionID).WillRepeatedly(Return(connectionId));

        ASSERT_EQ(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
        IpcConnectionHandler::HandleConnection(std::move(conn));

        // check if datastore cleanup is done
        ASSERT_FALSE(datastore::GetInstance().HashFunc.Get(connectionId));
    }
}

TEST(UtDaemonExeIpcConnectionHandler, OtherContextsWithUndefinedCryptoProvder)
{
    const std::array<ipc::CtxID, 6> ctxIds{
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

        ASSERT_EQ(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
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

    ASSERT_EQ(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
    IpcConnectionHandler::HandleConnection(std::move(conn));
}

TEST(UtDaemonExeIpcConnectionHandler, CtxCreation)
{
    const std::array<ipc::CtxID, 18> ctxIds = {
        ipc::CtxID::RngCtx,
        ipc::CtxID::HashFuncCtx,
        ipc::CtxID::SignerCtx,
        ipc::CtxID::VerifierCtx,
        ipc::CtxID::CryptoProvider,
        ipc::CtxID::KeyDerivFuncCtx,
        ipc::CtxID::KeyAgreeCtx,
        ipc::CtxID::BlockCipherCtx,
        ipc::CtxID::StreamCipherCtx,
        ipc::CtxID::KeyWrapperCtx,
        ipc::CtxID::EncryptorPublicCtx,
        ipc::CtxID::DecryptorPrivateCtx,
        ipc::CtxID::MacCtx,
        ipc::CtxID::SigEncodeCtx,
        ipc::CtxID::MsgRecoveryCtx,
        ipc::CtxID::KeyEncapsulatorCtx,
        ipc::CtxID::KeyDecapsulatorCtx,
        ipc::CtxID::AuthCipherCtx,
    };

    // GetFactory returns null
    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::PROVIDER_NOT_DEFINED));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        auto err = IpcConnectionHandler::HandleInit(*conn);
        ASSERT_EQ(err, CryptoErrc::kUnsupported) << MakeErrorCode(err, 0).Message();
    }

    // factory.CreateXXX returns null
    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));
        EXPECT_CALL(*conn, GetServiceProvider).WillOnce(Return(ipc::crypto_providers::DUMMY_CP));
        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        auto err = IpcConnectionHandler::HandleInit(*conn);
        ASSERT_EQ(err, CryptoErrc::kUnsupported) << MakeErrorCode(err, 0).Message();
    }

    // all OK
    for (auto ctxId: ctxIds)
    {
        auto conn = std::make_unique<NiceMock<ipc::ut::MockConnection>>();

        EXPECT_CALL(*conn, GetPeerCredentials).WillOnce(Return(true));

        EXPECT_CALL(*conn, GetServiceProvider)
            .WillOnce(Return(ipc::crypto_providers::WOLFCRYPT_PROVIDER));

        EXPECT_CALL(*conn, GetCtxId).WillRepeatedly(Return(ctxId));

        ASSERT_EQ(IpcConnectionHandler::HandleInit(*conn), CryptoErrc::kNoError);
        IpcConnectionHandler::HandleConnection(std::move(conn));
    }
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
