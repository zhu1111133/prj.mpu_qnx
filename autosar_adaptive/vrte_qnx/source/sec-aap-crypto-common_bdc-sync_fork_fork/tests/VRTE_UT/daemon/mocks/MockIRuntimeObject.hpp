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

#ifndef DAEMON_MOCKS_MOCKIRUNTIMEOBJECT_HPP
#define DAEMON_MOCKS_MOCKIRUNTIMEOBJECT_HPP

#include <gmock/gmock.h>

#include "ksp/deployment/IRuntimeObject.hpp"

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

class MockIRuntimeObject : public IRuntimeObject
{
public:
    MockIRuntimeObject() = default;
    ~MockIRuntimeObject() = default;

    MOCK_METHOD(ara::core::Result<void>,
                AllocateRuntimeHandle,
                (ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
                 size_t requiredSize),
                (override));

    MOCK_METHOD(ara::core::Result<size_t>, GetCapacityOfRuntimeHandle, (), (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                GetExportDataFromRuntimeHandle,
                (RuntimeObjectType & exportData),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                GetPlainTextDataFromRuntimeHandle,
                (RuntimeObjectType & plainTextData),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportToRuntimeHandle,
                (RuntimeObjectType importData),
                (override));

    MOCK_METHOD(ara::core::Result<void>, ClearRuntimeHandle, (), (override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>,
                GetDataFromRuntimeHandle,
                (),
                (override));
    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>,
                GetDataInfo,
                (),
                (const override));

    MOCK_METHOD(ara::core::Result<IRuntimeObject::Sptr>,
                DuplicateRuntimeHandle,
                (),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                CopyFromRuntimeHandle,
                (IRuntimeObject::Sptr source,
                 ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceInfo),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                SetDataInRuntimeHandle,
                (RuntimeObjectType & setData),
                (override));

    MOCK_METHOD(ara::core::Result<RuntimeData>,
                GetFormattedDataFromRuntimeHandle,
                (ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat),
                (const override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>,
                GetContainerInfo,
                (),
                (const override));
};

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
