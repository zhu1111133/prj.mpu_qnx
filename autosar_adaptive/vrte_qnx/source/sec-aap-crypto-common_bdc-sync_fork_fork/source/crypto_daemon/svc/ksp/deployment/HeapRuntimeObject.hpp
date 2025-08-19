//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef KSP_RUNTIME_DEPLOYMENT_HEAP_HEAPRUNTIMEOBJECT_HPP
#define KSP_RUNTIME_DEPLOYMENT_HEAP_HEAPRUNTIMEOBJECT_HPP

#include "ksp/deployment/IRuntimeObject.hpp"
#include "ara/core/map.h"

#include <mutex>

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

class HeapRuntimeObject : public IRuntimeObject
{
public:

    HeapRuntimeObject() = default;
    virtual ~HeapRuntimeObject();

    
    HeapRuntimeObject(const HeapRuntimeObject&) = delete;
    HeapRuntimeObject& operator=(const HeapRuntimeObject&) = delete;
    HeapRuntimeObject(HeapRuntimeObject&&) = delete;
    HeapRuntimeObject& operator=(HeapRuntimeObject&&) = delete;

    ara::core::Result<void> AllocateRuntimeHandle(ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
                               size_t requiredSize) override;

    ara::core::Result<size_t> GetCapacityOfRuntimeHandle() const override;

    ara::core::Result<void> GetExportDataFromRuntimeHandle(RuntimeObjectType& exportData) override;
    ara::core::Result<void> GetPlainTextDataFromRuntimeHandle(RuntimeObjectType& plainTextData) override;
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

protected:

    std::size_t mContainerCapacity{0};

    // Material props expected for the returned object from container
    ksp::IKeyStorageProvider::CryptoObjectContainerProps mContainerInfo;

    // Only present if the mContentInfo != to mContainerInfo
    // IRuntimeObject::RuntimeData mAuxiliaryData;

    // Actual size of the data stored in the Handle
    std::size_t mContentSize{0};

    // Actual props of the set info stored in allocated memory
    ksp::IKeyStorageProvider::CryptoObjectContainerProps mContentInfo;

    // If the source data is import data structure
    bool mIsContentImportData{false};

    IRuntimeObject::RuntimeHandle mContent;

};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
