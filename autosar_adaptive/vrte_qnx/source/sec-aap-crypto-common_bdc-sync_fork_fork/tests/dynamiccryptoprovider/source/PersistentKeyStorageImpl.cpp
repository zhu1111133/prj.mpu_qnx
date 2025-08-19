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

#include "PersistentKeyStorageImpl.hpp"
#include "util/CryptoLog.hpp"
namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
HardwareKeyStorageImpl PersistentKeyStorageImpl::mHardKeySlot{};

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
PersistentKeyStorageImpl::UpdateKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                                        const ksp::IKeyStorageProvider::CryptoObject& iSlotUpdateData,
                                        std::uint32_t iUpdateCounter)
{
    static_cast<void>(iSlotData);
    static_cast<void>(iUpdateCounter);
    LOG_INFO << "PersistentKeyStorageImpl::UpdateKeySlot from Dynamic Provider";
    mHardKeySlot.setKeySlotContentProps(iSlotUpdateData.Props);
    mHardKeySlot.setKeySlotData(iSlotUpdateData.Data);
    mHardKeySlot.setKeySlotEmptyState(false);
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(iSlotData);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
PersistentKeyStorageImpl::CopyToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iDestinationSlotData,
                                        const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                                        std::uint32_t iUpdateCounter)
{
    static_cast<void>(iDestinationSlotData);
    static_cast<void>(iUpdateCounter);
    LOG_INFO << "PersistentKeyStorageImpl::CopyToKeySlot from Dynamic Provider";
    mHardKeySlot.setKeySlotContentProps(iSourceSlotData.Props);
    mHardKeySlot.setKeySlotData(iSourceSlotData.Data);
    mHardKeySlot.setKeySlotEmptyState(false);
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(iDestinationSlotData);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
PersistentKeyStorageImpl::ImportToKeySlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                                          const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                                          std::uint32_t iUpdateCounter)
{
    static_cast<void>(iSlotData);
    static_cast<void>(iUpdateCounter);
    LOG_INFO << "PersistentKeyStorageImpl::ImportToKeySlot from Dynamic Provider";
    mHardKeySlot.setKeySlotContentProps(iImportData.Props);
    mHardKeySlot.setKeySlotData(iImportData.Data);
    mHardKeySlot.setKeySlotEmptyState(false);
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(iSlotData);
}

ara::core::Result<bool>
PersistentKeyStorageImpl::IsKeySlotEmpty(
    const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    LOG_INFO << "PersistentKeyStorageImpl::IsKeySlotEmpty from Dynamic Provider";
    bool emptyStatus = mHardKeySlot.IsKeySlotEmpty();
    LOG_INFO << "Empty : " << emptyStatus;
    return ara::core::Result<bool>::FromValue(emptyStatus == true);
}

ara::core::Result<void>
PersistentKeyStorageImpl::Clear(const ksp::IKeyStorageProvider::CryptoObject& iSlotData)
{
    static_cast<void>(iSlotData);
    LOG_INFO << "PersistentKeyStorageImpl::Clear from Dynamic Provider";
    mHardKeySlot.clearKeySlotContent();
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
PersistentKeyStorageImpl::GetContentProps(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    LOG_INFO << "PersistentKeyStorageImpl::GetContentProps from Dynamic Provider";
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(iSlotData.Props);
}
    

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
PersistentKeyStorageImpl::GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    LOG_INFO << "PersistentKeyStorageImpl::GetPlainTextKey from Dynamic Provider";
    ksp::IKeyStorageProvider::CryptoObject oKeyValue;
    oKeyValue.Data = mHardKeySlot.getKeySlotData();
    oKeyValue.Props = mHardKeySlot.getKeySlotContentProps();
    oKeyValue.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oKeyValue);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
PersistentKeyStorageImpl::ExportKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    LOG_INFO << "PersistentKeyStorageImpl::ExportKey from Dynamic Provider";
    ksp::IKeyStorageProvider::CryptoObject oExportData;
    oExportData.Data = mHardKeySlot.getKeySlotData();
    oExportData.Props = mHardKeySlot.getKeySlotContentProps();
    oExportData.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oExportData);
}

ara::core::Result<std::uint32_t>
PersistentKeyStorageImpl::GetUpdateCounter(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    return ara::core::Result<std::uint32_t>::FromValue(0U);
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
