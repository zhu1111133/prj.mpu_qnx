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

#include "EphemeralKeyStorageImpl.hpp"
#include "util/CryptoLog.hpp"
namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
EphemeralKeyStorageImpl::~EphemeralKeyStorageImpl()
{
    LOG_INFO << "EphemeralKeyStorageImpl Destructor from Dynamic Provider";
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::CreateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                                             const ksp::IKeyStorageProvider::CryptoObject& iSlotInputData,
                                             std::uint32_t iUpdateCounter)
{
    static_cast<void>(iUpdateCounter);
    static_cast<void>(iSlotData);
    LOG_INFO << "EphemeralKeyStorageImpl::CreateEphemeralSlot from Dynamic Provider";

    mEphemeralObj.Props = iSlotInputData.Props;
    mEphemeralObj.Data = iSlotInputData.Data;
    ksp::IKeyStorageProvider::CryptoObject resultSlotInfo{};
	resultSlotInfo.Data.insert(resultSlotInfo.Data.end(), iSlotInputData.Data.begin(), iSlotInputData.Data.end()); //SEM: Removed direct assignment to avoid ::__builtin_memmove() on QNC 8.0/C++17 (raises 'error: argument 1 null')
   // resultSlotInfo.Data = iSlotInputData.Data;
    resultSlotInfo.Props = iSlotInputData.Props;
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(resultSlotInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::CopyToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iDestinationSlotData,
                                             const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                                             std::uint32_t iUpdateCounter)
{
    static_cast<void>(iUpdateCounter);
    static_cast<void>(iDestinationSlotData);
    LOG_INFO << "EphemeralKeyStorageImpl::CopyToEphemeralSlot from Dynamic Provider";
    mEphemeralObj.Props = iSourceSlotData.Props;
    mEphemeralObj.Data = iSourceSlotData.Data;
    ksp::IKeyStorageProvider::CryptoObject resultSlotInfo{};
   // resultSlotInfo.Data = iSourceSlotData.Data;
	resultSlotInfo.Data.insert(resultSlotInfo.Data.end(), iSourceSlotData.Data.begin(), iSourceSlotData.Data.end()); //SEM: Removed direct assignment to avoid ::__builtin_memmove() on QNC 8.0/C++17 (raises 'error: argument 1 null')
    resultSlotInfo.Props = iSourceSlotData.Props;
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(resultSlotInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::DuplicateEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData)
{
    LOG_INFO << "EphemeralKeyStorageImpl::DuplicateEphemeralSlot from Dynamic Provider";
    ksp::IKeyStorageProvider::CryptoObject oDuplicateSlotData{iSourceSlotData};
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oDuplicateSlotData);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::ImportToEphemeralSlot(const ksp::IKeyStorageProvider::CryptoObject& iSlotData,
                                               const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                                               std::uint32_t iUpdateCounter)
{
    static_cast<void>(iSlotData);
    static_cast<void>(iUpdateCounter);
    mEphemeralObj.Props = iImportData.Props;
    mEphemeralObj.Data = iImportData.Data;
    LOG_INFO << "EphemeralKeyStorageImpl::ImportToEphemeralSlot from Dynamic Provider";
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(iImportData);
}

ara::core::Result<void> EphemeralKeyStorageImpl::Clear(
    const svc::crypto::ksp::IKeyStorageProvider::CryptoObject& iSlotData)
{
    static_cast<void>(iSlotData);
    LOG_INFO << "EphemeralKeyStorageImpl::Clear from Dynamic Provider";
    mEphemeralObj.Data.clear();
    mEphemeralObj.Props = ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType{};
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::GetPlainTextKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    ksp::IKeyStorageProvider::CryptoObject oKeyValue;
   // oKeyValue.Data = mEphemeralObj.Data;
	oKeyValue.Data.insert(oKeyValue.Data.end(), mEphemeralObj.Data.begin(), mEphemeralObj.Data.end()); //SEM: Removed direct assignment to avoid ::__builtin_memmove() on QNC 8.0/C++17 (raises 'error: argument 1 null')
    oKeyValue.Props = mEphemeralObj.Props;
    oKeyValue.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::DER;
    LOG_INFO << "EphemeralKeyStorageImpl::GetPlainTextKey from Dynamic Provider";
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oKeyValue);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
EphemeralKeyStorageImpl::ExportKey(const ksp::IKeyStorageProvider::CryptoObject& iSlotData) const
{
    static_cast<void>(iSlotData);
    LOG_INFO << "EphemeralKeyStorageImpl::ExportKey from Dynamic Provider";
    ksp::IKeyStorageProvider::CryptoObject oExportData;
   // oExportData.Data = mEphemeralObj.Data;
	oExportData.Data.insert(oExportData.Data.end(), mEphemeralObj.Data.begin(), mEphemeralObj.Data.end()); //SEM: Removed direct assignment to avoid ::__builtin_memmove() on QNC 8.0/C++17 (raises 'error: argument 1 null')
    oExportData.Props = mEphemeralObj.Props;
    oExportData.Props.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::CUSTOM;
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(oExportData);
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
