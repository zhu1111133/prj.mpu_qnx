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

#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_HARDWARE_KEY_STORAGE_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_HARDWARE_KEY_STORAGE_HPP_

#include "ara/crypto/keys/key_slot_prototype_props.h"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/PersistentKeyStorage.hpp"
namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class HardwareKeyStorageImpl
{
public:
    ~HardwareKeyStorageImpl() = default;
    HardwareKeyStorageImpl();
    void setKeySlotEmptyState(bool state);

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType getKeySlotContentProps();
    void setKeySlotContentProps(
        const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props);

    ksp::IKeyStorageProvider::CryptoObjectData getKeySlotData();
    void setKeySlotData(const ksp::IKeyStorageProvider::CryptoObjectData data);
    void clearKeySlotContent();
    bool IsKeySlotEmpty();

private:
    ksp::IKeyStorageProvider::CryptoObject mHardwareKeyStorage{};
    bool KeySlotEmptyState;
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
