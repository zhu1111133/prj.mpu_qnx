#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYSTORAGEPROVIDER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYSTORAGEPROVIDER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyStorageProvider : public Handler
{
public:
    KeyStorageProvider(ara::crypto::ipc::CryptoDataType* shmObj, uid_t peerUid);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode loadKeySlot();

    uid_t mPeerUid;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
