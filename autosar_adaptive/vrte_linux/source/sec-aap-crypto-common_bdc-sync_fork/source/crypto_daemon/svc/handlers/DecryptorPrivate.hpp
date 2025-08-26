#ifndef CRYPTO_SERVICE_SVC_HANDLERS_DECRYPTORPRIVATE_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_DECRYPTORPRIVATE_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/DecryptorPrivate.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class DecryptorPrivate : public Handler
{
public:
    DecryptorPrivate(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                     ara::crypto::ipc::CryptoDataType* shmObj,
                     providers::DecryptorPrivate::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::DecryptorPrivate::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
