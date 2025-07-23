/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_HANDLERS_HANDLER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_HANDLER_HPP_

#include <memory>
#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
/// @brief Handler class has method to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration
class Handler
{
public:
    /// @brief unique pointer to Handler
    using Uptr = std::unique_ptr<Handler>;

    /// @brief Constructor
    Handler(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
            ara::crypto::ipc::CryptoDataType* shmObj):
        mServiceProvider{serviceProvider},
        mShmObj{shmObj} {};

    /// @brief Destructor
    virtual ~Handler() = default;

    /// @brief Handle ipc::IPCRequest sent by the IpcConnectionHandler
    /// @param[in] req ipc request
    /// @return ara::crypto::ipc::IPCReturnCode result for the ipc request
    virtual ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) = 0;

protected:
    /// @brief Copy-constructor
    Handler(const Handler&) = default;
    /// @brief Assignment operator
    Handler& operator=(const Handler&) = default;
    /// @brief Move-constructor
    Handler(Handler&&) = default;
    /// @brief Move assignment operator
    Handler& operator=(Handler&&) = default;

    /// @brief crypto provider identifier
    ara::crypto::ipc::crypto_providers::CryptoProviderId mServiceProvider{};
    /// @brief crypto object type
    ara::crypto::ipc::CryptoDataType* mShmObj{};
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
