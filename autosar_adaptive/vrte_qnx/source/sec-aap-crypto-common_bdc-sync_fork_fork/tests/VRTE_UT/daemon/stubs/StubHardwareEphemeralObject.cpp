//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ksp/deployment/HardwareEphemeralObject.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
using namespace ara::crypto;

HardwareEphemeralObject::HardwareEphemeralObject():
    mAuxiliaryDataManager(HardwareEphemeralObjectManager::GetInstance())
{
}

HardwareEphemeralObject::~HardwareEphemeralObject()
{
}

ara::core::Result<void> HardwareEphemeralObject::AllocateRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
    size_t requiredSize)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

ara::core::Result<size_t> HardwareEphemeralObject::GetCapacityOfRuntimeHandle() const
{
    return ara::core::Result<size_t>::FromValue(mContainerCapacity);
}

ara::core::Result<void> HardwareEphemeralObject::GetExportDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& exportData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HardwareEphemeralObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void>
HardwareEphemeralObject::ImportToRuntimeHandle(IRuntimeObject::RuntimeObjectType importData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HardwareEphemeralObject::ClearRuntimeHandle()
{
    return {};
}

// Priority on the targetData
ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HardwareEphemeralObject::GetDataFromRuntimeHandle()
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<IRuntimeObject::Sptr> HardwareEphemeralObject::DuplicateRuntimeHandle()
{
    return ara::core::Result<IRuntimeObject::Sptr>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<void> HardwareEphemeralObject::CopyFromRuntimeHandle(
    IRuntimeObject::Sptr source,
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HardwareEphemeralObject::SetDataInRuntimeHandle(RuntimeObjectType& setData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

// Priority on the base data
ara::core::Result<IRuntimeObject::RuntimeData>
HardwareEphemeralObject::GetFormattedDataFromRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const
{
    return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
        ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HardwareEphemeralObject::GetContainerInfo() const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        mContainerInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HardwareEphemeralObject::GetDataInfo() const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        mContainerInfo);
}

template<typename T>
ara::core::Result<void>
HardwareEphemeralObject::updateContainer(ksp::IKeyStorageProvider::CryptoObject updateData,
                                         T updateFunc)
{
    return {};
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
