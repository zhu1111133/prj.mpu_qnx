/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
#include "providers/CryptoProviderRegistryFactory.hpp"

#define CRYP_CHECK_SVC(SVC, CTX)                        \
    if ((SVC) == nullptr)                               \
    {                                                   \
        LOG_ERROR << "Could not instantiate:" << (CTX); \
        return CryptoErrc::kUnsupported;                \
    }

#define CRYP_CHECK_PROVIDERS_FACTORY(FACT)                 \
    if ((FACT) == nullptr)                                 \
    {                                                      \
        LOG_ERROR << "failed to get factory for provider"; \
        return CryptoErrc::kUnsupported;                   \
    }

namespace ara
{
namespace crypto
{
namespace daemon
{

std::mutex IpcConnectionHandler::mHandlersMutex{};

std::unordered_map<uint64_t, svc::crypto::handlers::Handler::Uptr>
    IpcConnectionHandler::mHandlers{};

CryptoErrc IpcConnectionHandler::HandleInit(const ipc::Connection& conn)
{
    const auto provider = conn.GetServiceProvider();

    LOG_INFO << "connID" << conn.GetConnectionID() << "ctx" << ipc::CtxIdToString(conn.GetCtxId())
             << "provider" << provider << "algId" << conn.GetAlgId();

    ipc::PeerCredentials credentials{};
    if (!conn.GetPeerCredentials(credentials))
    {
        LOG_ERROR << "failed to get peer credentials";
        return CryptoErrc::kResourceFault;
    }

    LOG_DEBUG << "uid =" << credentials.Uid;

    auto& ksp = svc::crypto::ksp::KeyStorageProviderFactory::GetKeyStorageProvider();
    auto& cpr = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance();

    svc::crypto::handlers::Handler::Uptr svcHandler;

    switch (conn.GetCtxId())
    {
    case ipc::CtxID::CryptoProviderRegistry:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::CryptoProviderRegistry>(conn.GetTargetMem(),
                                                                            credentials.Uid);
    }
    break;

    case ipc::CtxID::RngCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateRng(conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "RngCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::Rng>(provider,
                                                                  conn.GetTargetMem(),
                                                                  std::move(svc));
    }
    break;

    case ipc::CtxID::HashFuncCtx:
    {
        svc::crypto::datastore::GetInstance().HashFunc.Add(conn.GetConnectionID());

        auto dataWrapper =
            svc::crypto::datastore::GetInstance().HashFunc.Get(conn.GetConnectionID());

        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateHashFunc(dataWrapper, ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "HashFuncCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::HashFunc>(provider,
                                                                       conn.GetTargetMem(),
                                                                       std::move(svc));
    }
    break;

    case ipc::CtxID::SignerCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateSigner(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "SignerCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::Signer>(provider,
                                                                     conn.GetTargetMem(),
                                                                     std::move(svc));
        break;
    }

    case ipc::CtxID::VerifierCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateVerifier(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "VerifierCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::Verifier>(provider,
                                                                       conn.GetTargetMem(),
                                                                       std::move(svc));
    }
    break;

    case ipc::CtxID::CryptoProvider:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateCryptoProvider(ksp);
        CRYP_CHECK_SVC(svc, "CryptoProvider")

