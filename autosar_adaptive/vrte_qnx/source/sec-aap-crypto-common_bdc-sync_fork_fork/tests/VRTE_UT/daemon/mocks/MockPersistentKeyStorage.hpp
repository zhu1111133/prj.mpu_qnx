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

#ifndef MOCK_PERSISTENT_KEY_STORAGE_HPP_
#define MOCK_PERSISTENT_KEY_STORAGE_HPP_

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "providers/PersistentKeyStorage.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
using namespace ::testing;
class MockPersistentKeyStorage : public PersistentKeyStorage
{
public:
    MockPersistentKeyStorage()
    {
        // set default return values
        ON_CALL(*this, UpdateKeySlot).WillByDefault(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
        ON_CALL(*this, CopyToKeySlot).WillByDefault(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
        ON_CALL(*this, ImportToKeySlot).WillByDefault(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
        ON_CALL(*this, IsKeySlotEmpty)
            .WillByDefault(Return(ara::core::Result<bool>::FromValue(true)));
        ON_CALL(*this, Clear).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, GetContentProps)
            .WillByDefault(
                Return(ara::core::Result<ksp::IKeyStorageProvider::
                                             CryptoMaterialContentPropertiesType>::FromValue({})));
        ON_CALL(*this, GetPlainTextKey).WillByDefault(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
        ON_CALL(*this, ExportKey).WillByDefault(
            Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue({})));
        ON_CALL(*this, GetUpdateCounter).WillByDefault(
            Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    }
    ~MockPersistentKeyStorage() = default;

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                UpdateKeySlot,
                (const ksp::IKeyStorageProvider::CryptoObject&, const ksp::IKeyStorageProvider::CryptoObject&, std::uint32_t),
                (override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                CopyToKeySlot,
                (const ksp::IKeyStorageProvider::CryptoObject&, const ksp::IKeyStorageProvider::CryptoObject&, std::uint32_t),
                (override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                ImportToKeySlot,
                (const ksp::IKeyStorageProvider::CryptoObject&, const ksp::IKeyStorageProvider::CryptoObject&, std::uint32_t),
                (override));

    MOCK_METHOD(ara::core::Result<bool>,
                IsKeySlotEmpty,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                Clear,
                (const ksp::IKeyStorageProvider::CryptoObject&),
                (override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetContentProps,
                (const ksp::IKeyStorageProvider::CryptoObject&),
                (const, override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                GetPlainTextKey,
                (const ksp::IKeyStorageProvider::CryptoObject&),
                (const, override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                ExportKey,
                (const ksp::IKeyStorageProvider::CryptoObject&),
                (const, override));

    MOCK_METHOD(ara::core::Result<std::uint32_t>,
                GetUpdateCounter,
                (const ksp::IKeyStorageProvider::CryptoObject& iSlotData),
                (const, override));
};
} // namespace test
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
