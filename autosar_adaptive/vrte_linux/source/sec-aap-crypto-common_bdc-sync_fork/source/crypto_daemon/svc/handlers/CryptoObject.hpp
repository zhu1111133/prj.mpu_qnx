#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOOBJECT_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOOBJECT_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class CryptoObject : public Handler
{
public:
    CryptoObject(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 keystore::IKeyStorageProvider& ksp);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode decrementRefCount();
    ara::crypto::ipc::IPCReturnCode incrementRefCount();
    ara::crypto::ipc::IPCReturnCode save();
    ara::crypto::ipc::IPCReturnCode exportPublicly() const;

    keystore::IKeyStorageProvider& mKsp;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