        svcHandler = std::make_unique<svc::crypto::handlers::CryptoProvider>(provider,
                                                                             conn.GetTargetMem(),
                                                                             std::move(svc));
    }
    break;

    case ipc::CtxID::KeySlot:
    {
        svcHandler = std::make_unique<svc::crypto::handlers::KeySlot>(conn.GetTargetMem());
    }
    break;

    case ipc::CtxID::KeyDerivFuncCtx:
    {
        svc::crypto::datastore::GetInstance().Kdf.Add(conn.GetConnectionID());

        auto dataWrapper = svc::crypto::datastore::GetInstance().Kdf.Get(conn.GetConnectionID());

        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateKeyDerivFunc(dataWrapper, ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "KeyDerivFuncCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::KeyDerivFunc>(provider,
                                                                           conn.GetTargetMem(),
                                                                           std::move(svc));
    }
    break;

    case ipc::CtxID::KeyAgreeCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateKeyAgree(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "KeyAgreeCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::KeyAgree>(provider,
                                                                       conn.GetTargetMem(),
                                                                       std::move(svc));
    }
    break;

    case ipc::CtxID::BlockCipherCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateBlockCipher(ksp);
        CRYP_CHECK_SVC(svc, "BlockCipherCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::BlockCipher>(provider,
                                                                          conn.GetTargetMem(),
                                                                          std::move(svc));
    }
    break;

    case ipc::CtxID::StreamCipherCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateStreamCipher(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "StreamCipherCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::StreamCipher>(provider,
                                                                           conn.GetTargetMem(),
                                                                           std::move(svc));
    }
    break;

    case ipc::CtxID::KeyWrapperCtx:
    {
        svc::crypto::datastore::GetInstance().KeyWrapper.Add(conn.GetConnectionID());

        auto dataWrapper =
            svc::crypto::datastore::GetInstance().KeyWrapper.Get(conn.GetConnectionID());

        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateKeyWrapper(dataWrapper, ksp);
        CRYP_CHECK_SVC(svc, "KeyWrapperCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::KeyWrapper>(provider,
                                                                         conn.GetTargetMem(),
                                                                         std::move(svc));
    }
    break;

    case ipc::CtxID::EncryptorPublicCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateEncryptorPublic(ksp);
        CRYP_CHECK_SVC(svc, "EncryptorPublicCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::EncryptorPublic>(provider,
                                                                              conn.GetTargetMem(),
                                                                              std::move(svc));
    }
    break;

    case ipc::CtxID::DecryptorPrivateCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateDecryptorPrivate(ksp);
        CRYP_CHECK_SVC(svc, "DecryptorPrivateCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::DecryptorPrivate>(provider,
                                                                               conn.GetTargetMem(),
                                                                               std::move(svc));
    }
    break;

    case ipc::CtxID::MacCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateMac(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "MacCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::Mac>(provider,
                                                                  conn.GetTargetMem(),
                                                                  std::move(svc));
    }
    break;

    case ipc::CtxID::SigEncodeCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateSigEncode(ksp);
        CRYP_CHECK_SVC(svc, "SigEncodeCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::SigEncode>(provider,
                                                                        conn.GetTargetMem(),
                                                                        std::move(svc));
    }
    break;

    case ipc::CtxID::MsgRecoveryCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateMsgRecovery(ksp);
        CRYP_CHECK_SVC(svc, "MsgRecoveryCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::MsgRecovery>(provider,
                                                                          conn.GetTargetMem(),
                                                                          std::move(svc));
    }
    break;

    case ipc::CtxID::KeyEncapsulatorCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateKeyEncapsulator(ksp);
        CRYP_CHECK_SVC(svc, "KeyEncapsulatorCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::KeyEncapsulator>(provider,
                                                                              conn.GetTargetMem(),
                                                                              std::move(svc));
    }
    break;

    case ipc::CtxID::KeyDecapsulatorCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateKeyDecapsulator(ksp);
        CRYP_CHECK_SVC(svc, "KeyDecapsulatorCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::KeyDecapsulator>(provider,
                                                                              conn.GetTargetMem(),
                                                                              std::move(svc));
    }
    break;

    case ipc::CtxID::AuthCipherCtx:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateAuthCipher(ksp, conn.GetAlgId());
        CRYP_CHECK_SVC(svc, "AuthCipherCtx")

        svcHandler = std::make_unique<svc::crypto::handlers::AuthCipher>(provider,
                                                                         conn.GetTargetMem(),
                                                                         std::move(svc));
    }
    break;

    case ipc::CtxID::KeyStorageProvider:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::KeyStorageProvider>(conn.GetTargetMem(),
                                                                        credentials.Uid);
    }
    break;

    case ipc::CtxID::IoInterface:
    {
        svcHandler =
            std::make_unique<svc::crypto::handlers::IOInterface>(provider, conn.GetTargetMem());
    }
    break;

    case ipc::CtxID::CryptoObject:
    {
        const auto* factory = cpr.GetFactory(provider);
        CRYP_CHECK_PROVIDERS_FACTORY(factory);

        auto svc = factory->CreateCryptoProvider(ksp);
        CRYP_CHECK_SVC(svc, "CryptoProvider")

        svcHandler = std::make_unique<svc::crypto::handlers::CryptoObject>(provider,
                                                                           conn.GetTargetMem(),
                                                                           ksp,
                                                                           std::move(svc));
    }
    break;

    case ipc::CtxID::X509Provider:
    {
        auto containerFactoryResult =
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().Get(provider);

        svcHandler =
            std::make_unique<svc::crypto::handlers::X509Provider>(containerFactoryResult->get(),
                                                                  conn.GetTargetMem());
    }
    break;

    case ipc::CtxID::X509CertProvider:
    {
        auto containerFactoryResult =
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().Get(provider);

        svcHandler = std::make_unique<svc::crypto::handlers::Certificate>(
            containerFactoryResult->get(),
            conn.GetTargetMem(),
            svc::crypto::certstore::CertificateContainerFactory::GetInstance().GetHandleUtils());
    }
    break;

    default:
    {
        LOG_ERROR << "unknown ctxId" << static_cast<uint16_t>(conn.GetCtxId());
        return CryptoErrc::kUnsupported;
    }
    }

    // set handler
    {
		#pragma GCC diagnostic push
		#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"        //SEM: Disable warning; called from static function so while technically correct we can assume crypto-daemon ensures it's safe
        std::unique_lock<std::mutex> l{mHandlersMutex};
        static_cast<void>(mHandlers.emplace(conn.GetConnectionID(), std::move(svcHandler)));
		#pragma GCC diagnostic pop        
    }
    return CryptoErrc::kNoError;
}

