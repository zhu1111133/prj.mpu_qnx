/*
 * IOInterface.hpp
 *
 *  Created on: Aug 27, 2021
 *      Author: silvi
 */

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
class IOInterface : public Handler
{
public:
    IOInterface(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                ara::crypto::ipc::CryptoDataType* shmObj);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode isValid() const;
    ara::crypto::ipc::IPCReturnCode decrementRefCount() const; 
};

} // namespace handlers
} // namespace crypto
} // namespace svc

#endif /* CRYPTO_SERVICE_SVC_HANDLERS_IOINTERFACE_HPP_ */
