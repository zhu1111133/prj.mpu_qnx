#include "handlers/AuthCipher.hpp"
#include "handlers/BlockCipher.hpp"
#include "handlers/CryptoObject.hpp"
#include "handlers/CryptoProvider.hpp"
#include "handlers/CryptoProviderRegistry.hpp"
#include "handlers/DecryptorPrivate.hpp"
#include "handlers/EncryptorPublic.hpp"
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

#include "CryptoLog.hpp"

using namespace ara::crypto::ipc;

namespace svc
{
namespace crypto
{
namespace handlers
{
AuthCipher::AuthCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                       CryptoDataType* shmObj,
                       providers::AuthCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode AuthCipher::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

Rng::Rng(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
         CryptoDataType* shmObj,
         providers::Rng::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode Rng::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

CryptoProviderRegistry::CryptoProviderRegistry(CryptoDataType* shmObj):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj}
{
}

IPCReturnCode CryptoProviderRegistry::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

Certificate::Certificate(certstore::ICertificateContainer& container,
                         CryptoDataType* shmObj,
                         const certstore::ICertificateIOIHandleIdUtils& ioiUtils):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mCertContainerRef(container),
    mIOIUtils{ioiUtils}
{
}

IPCReturnCode Certificate::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

X509Provider::X509Provider(certstore::ICertificateContainer& container, CryptoDataType* shmObj):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mCertContainerRef(container)
{
}

IPCReturnCode X509Provider::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

CryptoObject::CryptoObject(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           CryptoDataType* shmObj,
                           keystore::IKeyStorageProvider& ksp):
    Handler{serviceProvider, shmObj},
    mKsp{ksp}
{
}

IPCReturnCode CryptoObject::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

IOInterface::IOInterface(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         CryptoDataType* shmObj):
    Handler{serviceProvider, shmObj}
{
}

IPCReturnCode IOInterface::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyStorageProvider::KeyStorageProvider(CryptoDataType* shmObj, uid_t peerUid):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mPeerUid{peerUid}
{
}

IPCReturnCode KeyStorageProvider::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeySlot::KeySlot(CryptoDataType* shmObj): Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj}
{
}

IPCReturnCode KeySlot::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyDecapsulator::KeyDecapsulator(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                                 CryptoDataType* shmObj,
                                 providers::KeyDecapsulator::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode KeyDecapsulator::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyEncapsulator::KeyEncapsulator(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                                 CryptoDataType* shmObj,
                                 providers::KeyEncapsulator::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode KeyEncapsulator::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

MsgRecovery::MsgRecovery(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         CryptoDataType* shmObj,
                         providers::MsgRecovery::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode MsgRecovery::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

SigEncode::SigEncode(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                     CryptoDataType* shmObj,
                     providers::SigEncode::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode SigEncode::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

Mac::Mac(crypto_providers::CryptoProviderId serviceProvider, CryptoDataType* shmObj, providers::Mac::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode Mac::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

DecryptorPrivate::DecryptorPrivate(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                                   CryptoDataType* shmObj,
                                   providers::DecryptorPrivate::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode DecryptorPrivate::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}
EncryptorPublic::EncryptorPublic(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                                 CryptoDataType* shmObj,
                                 providers::EncryptorPublic::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode EncryptorPublic::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyWrapper::KeyWrapper(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                       CryptoDataType* shmObj,
                       providers::KeyWrapper::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode KeyWrapper::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

StreamCipher::StreamCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           CryptoDataType* shmObj,
                           providers::StreamCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode StreamCipher::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

BlockCipher::BlockCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         CryptoDataType* shmObj,
                         providers::BlockCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode BlockCipher::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

Signer::Signer(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
               CryptoDataType* shmObj,
               providers::Signer::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode Signer::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

Verifier::Verifier(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   CryptoDataType* shmObj,
                   svc::crypto::providers::Verifier::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode Verifier::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyAgree::KeyAgree(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   CryptoDataType* shmObj,
                   providers::KeyAgree::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode KeyAgree::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

KeyDerivFunc::KeyDerivFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           CryptoDataType* shmObj,
                           providers::KeyDerivFunc::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode KeyDerivFunc::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

CryptoProvider::CryptoProvider(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                               CryptoDataType* shmObj,
                               providers::CryptoProvider::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode CryptoProvider::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

HashFunc::HashFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   CryptoDataType* shmObj,
                   providers::HashFunc::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

IPCReturnCode HashFunc::handleClientRequest(const IPCRequest req)
{
    return IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
