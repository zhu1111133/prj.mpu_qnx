#ifndef CRYPTO_SERVICE_SVC_HANDLERS_KEYENCAPSULATOR_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_KEYENCAPSULATOR_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/KeyEncapsulator.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class KeyEncapsulator : public Handler
{
public:
    KeyEncapsulator(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                    ara::crypto::ipc::CryptoDataType* shmObj,
                    providers::KeyEncapsulator::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    providers::KeyEncapsulator::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
