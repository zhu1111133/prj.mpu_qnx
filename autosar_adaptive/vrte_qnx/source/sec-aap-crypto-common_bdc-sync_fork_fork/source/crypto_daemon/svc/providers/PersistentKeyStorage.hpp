//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_PERSISTENT_KEYSTORAGE_HPP
#define CRYPTO_SERVICE_SVC_PROVIDERS_PERSISTENT_KEYSTORAGE_HPP

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class PersistentKeyStorage
{
public:
    using Uptr = std::unique_ptr<PersistentKeyStorage>;

    PersistentKeyStorage() = default;
    virtual ~PersistentKeyStorage() = default;

    /// @brief The keyslot is updated with the data identified by the iSlotUpdateData
    ///        The destination slot is identified by ioSlotData and any exiting data
    ///        present in the slot will be cleared
    /// @param iSlotData
    /// @param iSlotUpdateData
    /// @param iUpdateCounter
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    UpdateKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                  const ksp::IKeyStorageProvider::CryptoObject& iSlotUpdateData,
                  std::uint32_t iUpdateCounter = 0) = 0;

    /// @brief The data present in one keyslot is copied to another keyslot
    /// @param iDestinationSlotData
    /// @param iSourceSlotData
    /// @param iUpdateCounter
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CopyToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iDestinationSlotData,
                  const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                  std::uint32_t iUpdateCounter = 0) = 0;

    /// @brief The function does key import to a key slot identified by the ioSlotData. The import
    ///         data is predefined data structure defined by the provider for securely importing the
    ///         key to Hardware
    /// @param iSlotData
    /// @param iImportData
    /// @param iUpdateCounter
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ImportToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                    const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                    std::uint32_t iUpdateCounter = 0) = 0;

    virtual ara::core::Result<bool>
    IsKeySlotEmpty(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const = 0;

    virtual ara::core::Result<void>
    Clear(const ksp::IKeyStorageProvider::CryptoObject& inputData) = 0;

    /// @brief The content props managed by keystorage provider is updated if needed
    ///        by the underlying provider.
    /// @param ioSlotData
    /// @return Result<CryptoMaterialContentProperties>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const = 0;

    /// @brief Function retrieves the plain text key value
    /// @param iSlotData
    /// @return Result<plaintextkey|error>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& input) const = 0;

    /// @brief Export the key in a secured way required by the respective provider
    /// @param iSlotData
    /// @return Result<exportedkey|error>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ExportKey(const ksp::IKeyStorageProvider::CryptoObject& inputData) const = 0;

    /// @brief Export the update counter
    /// @param iSlotData
    /// @return Result<updatecounter>
    virtual ara::core::Result<std::uint32_t>
    GetUpdateCounter(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const = 0;

protected:
    PersistentKeyStorage(const PersistentKeyStorage&) = default;
    PersistentKeyStorage& operator=(const PersistentKeyStorage&) = default;
    PersistentKeyStorage(PersistentKeyStorage&&) = default;
    PersistentKeyStorage& operator=(PersistentKeyStorage&&) = default;
};
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SVC_PROVIDERS_PERSISTENT_KEYSTORAGE_HPP
