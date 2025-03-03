#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDERREGISTRY_HPP
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDERREGISTRY_HPP

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/AuthCipher.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{

class CryptoProviderRegistry : public Handler
{
public:
    CryptoProviderRegistry(ara::crypto::ipc::CryptoDataType* shmObj);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode getProviders() const;
};

} // namespace handlers
} // namespace crypto
} // namespace svc

#endif
