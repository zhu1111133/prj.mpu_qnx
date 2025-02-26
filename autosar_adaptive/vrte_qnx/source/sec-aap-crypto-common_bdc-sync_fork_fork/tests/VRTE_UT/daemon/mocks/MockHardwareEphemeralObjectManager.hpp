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

#ifndef DAEMON_MOCKS_MOCKHARDWAREEPHEMERALOBJECTMANAGER_HPP
#define DAEMON_MOCKS_MOCKHARDWAREEPHEMERALOBJECTMANAGER_HPP

#include <gmock/gmock.h>

#include "IpcCommonTypes.hpp"
#include "ara/core/map.h"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "ksp/deployment/HardwareEphemeralObjectManager.hpp"
#include "providers/EphemeralKeyStorage.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto::ksp;

class MockHardwareEphemeralObjectManager
{
public:
    using HardwareHandle = std::uint32_t;
    using RuntimeHandlerSptr = std::shared_ptr<providers::EphemeralKeyStorage>;
    using ObjectProps = ksp::IKeyStorageProvider::CryptoObjectContainerProps;

    static MockHardwareEphemeralObjectManager* mPtr;

    MockHardwareEphemeralObjectManager()
    {
        mPtr = this;
    }

    virtual ~MockHardwareEphemeralObjectManager()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(ara::core::Result<void>, DecrementReferenceCount, (HardwareHandle handle));

    MOCK_METHOD(ara::core::Result<void>, IncrementReferenceCount, (HardwareHandle handle));

    MOCK_METHOD(ara::core::Result<void>, ClearHardwareHandle, (HardwareHandle handle));

    MOCK_METHOD(ara::core::Result<RuntimeHandlerSptr>,
                GetDataHandler,
                (HardwareHandle handle),
                (const));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>,
                GetData,
                (HardwareHandle handle),
                (const));

    MOCK_METHOD(ara::core::Result<ObjectProps>, GetDataInfo, (HardwareHandle handle), (const));

    MOCK_METHOD(ara::core::Result<RuntimeHandlerSptr>,
                GetEphemeralKeyManager,
                (ara::crypto::ipc::crypto_providers::CryptoProviderId provider),
                (const));

    MOCK_METHOD(ara::core::Result<HardwareHandle>,
                InsertRuntimeHardwareData,
                (IRuntimeObject::RuntimeData ephemeralData,
                 ksp::IKeyStorageProvider::CryptoObjectContainerProps ephemeralDataInfo,
                 RuntimeHandlerSptr ephemeralDataHandler));
};

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
