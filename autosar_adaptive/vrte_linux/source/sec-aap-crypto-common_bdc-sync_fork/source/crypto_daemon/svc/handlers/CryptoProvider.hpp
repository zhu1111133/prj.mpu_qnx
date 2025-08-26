#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/CryptoProvider.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class CryptoProvider : public Handler
{
public:
    CryptoProvider(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   ara::crypto::ipc::CryptoDataType* shmObj,
                   providers::CryptoProvider::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode allocateVolatileContainer() const;
    ara::crypto::ipc::IPCReturnCode loadObject() const;
    ara::crypto::ipc::IPCReturnCode importSecuredObject() const;
    ara::crypto::ipc::IPCReturnCode exportSecuredObjectFromCO() const;
    ara::crypto::ipc::IPCReturnCode exportSecuredObjectFromIOI() const;
    ara::crypto::ipc::IPCReturnCode importPublicObject() const;
    ara::crypto::ipc::IPCReturnCode exportPublicObject() const;
    ara::crypto::ipc::IPCReturnCode sheLoadKey() const;

    providers::CryptoProvider::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
