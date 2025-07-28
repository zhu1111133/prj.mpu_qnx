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

#ifndef DAEMON_MOCKS_MOCKEPHEMERALKEYSTORAGE_HPP
#define DAEMON_MOCKS_MOCKEPHEMERALKEYSTORAGE_HPP

#include <gmock/gmock.h>

#include "IpcCommonTypes.hpp"
#include "ara/core/map.h"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "providers/EphemeralKeyStorage.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
using namespace ::testing;

class MockEphemeralKeyStorage : public EphemeralKeyStorage
{
public:
    using Uptr = std::unique_ptr<MockEphemeralKeyStorage>;

    MockEphemeralKeyStorage() = default;
    ~MockEphemeralKeyStorage() = default;

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                CreateEphemeralSlot,
                (const ksp::IKeyStorageProvider::CryptoObject & iSlotData,
                 const ksp::IKeyStorageProvider::CryptoObject& iSlotInputData,
                 std::uint32_t iUpdateCounter));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                CopyToEphemeralSlot,
                (const ksp::IKeyStorageProvider::CryptoObject & iDestinationSlotData,
                 const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData,
                 std::uint32_t iUpdateCounter));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                DuplicateEphemeralSlot,
                (const ksp::IKeyStorageProvider::CryptoObject& iSourceSlotData));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                ImportToEphemeralSlot,
                (const ksp::IKeyStorageProvider::CryptoObject & iSlotData,
                 const ksp::IKeyStorageProvider::CryptoObject& iImportData,
                 std::uint32_t iUpdateCounter));

    MOCK_METHOD(ara::core::Result<bool>,
                IsKeySlotEmpty,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData),
                (const));

    MOCK_METHOD(ara::core::Result<void>,
                Clear,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetContentProps,
                (const ksp::IKeyStorageProvider::CryptoObject & iSlotData),
                (const));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                GetPlainTextKey,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData),
                (const));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                ExportKey,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData),
                (const));
};

} // namespace test
} // namespace providers
} // namespace crypto
} // namespace svc

#endif // DAEMON_MOCKS_MOCKEPHEMERALKEYSTORAGE_HPP
