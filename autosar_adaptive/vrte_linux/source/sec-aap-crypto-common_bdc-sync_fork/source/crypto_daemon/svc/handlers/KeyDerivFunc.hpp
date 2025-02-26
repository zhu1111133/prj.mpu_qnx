#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYDERIVFUNC_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYDERIVFUNC_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/KeyDerivFunc.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyDerivFunc : public Handler
{
public:
    KeyDerivFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 providers::KeyDerivFunc::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::KeyDerivFunc::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
