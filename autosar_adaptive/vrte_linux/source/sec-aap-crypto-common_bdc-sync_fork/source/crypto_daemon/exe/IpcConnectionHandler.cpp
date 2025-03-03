#include "IpcConnectionHandler.hpp"

#include "certificates/CertificateContainerFactory.hpp"
#include "datastore/DataStore.hpp"
#include "handlers/AuthCipher.hpp"
#include "handlers/BlockCipher.hpp"
#include "handlers/CryptoObject.hpp"
#include "handlers/CryptoProvider.hpp"
#include "handlers/CryptoProviderRegistry.hpp"
#include "handlers/DecryptorPrivate.hpp"
#include "handlers/EncryptorPublic.hpp"
#include "handlers/Handler.hpp"
#include "handlers/HashFunc.hpp"
#include "handlers/IOInterface.hpp"
#include "handlers/KeyAgree.hpp"
#include "handlers/KeyDecapsulator.hpp"
#include "handlers/KeyDerivFunc.hpp"
#include "handlers/KeyEncapsulator.hpp"
#include "handlers/KeyWrapper.hpp"
#include "handlers/Mac.hpp"
#include "handlers/MsgRecovery.hpp"
#include "handlers/Rng.hpp"
#include "handlers/SigEncode.hpp"
#include "handlers/Signer.hpp"
#include "handlers/StreamCipher.hpp"
#include "handlers/Verifier.hpp"
#include "handlers/keys/KeySlot.hpp"
#include "handlers/keys/KeyStorageProvider.hpp"
#include "handlers/x509/Certificate.hpp"
#include "handlers/x509/X509Provider.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/Entrypoint.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace
{
inline void RespondWithErr(ipc::Connection& conn)
{
    ipc::IPCResponse rsp{ipc::IPCReturnCode::DAEMON_INIT_FAILED};
    static_cast<void>(conn.Send(&rsp, sizeof(rsp)));
}

} // namespace

