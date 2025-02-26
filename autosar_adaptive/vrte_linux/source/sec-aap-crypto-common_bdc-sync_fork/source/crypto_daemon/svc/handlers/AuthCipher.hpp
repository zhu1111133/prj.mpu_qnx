#ifndef CRYPTO_SERVICE_SVC_HANDLERS_AUTHCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_AUTHCIPHER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/AuthCipher.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class AuthCipher : public Handler
{
public:
    AuthCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
               ara::crypto::ipc::CryptoDataType* shmObj,
               providers::AuthCipher::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::AuthCipher::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
