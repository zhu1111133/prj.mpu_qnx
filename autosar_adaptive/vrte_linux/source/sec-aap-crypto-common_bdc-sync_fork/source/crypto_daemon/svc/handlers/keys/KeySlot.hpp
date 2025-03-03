#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYSLOT_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYSLOT_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{

///	@brief KeySlot class has methods to handle client request and return IPC code
/// @details keySlot handle ReqID if not match it return Unknown request
class KeySlot : public Handler
{
public:
    KeySlot(ara::crypto::ipc::CryptoDataType* shmObj);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode clear() const;
    ara::crypto::ipc::IPCReturnCode open() const;
    ara::crypto::ipc::IPCReturnCode decrementRefCount() const;
    ara::crypto::ipc::IPCReturnCode saveCopy() const;
    ara::crypto::ipc::IPCReturnCode getIsEmpty() const;
    ara::crypto::ipc::IPCReturnCode getContentProps() const;
    ara::crypto::ipc::IPCReturnCode getPrototypeProps() const;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
