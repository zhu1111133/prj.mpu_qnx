#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYWRAPPER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYWRAPPER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/KeyWrapper.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyWrapper : public Handler
{
public:
    KeyWrapper(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
               ara::crypto::ipc::CryptoDataType* shmObj,
               providers::KeyWrapper::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::KeyWrapper::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
