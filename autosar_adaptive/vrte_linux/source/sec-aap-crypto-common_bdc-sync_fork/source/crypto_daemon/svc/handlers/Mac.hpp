#ifndef CRYPTO_SERVICE_SVC_HANDLERS_MAC_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_MAC_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/Mac.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class Mac : public Handler
{
public:
    Mac(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
        ara::crypto::ipc::CryptoDataType* shmObj,
        providers::Mac::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::Mac::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
