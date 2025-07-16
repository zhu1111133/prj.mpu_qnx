#ifndef CRYPTO_SERVICE_SVC_HANDLERS_SIGNER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_SIGNER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/Signer.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class Signer : public Handler
{
public:
    Signer(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
           ara::crypto::ipc::CryptoDataType* shmObj,
           providers::Signer::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::Signer::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
