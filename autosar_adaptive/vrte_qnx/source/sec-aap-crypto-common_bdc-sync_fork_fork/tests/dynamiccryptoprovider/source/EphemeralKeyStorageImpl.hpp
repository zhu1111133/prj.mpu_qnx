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

#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_EPHEMERAL_KEY_STORAGE_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_EPHEMERAL_KEY_STORAGE_HPP_

#include "providers/EphemeralKeyStorage.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class EphemeralKeyStorageImpl : public providers::EphemeralKeyStorage
{
public:
    EphemeralKeyStorageImpl() = default;
    ~EphemeralKeyStorageImpl();

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CreateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                        const ksp::IKeyStorageProvider::CryptoObject& iSlotInputData,
                        std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CopyToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iDestinationSlotData,
                        const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                        std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> 
    DuplicateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ImportToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                          const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                          std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<void>
    Clear(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ExportKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const override;

private:
    ksp::IKeyStorageProvider::CryptoObject mEphemeralObj;
};
} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
