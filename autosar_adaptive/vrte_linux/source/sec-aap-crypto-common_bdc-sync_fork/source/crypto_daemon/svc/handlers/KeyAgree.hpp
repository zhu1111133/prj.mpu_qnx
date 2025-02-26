#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYAGREE_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYAGREE_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/KeyAgree.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyAgree : public Handler
{
public:
    KeyAgree(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
             ara::crypto::ipc::CryptoDataType* shmObj,
             providers::KeyAgree::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::KeyAgree::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
