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

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_EPHEMERAL_KEYSTORAGE_HPP
#define CRYPTO_SERVICE_SVC_PROVIDERS_EPHEMERAL_KEYSTORAGE_HPP

#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
class EphemeralKeyStorage
{
public:
    using Uptr = std::unique_ptr<EphemeralKeyStorage>;

    virtual ~EphemeralKeyStorage() = default;

    /// @brief Creates an ephemeral slot/object with the underlying provider
    /// @param iSlotData Holds the metadata to identify the created object
    /// @param iSlotInputData Input data on which the object is created
    /// @param iUpdateCounter [optional] if update counter is stored
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CreateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                        const ksp::IKeyStorageProvider::CryptoObject& iSlotInputData,
                        std::uint32_t iUpdateCounter = 0) = 0;

    /// @brief Copies the ephemeral data from one ephemeral slot/object to another.
    /// @param iDestinationSlotData Identifies the destination slot/object
    /// @param iSourceSlotData Identifies the source slot/object
    /// @param iUpdateCounter [optional] if update counter is stored
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CopyToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iDestinationSlotData,
                        const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                        std::uint32_t iUpdateCounter = 0) = 0;

    /// @brief Duplicates an existing ephemeral slot/object
    /// @param iSourceSlotData Identifies the source slot/object
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    DuplicateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData) = 0;

    /// @brief Import data to Ephemeral slot/object.
    /// @param iSlotData Identifies the destination slot/object to which data is imported
    /// @param iImportData Import data in a format supported by the underlying provider
    /// @param iUpdateCounter [optional] if update counter is stored
    /// @return Result<CryptoObject>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ImportToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                          const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                          std::uint32_t iUpdateCounter = 0) = 0;

    /// @brief Clears the data from the ephemeral slot/object
    /// @param iSlotData Identifies the slot
    /// @return Result<void>
    virtual ara::core::Result<void>
    Clear(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) = 0;

    /// @brief Function retrieves the plain text key value
    /// @param iSlotData
    /// @return Result<plaintextkey|error>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const = 0;

    /// @brief Export the key in a secured way required by the respective provider
    /// @param iSlotData
    /// @return Result<exportedkey|error>
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ExportKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const = 0;
};
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // CRYPTO_SERVICE_SVC_PROVIDERS_EPHEMERAL_KEYSTORAGE_HPP
