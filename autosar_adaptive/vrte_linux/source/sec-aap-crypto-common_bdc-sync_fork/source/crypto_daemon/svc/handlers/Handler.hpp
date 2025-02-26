#ifndef CRYPTO_SERVICE_SVC_HANDLERS_HANDLER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_HANDLER_HPP_

#include <memory>

#include "IpcCommonTypes.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
///	@brief Interface class for handling client request
class Handler
{
public:
    using Uptr = std::unique_ptr<Handler>;

    Handler(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
            ara::crypto::ipc::CryptoDataType* shmObj):
        mServiceProvider{serviceProvider},
        mShmObj{shmObj} {};

    virtual ~Handler() = default;

    virtual ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) = 0;

protected:
    Handler(const Handler&) = default;
    Handler& operator=(const Handler&) = default;
    Handler(Handler&&) = default;
    Handler& operator=(Handler&&) = default;
    
    ara::crypto::ipc::crypto_providers::CryptoProviderId mServiceProvider{};
    ara::crypto::ipc::CryptoDataType* mShmObj{};
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
