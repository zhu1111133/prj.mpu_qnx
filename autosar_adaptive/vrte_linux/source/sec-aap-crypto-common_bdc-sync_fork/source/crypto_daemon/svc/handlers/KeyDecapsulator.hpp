#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYDECAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYDECAPSULATOR_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/KeyDecapsulator.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyDecapsulator : public Handler
{
public:
    KeyDecapsulator(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                    ara::crypto::ipc::CryptoDataType* shmObj,
                    providers::KeyDecapsulator::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::KeyDecapsulator::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
