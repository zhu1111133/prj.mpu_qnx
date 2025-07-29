//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef KSP_DEPLOYMENT_HARDWARERUNTIMEOBJECT_HPP
#define KSP_DEPLOYMENT_HARDWARERUNTIMEOBJECT_HPP

#include "ara/core/map.h"
#include "ksp/deployment/HeapRuntimeObject.hpp"

#include "providers/PersistentKeyStorage.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
class HardwareRuntimeObject : public HeapRuntimeObject
{
public:
    HardwareRuntimeObject();
    virtual ~HardwareRuntimeObject();

    HardwareRuntimeObject(const HardwareRuntimeObject&) = delete;
    HardwareRuntimeObject& operator=(const HardwareRuntimeObject&) = delete;
    HardwareRuntimeObject(HardwareRuntimeObject&&) = delete;
    HardwareRuntimeObject& operator=(HardwareRuntimeObject&&) = delete;

    ara::core::Result<void> GetExportDataFromRuntimeHandle(RuntimeObjectType& exportData) override;
    ara::core::Result<void>
    GetPlainTextDataFromRuntimeHandle(RuntimeObjectType& plainTextData) override;

private:
    providers::PersistentKeyStorage::Uptr getPersistentKeyManagerProvider(
        ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const;

    template<typename T>
    ara::core::Result<void> getDataFromProvider(RuntimeObjectType& data, T func);
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
