/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDERREGISTRY_HPP
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDERREGISTRY_HPP

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "ara/core/instance_specifier.h"
#include "providers/AuthCipher.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
/// @brief CryptoProviderRegistry class has methods to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration
/// @implements Handler
class CryptoProviderRegistry : public Handler
{
public:
    /// @brief Constructor
    CryptoProviderRegistry(ara::crypto::ipc::CryptoDataType* shmObj, uid_t peerUid);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief getter for crypto provider identifier
    /// @param iSpecify InstanceSpecifier instance
    /// @return ara::crypto::ipc::IPCReturnCode result for the specifier
    ara::crypto::ipc::IPCReturnCode
    getCryptoProviderId(const ara::core::InstanceSpecifier& iSpecify) const;

    /// @brief unique identifier
    uid_t mPeerUid;
};

} // namespace handlers
} // namespace crypto
} // namespace svc

#endif
