#ifndef CRYPTO_SERVICE_SVC_HANDLERS_VERIFIER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_VERIFIER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/Verifier.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class Verifier : public Handler
{
public:
    Verifier(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
             ara::crypto::ipc::CryptoDataType* shmObj,
             svc::crypto::providers::Verifier::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    svc::crypto::providers::Verifier::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
