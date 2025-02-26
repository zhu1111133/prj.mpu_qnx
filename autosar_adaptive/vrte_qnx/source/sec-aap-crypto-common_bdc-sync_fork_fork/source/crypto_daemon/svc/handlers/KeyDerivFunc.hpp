/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
/// @brief KeyDerivFunc class has methods to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration
/// @implements Handler
class KeyDerivFunc : public Handler
{
public:
    /// @brief Constructor
    KeyDerivFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 providers::KeyDerivFunc::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief unique pointer to KeyDerivFunc provider
    providers::KeyDerivFunc::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
