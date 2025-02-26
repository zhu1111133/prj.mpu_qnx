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

#include "ksp/deployment/HardwareRuntimeObject.hpp"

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

HardwareRuntimeObject::HardwareRuntimeObject() = default;
HardwareRuntimeObject::~HardwareRuntimeObject() = default;

ara::core::Result<void> HardwareRuntimeObject::GetExportDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& exportData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

ara::core::Result<void> HardwareRuntimeObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
}

providers::PersistentKeyStorage::Uptr HardwareRuntimeObject::getPersistentKeyManagerProvider(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    return nullptr;
}

template<typename T>
ara::core::Result<void> HardwareRuntimeObject::getDataFromProvider(RuntimeObjectType& data, T func)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
