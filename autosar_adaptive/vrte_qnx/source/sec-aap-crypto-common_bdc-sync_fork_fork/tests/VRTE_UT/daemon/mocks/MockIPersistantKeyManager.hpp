#ifndef DAEMON_MOCKS_MOCKIPERSISTANTKEYMANAGER_HPP
#define DAEMON_MOCKS_MOCKIPERSISTANTKEYMANAGER_HPP

#include <gmock/gmock.h>

#include "ksp/deployment/IPersistantKeyManager.hpp"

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

class MockIPersistantKeyManager : public IPersistantKeyManager
{
public:
    MockIPersistantKeyManager() = default;
    ~MockIPersistantKeyManager() = default;

    MOCK_METHOD(ara::core::Result<void>,
                UpdateKeySlot,
                (ksp::KeySlotId keyslotId,
                 ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                 ksp::CryptoObjectHandleType& keyHandle,
                 bool isExportable,
                 std::uint32_t updateCounter),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                CopyToKeySlot,
                (ksp::KeySlotId keyslotId,
                 ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                 ksp::CryptoObjectHandleType& copyHandle,
                 bool isExportable,
                 std::uint32_t updateCounter),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportKey,
                (ksp::KeySlotId keyslotId,
                 ksp::IRuntimeKeyContainer::Sptr runtimeKeyContainer,
                 ksp::CryptoObjectHandleType& importHandle,
                 bool isExportable,
                 std::uint32_t updateCounter),
                (override));

    MOCK_METHOD(ara::core::Result<bool>,
                IsKeySlotEmpty,
                (ksp::KeySlotId keyslotId),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>, Clear, (ksp::KeySlotId keySlotId), (override));

    MOCK_METHOD(
        ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
        GetContentProps,
        (ksp::KeySlotId keyslotId),
        (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                GetCryptoMaterial,
                (ksp::KeySlotId keyslotId, std::uint8_t* buffer, std::size_t bufferSize),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                GetPlainTextKey,
                (ksp::KeySlotId keyslotId,
                 ksp::IKeyStorageProvider::CryptoObject& plainTextObject),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                ExportKey,
                (ksp::KeySlotId keyslotId,
                 ksp::IKeyStorageProvider::CryptoObject& exportObject),
                (const, override));

    MOCK_METHOD(ara::core::Result<const std::uint32_t>,
                GetUpdateCounter,
                (const ksp::KeySlotId keyslotId),
                (const, override));
};

} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