void IpcConnectionHandler::HandleConnection(ipc::Connection::Uptr&& conn)
{
    CLOG_INFO("client thread start");

    ipc::PeerCredentials credentials{};
    if (!conn->GetPeerCredentials(credentials))
    {
        CLOG_ERROR("failed to get peer credentials");
        RespondWithErr(*conn);
        return;
    }

    CLOG_INFO("uid=%u", credentials.Uid);

    const auto provider = conn->GetServiceProvider();

    auto factory = svc::crypto::providers::GetFactory(provider);
    if ((provider != ipc::crypto_providers::PROVIDER_NOT_DEFINED) && (factory == nullptr))
    {
        // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("failed to get factory for provider %hu", static_cast<uint16_t>(provider));
        RespondWithErr(*conn);
        return;
    }

    auto ksp = svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().Get(provider);
    if ((provider != ipc::crypto_providers::PROVIDER_NOT_DEFINED) && !ksp)
    {
        CLOG_ERROR("could not get ksp of provider: %s", ksp.Error().Message().data());
        RespondWithErr(*conn);
        return;
    }

    svc::crypto::handlers::Handler::Uptr svcHandler;

    switch (conn->GetCtxId())
    {
    case ipc::CtxID::CryptoProviderRegistry:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::CryptoProviderRegistry>(conn->GetTargetMem());
    }
    break;
    case ipc::CtxID::RngCtx:
    {
        auto svc = factory->CreateRng();
        svcHandler = std::make_unique<svc::crypto::handlers::Rng>(provider,
                                                                  conn->GetTargetMem(),
                                                                  std::move(svc));
        break;
    }
    case ipc::CtxID::HashFuncCtx:
    {
        svc::crypto::datastore::GetInstance().HashFunc.Add(conn->GetConnectionID());
        auto dataWrapper =
            svc::crypto::datastore::GetInstance().HashFunc.Get(conn->GetConnectionID());
        auto svc = factory->CreateHashFunc(dataWrapper, ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::HashFunc>(provider,
                                                                       conn->GetTargetMem(),
                                                                       std::move(svc));
        break;
    }
    case ipc::CtxID::SignerCtx:
    {
        auto svc = factory->CreateSigner(ksp->get(), conn->GetAlgId());
        svcHandler = std::make_unique<svc::crypto::handlers::Signer>(provider,
                                                                     conn->GetTargetMem(),
                                                                     std::move(svc));
        break;
    }
    case ipc::CtxID::VerifierCtx:
    {
        auto svc = factory->CreateVerifier(ksp->get(), conn->GetAlgId());
        svcHandler = std::make_unique<svc::crypto::handlers::Verifier>(provider,
                                                                       conn->GetTargetMem(),
                                                                       std::move(svc));
        break;
    }
    case ipc::CtxID::CryptoProvider:
    {
        auto svc = factory->CreateCryptoProvider(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::CryptoProvider>(provider,
                                                                             conn->GetTargetMem(),
                                                                             std::move(svc));
        break;
    }
    case ipc::CtxID::KeySlot:
    {
        svcHandler = std::make_unique<svc::crypto::handlers::KeySlot>(conn->GetTargetMem());
        break;
    }
    case ipc::CtxID::KeyDerivFuncCtx:
    {
        svc::crypto::datastore::GetInstance().Kdf.Add(conn->GetConnectionID());
        auto dataWrapper = svc::crypto::datastore::GetInstance().Kdf.Get(conn->GetConnectionID());
        auto svc = factory->CreateKeyDerivFunc(dataWrapper, ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::KeyDerivFunc>(provider,
                                                                           conn->GetTargetMem(),
                                                                           std::move(svc));
        break;
    }
    case ipc::CtxID::KeyAgreeCtx:
    {
        auto svc = factory->CreateKeyAgree(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::KeyAgree>(provider,
                                                                       conn->GetTargetMem(),
                                                                       std::move(svc));
        break;
    }
    case ipc::CtxID::BlockCipherCtx:
    {
        auto svc = factory->CreateBlockCipher(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::BlockCipher>(provider,
                                                                          conn->GetTargetMem(),
                                                                          std::move(svc));
        break;
    }
    case ipc::CtxID::StreamCipherCtx:
    {
        auto svc = factory->CreateStreamCipher(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::StreamCipher>(provider,
                                                                           conn->GetTargetMem(),
                                                                           std::move(svc));
        break;
    }
    case ipc::CtxID::KeyWrapperCtx:
    {
        svc::crypto::datastore::GetInstance().KeyWrapper.Add(conn->GetConnectionID());
        auto dataWrapper =
            svc::crypto::datastore::GetInstance().KeyWrapper.Get(conn->GetConnectionID());
        auto svc = factory->CreateKeyWrapper(dataWrapper, ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::KeyWrapper>(provider,
                                                                         conn->GetTargetMem(),
                                                                         std::move(svc));
        break;
    }
    case ipc::CtxID::EncryptorPublicCtx:
    {
        auto svc = factory->CreateEncryptorPublic(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::EncryptorPublic>(provider,
                                                                              conn->GetTargetMem(),
                                                                              std::move(svc));
        break;
    }
    case ipc::CtxID::DecryptorPrivateCtx:
    {
        auto svc = factory->CreateDecryptorPrivate(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::DecryptorPrivate>(provider,
                                                                               conn->GetTargetMem(),
                                                                               std::move(svc));
        break;
    }
    case ipc::CtxID::MacCtx:
    {
        auto svc = factory->CreateMac(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::Mac>(provider,
                                                                  conn->GetTargetMem(),
                                                                  std::move(svc));
        break;
    }
    case ipc::CtxID::SigEncodeCtx:
    {
        auto svc = factory->CreateSigEncode(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::SigEncode>(provider,
                                                                        conn->GetTargetMem(),
                                                                        std::move(svc));
        break;
    }
    case ipc::CtxID::MsgRecoveryCtx:
    {
        auto svc = factory->CreateMsgRecovery(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::MsgRecovery>(provider,
                                                                          conn->GetTargetMem(),
                                                                          std::move(svc));
        break;
    }
    case ipc::CtxID::KeyEncapsulatorCtx:
    {
        auto svc = factory->CreateKeyEncapsulator(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::KeyEncapsulator>(provider,
                                                                              conn->GetTargetMem(),
                                                                              std::move(svc));
        break;
    }
    case ipc::CtxID::KeyDecapsulatorCtx:
    {
        auto svc = factory->CreateKeyDecapsulator(ksp->get());
        svcHandler = std::make_unique<svc::crypto::handlers::KeyDecapsulator>(provider,
                                                                              conn->GetTargetMem(),
                                                                              std::move(svc));
        break;
    }
    case ipc::CtxID::AuthCipherCtx:
    {
        auto svc = factory->CreateAuthCipher(ksp->get(), conn->GetAlgId());
        svcHandler = std::make_unique<svc::crypto::handlers::AuthCipher>(provider,
                                                                         conn->GetTargetMem(),
                                                                         std::move(svc));
        break;
    }
    case ipc::CtxID::KeyStorageProvider:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::KeyStorageProvider>(conn->GetTargetMem(),
                                                                        credentials.Uid);
        break;
    }
    case ipc::CtxID::IoInterface:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::IOInterface>(provider, conn->GetTargetMem());
        break;
    }
    case ipc::CtxID::CryptoObject:
    {
        svcHandler = std::make_unique<svc::crypto::handlers::CryptoObject>(provider,
                                                                           conn->GetTargetMem(),
                                                                           ksp->get());
        break;
    }
    case ipc::CtxID::X509Provider:
    {
        auto containerFactoryResult =
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().Get(
                ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER);
        svcHandler =
            std::make_unique<svc::crypto::handlers::X509Provider>(containerFactoryResult->get(),
                                                                  conn->GetTargetMem());
        break;
    }
    case ipc::CtxID::X509CertProvider:
    {
        auto containerFactoryResult =
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().Get(
                ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER);
        svcHandler = std::make_unique<svc::crypto::handlers::Certificate>(
            containerFactoryResult->get(),
            conn->GetTargetMem(),
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().GetHandleUtils());
        break;
    }
    default:
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("unknown ctxId %hu", static_cast<uint16_t>(conn->GetCtxId()));
        RespondWithErr(*conn);
        break;
    }

    while (true)
    {
        ipc::IPCRequest req;
        size_t reqSize = sizeof(req);
        if (!conn->Recv(&req, reqSize))
        {
            break;
        }

        ipc::IPCReturnCode err = svcHandler->handleClientRequest(req);

        ipc::IPCResponse rsp{err};
        static_cast<void>(conn->Send(&rsp, sizeof(rsp)));
    }

    switch (conn->GetCtxId())
    {
    case ipc::CtxID::KeyDerivFuncCtx:
        svc::crypto::datastore::GetInstance().Kdf.Remove(conn->GetConnectionID());
        break;
    case ipc::CtxID::HashFuncCtx:
        svc::crypto::datastore::GetInstance().HashFunc.Remove(conn->GetConnectionID());
        break;
    case ipc::CtxID::KeyWrapperCtx:
        svc::crypto::datastore::GetInstance().KeyWrapper.Remove(conn->GetConnectionID());
        break;
    default:
        break;
    }

    CLOG_INFO("client thread stop");
}

} // namespace daemon
} // namespace crypto
} // namespace ara
