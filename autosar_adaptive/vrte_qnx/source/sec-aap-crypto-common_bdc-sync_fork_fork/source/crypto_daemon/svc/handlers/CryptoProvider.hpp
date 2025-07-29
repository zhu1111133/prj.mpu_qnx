/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDER_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOPROVIDER_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "providers/CryptoProvider.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
/// @brief CryptoProvider class has methods to handle client request and return IPC code
/// @details Handle ReqID. If not match it returns Unknown request.
/// @implements Handler
class CryptoProvider : public Handler
{
public:
    /// @brief Ctor
    CryptoProvider(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   ara::crypto::ipc::CryptoDataType* shmObj,
                   providers::CryptoProvider::Uptr&& svc);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief local method used to call providers::CryptoProvider::AllocateVolatileContainer
    ara::crypto::ipc::IPCReturnCode allocateVolatileContainer() const;
    /// @brief local method used to call providers::CryptoProvider::LoadObject
    ara::crypto::ipc::IPCReturnCode loadObject() const;
    /// @brief local method used to call providers::CryptoProvider::ImportSecuredObject
    ara::crypto::ipc::IPCReturnCode importSecuredObject() const;
    /// @brief local method used to call providers::CryptoProvider::ExportSecuredObjectFromCO
    ara::crypto::ipc::IPCReturnCode exportSecuredObjectFromCO() const;
    /// @brief local method used to call providers::CryptoProvider::ExportSecuredObjectFromIOI
    ara::crypto::ipc::IPCReturnCode exportSecuredObjectFromIOI() const;
    /// @brief local method used to call providers::CryptoProvider::ImportPublicObject
    ara::crypto::ipc::IPCReturnCode importPublicObject() const;
    /// @brief local method used to call providers::CryptoProvider::ExportPublicObject
    ara::crypto::ipc::IPCReturnCode exportPublicObject() const;
    /// @brief local method used to call providers::CryptoProvider::SheLoadKey
    ara::crypto::ipc::IPCReturnCode sheLoadKey() const;
    /// @brief local method used to call providers::CryptoProvider::isDefaultRngSupported
    ara::crypto::ipc::IPCReturnCode isDefaultRngSupported() const;
    /// @brief local method used to call providers::CryptoProvider::GetProviderId
    ara::crypto::ipc::IPCReturnCode getProviderId() const;

    /// @brief unique pointer to providers::CryptoProvider
    providers::CryptoProvider::Uptr mSvc;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
