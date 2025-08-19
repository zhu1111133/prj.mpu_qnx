#ifndef CRYPTO_SERVICE_SVC_HANDLERS_RNG_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_RNG_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/Rng.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class Rng : public Handler
{
public:
    Rng(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
        ara::crypto::ipc::CryptoDataType* shmObj,
        providers::Rng::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::Rng::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