// clang-format off
// Smart pointer "conn" is used as a parameter where the function does not affect lifetime
// coverity[autosar_cpp14_a8_4_11_violation] we do no intend to affect it's lifetime in this function.
void IpcConnectionHandler::HandleConnection(ipc::Connection::Uptr&& conn)
// clang-format on
{
    LOG_INFO << "client thread start";

    // get handler
    // clang-format off
    // Object "svcHandler" is unnecessarily allocated on heap.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive, svcHandler is not allocated here, it is already allocated - PWI 51870
    svc::crypto::handlers::Handler::Uptr svcHandler{};
    // clang-format on
    {
        std::unique_lock<std::mutex> l{mHandlersMutex};

        const auto connectId = conn->GetConnectionID();

        auto it = mHandlers.find(connectId);
        if (it != mHandlers.end())
        {
            LOG_INFO << "found handler data for" << connectId;

            svcHandler.reset(it->second.release());
            mHandlers.erase(it);
        }
    }

    while (true)
    {
        ipc::IPCRequest req{};
        size_t reqSize{sizeof(req)};
        if (!conn->Recv(&req, reqSize))
        {
            break;
        }

        LOG_INFO << "new request:"
                 << "ctxId:" << static_cast<uint16_t>(conn->GetCtxId())
                 << ipc::CtxIdToString(conn->GetCtxId())
                 << "reqId:" << static_cast<uint16_t>(req.reqId) << ipc::ReqID_toString(req.reqId);

        if (svcHandler == nullptr)
        {
            LOG_ERROR << "handler nullptr";
            return;
        }

        ipc::IPCReturnCode err{svcHandler->handleClientRequest(req)};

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

    LOG_INFO << "client thread stop";
}

} // namespace daemon
} // namespace crypto
} // namespace ara
