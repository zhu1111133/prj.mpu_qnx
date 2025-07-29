//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ksp/deployment/HeapRuntimeObject.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{

HeapRuntimeObject::~HeapRuntimeObject() = default;

auto HeapRuntimeObject::AllocateRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
    size_t requiredSize) -> ara::core::Result<void>
{
    return {};
}

ara::core::Result<size_t> HeapRuntimeObject::GetCapacityOfRuntimeHandle() const
{
    return ara::core::Result<size_t>::FromValue(mContainerCapacity);
}

ara::core::Result<void>
HeapRuntimeObject::GetExportDataFromRuntimeHandle(IRuntimeObject::RuntimeObjectType& exportData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HeapRuntimeObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HeapRuntimeObject::ImportToRuntimeHandle(RuntimeObjectType importData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HeapRuntimeObject::ClearRuntimeHandle()
{
    return {};
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HeapRuntimeObject::GetDataFromRuntimeHandle()
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<IRuntimeObject::Sptr> HeapRuntimeObject::DuplicateRuntimeHandle()
{
    return ara::core::Result<IRuntimeObject::Sptr>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<void> HeapRuntimeObject::CopyFromRuntimeHandle(
    IRuntimeObject::Sptr source,
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HeapRuntimeObject::SetDataInRuntimeHandle(RuntimeObjectType& setData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

// Priority on the base data
ara::core::Result<IRuntimeObject::RuntimeData>
HeapRuntimeObject::GetFormattedDataFromRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const
{
    return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
        ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HeapRuntimeObject::GetContainerInfo() const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        mContainerInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HeapRuntimeObject::GetDataInfo() const
{
    if (mContentSize > 0U)
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContentInfo);
    else
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContainerInfo);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
