/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_HANDLERS_IOINTERFACE_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_IOINTERFACE_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
/// @brief IOInterface class has methods to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration
/// @implements Handler
class IOInterface : public Handler
{
public:
    /// @brief IOInterface ctor
    using Handler ::Handler;

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief local method used to tell the API if IOI is valid or not
    ara::crypto::ipc::IPCReturnCode isValid() const;
    /// @brief local method used to decrement de reference count of the IOI handle
    ara::crypto::ipc::IPCReturnCode decrementRefCount() const;
};

} // namespace handlers
} // namespace crypto
} // namespace svc

#endif /* CRYPTO_SERVICE_SVC_HANDLERS_IOINTERFACE_HPP_ */
