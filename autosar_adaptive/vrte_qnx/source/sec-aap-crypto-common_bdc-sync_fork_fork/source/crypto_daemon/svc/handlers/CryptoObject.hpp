/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOOBJECT_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_CRYPTOOBJECT_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/CryptoProvider.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
/// @brief CryptoObject class has methods to handle client request and return IPC code
/// @details Handle ReqID to retrieve the provider Id for a specific iSpec from configuration.
/// If not match it returns Unknown request.
/// @implements Handler
class CryptoObject : public Handler
{
public:
    /// @brief Ctor
    CryptoObject(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                 ara::crypto::ipc::CryptoDataType* shmObj,
                 ksp::IKeyStorageProvider& ksp,
                 providers::CryptoProvider::Uptr&& cp);

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    /// @brief local method used to call IKeyStorageProvider::DecrementRefCountCryptoObject
    /// @returns ara::crypto::ipc::IPCReturnCode result
    ara::crypto::ipc::IPCReturnCode decrementRefCount();
    /// @brief local method used to call IKeyStorageProvider::IncrementRefCountCryptoObject
    /// @returns ara::crypto::ipc::IPCReturnCode result
    ara::crypto::ipc::IPCReturnCode incrementRefCount();
    /// @brief local method used to call IKeyStorageProvider::SaveCryptoObject and
    /// IKeyStorageProvider:: GetIOInterfaceContentProps
    /// @returns ara::crypto::ipc::IPCReturnCode result
    ara::crypto::ipc::IPCReturnCode save();
    /// @brief local method used to get data and content properties of the object and export it
    /// @returns ara::crypto::ipc::IPCReturnCode result
    ara::crypto::ipc::IPCReturnCode exportPublicly() const;

    /// @brief instance of key storage provider
    ksp::IKeyStorageProvider& mKsp;

    /// @brief instance of crypto provider
    providers::CryptoProvider::Uptr mCp;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
