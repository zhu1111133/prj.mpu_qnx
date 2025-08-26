#ifndef CRYPTO_SERVICE_SVC_HANDLERS_ENCRYPTORPUBLIC_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_ENCRYPTORPUBLIC_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/EncryptorPublic.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class EncryptorPublic : public Handler
{
public:
    EncryptorPublic(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                    ara::crypto::ipc::CryptoDataType* shmObj,
                    providers::EncryptorPublic::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::EncryptorPublic::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
