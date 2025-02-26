#ifndef DAEMON_MOCKS_MOCKIRUNTIMEKEYCONTAINER_HPP
#define DAEMON_MOCKS_MOCKIRUNTIMEKEYCONTAINER_HPP

#include <gmock/gmock.h>

#include "ksp/IRuntimeKeyContainer.hpp"

#include "AraCoreResultHelper.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace test
{

using namespace ::testing;
using namespace svc::crypto::test;

class MockIRuntimeKeyContainer : public IRuntimeKeyContainer
{
public:
    MockIRuntimeKeyContainer()
    {
        // set default return values
        ON_CALL(*this, Insert)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, DuplicateElement)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetData)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, FindPublicKey)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, AllocateElement)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, SetKeyObjectData)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, CopyElement)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, MarkElementReadOnly)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, IsElementReadOnly)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, IncrementRefCount)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, DecrementRefCount)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetPayloadCapacity)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, IsElementEmpty)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetContentProps)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetCryptoObject)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetExportData)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, GetPlainTextData)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, ImportData)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
    }

    MOCK_METHOD(ara::core::Result<ResourceId>,
                Insert,
                (const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                 const std::uint8_t* keyData,
                 size_t keyDataSize,
                 bool isReadOnly),
                (override));

    MOCK_METHOD(ara::core::Result<ResourceId>,
                DuplicateElement,
                (ResourceId resourceId, bool isReadOnly),
                (override));

    MOCK_METHOD(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>,
                GetData,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ResourceId>,
                FindPublicKey,
                (ResourceId privKeyResourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ResourceId>,
                AllocateElement,
                (const IKeyStorageProvider::CryptoObjectContainerProps& props, size_t len),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                SetKeyObjectData,
                (ResourceId resourceId,
                 const IKeyStorageProvider::CryptoMaterialContentPropertiesType& props,
                 const std::uint8_t* v, size_t len),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                CopyElement,
                (ResourceId destResourceId, ResourceId srcResourceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>, Clear, (ResourceId resourceId), (override));

    MOCK_METHOD(ara::core::Result<void>, MarkElementReadOnly, (ResourceId resourceId), (override));

    MOCK_METHOD(ara::core::Result<bool>,
                IsElementReadOnly,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<void>, IncrementRefCount, (ResourceId resourceId), (override));

    MOCK_METHOD(ara::core::Result<void>, DecrementRefCount, (ResourceId resourceId), (override));

    MOCK_METHOD(ara::core::Result<std::size_t>,
                GetPayloadCapacity,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<bool>,
                IsElementEmpty,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>,
                GetContentProps,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<const ksp::IKeyStorageProvider::CryptoObject>,
                GetCryptoObject,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                GetExportData,
                (ResourceId resourceId),
                (override));

    MOCK_METHOD(ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>,
                GetPlainTextData,
                (ResourceId resourceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportData,
                (ResourceId resourceId, ksp::IKeyStorageProvider::CryptoObject importData),
                (override));
};

} // namespace test
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif // DAEMON_MOCKS_MOCKIRUNTIMEKEYCONTAINER_HPP
