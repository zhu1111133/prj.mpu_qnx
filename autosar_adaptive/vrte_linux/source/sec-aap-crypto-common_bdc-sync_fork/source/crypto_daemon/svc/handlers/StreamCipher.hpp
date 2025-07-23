#ifndef CRYPTO_SERVICE_SVC_HANDLERS_STREAMCIPHER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_STREAMCIPHER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/StreamCipher.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class StreamCipher : public Handler
{
public:
    StreamCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 providers::StreamCipher::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::StreamCipher::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
