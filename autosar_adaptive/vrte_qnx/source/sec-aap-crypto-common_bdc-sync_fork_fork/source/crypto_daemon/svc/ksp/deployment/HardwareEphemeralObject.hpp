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

#ifndef KSP_DEPLOYMENT_HARDWAREEPHEMERALOBJECT_HPP
#define KSP_DEPLOYMENT_HARDWAREEPHEMERALOBJECT_HPP

#include "IpcCommonTypes.hpp"
#include "ara/core/map.h"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "ksp/deployment/HardwareEphemeralObjectManager.hpp"

#include <mutex>

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
class HardwareEphemeralObject : public IRuntimeObject
{
public:
    HardwareEphemeralObject();
    virtual ~HardwareEphemeralObject();

    HardwareEphemeralObject(const HardwareEphemeralObject&) = delete;
    HardwareEphemeralObject& operator=(const HardwareEphemeralObject&) = delete;
    HardwareEphemeralObject(HardwareEphemeralObject&&) = delete;
    HardwareEphemeralObject& operator=(HardwareEphemeralObject&&) = delete;

    ara::core::Result<void>
    AllocateRuntimeHandle(ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
                          size_t requiredSize) override;

    ara::core::Result<size_t> GetCapacityOfRuntimeHandle() const override;

    ara::core::Result<void> GetExportDataFromRuntimeHandle(RuntimeObjectType& exportData) override;
    ara::core::Result<void>
    GetPlainTextDataFromRuntimeHandle(RuntimeObjectType& plainTextData) override;
    ara::core::Result<void> ImportToRuntimeHandle(RuntimeObjectType importData) override;
    ara::core::Result<void> ClearRuntimeHandle() override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
    GetDataFromRuntimeHandle() override;

    ara::core::Result<IRuntimeObject::Sptr> DuplicateRuntimeHandle() override;
    ara::core::Result<void> CopyFromRuntimeHandle(
        IRuntimeObject::Sptr source,
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps) override;

    ara::core::Result<void> SetDataInRuntimeHandle(RuntimeObjectType& setData) override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
    GetContainerInfo() const override;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
    GetDataInfo() const override;

    ara::core::Result<IRuntimeObject::RuntimeData> GetFormattedDataFromRuntimeHandle(
        ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const override;

private:
    template<typename T>
    ara::core::Result<void>
    updateContainer(ksp::IKeyStorageProvider::CryptoObject updateData, T updateFunc);

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject> setupQueryData();

    std::size_t mContainerCapacity{0};

    // Material props expected for the returned object from container
    ksp::IKeyStorageProvider::CryptoObjectContainerProps mContainerInfo;

    // Only present if the mContainerInfo != to mContentInfo
    HardwareEphemeralObjectManager::HardwareHandle mAuxiliaryDataHandle{0};

    // Actual size of the data stored in the Handle
    std::size_t mContentSize{0};

    // If the source data is import data structure
    bool mIsContentImportData{false};

    // Actual props of the set info stored in allocated memory
    ksp::IKeyStorageProvider::CryptoObjectContainerProps mContentInfo;

    IRuntimeObject::RuntimeHandle mContent{nullptr};

    HardwareEphemeralObjectManager& mAuxiliaryDataManager;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
