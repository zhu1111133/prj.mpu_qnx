#ifndef CRYPTO_SERVICE_SVC_HANDLERS_MSGRECOVERY_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_MSGRECOVERY_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/MsgRecovery.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class MsgRecovery : public Handler
{
public:
    MsgRecovery(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                ara::crypto::ipc::CryptoDataType* shmObj,
                providers::MsgRecovery::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::MsgRecovery::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
