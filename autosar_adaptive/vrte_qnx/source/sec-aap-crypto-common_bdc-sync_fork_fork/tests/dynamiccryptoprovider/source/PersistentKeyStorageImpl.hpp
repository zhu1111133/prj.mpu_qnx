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

#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_PERSISTENT_KEY_STORAGE_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_PERSISTENT_KEY_STORAGE_HPP_

#include "HardwareKeyStorageImpl.hpp"
#include "providers/PersistentKeyStorage.hpp"
namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class PersistentKeyStorageImpl : public providers::PersistentKeyStorage
{
public:
    using Uptr = std::unique_ptr<PersistentKeyStorageImpl>;
    PersistentKeyStorageImpl() = default;
    ~PersistentKeyStorageImpl() = default;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    UpdateKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                  const ksp::IKeyStorageProvider::CryptoObject& iSlotUpdateData,
                  std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    CopyToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                  const ksp::IKeyStorageProvider::CryptoObject& iSlotUpdateData,
                  std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ImportToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                    const ksp::IKeyStorageProvider::CryptoObject& iSlotUpdateData,
                    std::uint32_t iUpdateCounter = 0) override;

    ara::core::Result<bool> IsKeySlotEmpty(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const override;

    ara::core::Result<void> Clear(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
                    GetContentProps(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const override;

    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& input) const override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    ExportKey(const ksp::IKeyStorageProvider::CryptoObject& inputData) const override;

    ara::core::Result<std::uint32_t> GetUpdateCounter(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const override;

    static HardwareKeyStorageImpl mHardKeySlot;
};
} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
