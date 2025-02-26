/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
/// @brief StreamCipher class has methods to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration
/// @implements Handler
class StreamCipher : public Handler
{
public:
    /// @brief Constructor
    StreamCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 providers::StreamCipher::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief unique pointer to StreamCipher provider
    providers::StreamCipher::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
