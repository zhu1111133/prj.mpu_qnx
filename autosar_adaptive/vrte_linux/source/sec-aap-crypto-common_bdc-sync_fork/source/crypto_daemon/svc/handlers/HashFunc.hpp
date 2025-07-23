#ifndef CRYPTO_SERVICE_SVC_HANDLERS_HASHFUNC_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_HASHFUNC_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/HashFunc.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class HashFunc : public Handler
{
public:
    HashFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
             ara::crypto::ipc::CryptoDataType* shmObj,
             providers::HashFunc::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::HashFunc::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
