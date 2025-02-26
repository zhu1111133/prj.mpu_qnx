#include "HardwareKeyStorageImpl.hpp"
#include "util/CryptoLog.hpp"
namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
HardwareKeyStorageImpl::HardwareKeyStorageImpl()
{
    KeySlotEmptyState = true;
}

void HardwareKeyStorageImpl::setKeySlotEmptyState(bool state)
{
    KeySlotEmptyState = state;
    LOG_INFO << "setKeySlotEmptyState :" << KeySlotEmptyState;
}

ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType
HardwareKeyStorageImpl::getKeySlotContentProps()
{
    return mHardwareKeyStorage.Props;
}

void HardwareKeyStorageImpl::setKeySlotContentProps(
    const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType props)
{
    mHardwareKeyStorage.Props = props;
}

ksp::IKeyStorageProvider::CryptoObjectData HardwareKeyStorageImpl::getKeySlotData()
{
    return mHardwareKeyStorage.Data;
}

void HardwareKeyStorageImpl::setKeySlotData(
    const ksp::IKeyStorageProvider::CryptoObjectData data)
{
    mHardwareKeyStorage.Data = data;
}

bool HardwareKeyStorageImpl::IsKeySlotEmpty()
{
    return KeySlotEmptyState;
}

void HardwareKeyStorageImpl::clearKeySlotContent()
{
    KeySlotEmptyState = true;
    mHardwareKeyStorage.Data.clear();
    mHardwareKeyStorage.Props =
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType{};
}
} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
