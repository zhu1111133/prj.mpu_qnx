#ifndef DAEMON_MOCKS_MOCKIRAMKEYCONTAINER_HPP
#define DAEMON_MOCKS_MOCKIRAMKEYCONTAINER_HPP

#include <gmock/gmock.h>

#include "ksp/IRamKeyContainer.hpp"

#include "AraCoreResultHelper.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
namespace test
{

using namespace ::testing;
using namespace svc::crypto::test;

class MockIRamKeyContainer : public IRamKeyContainer
{
public:
    MockIRamKeyContainer()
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
        ON_CALL(*this, SetValue)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, PopulateFromKeySlot)
            .WillByDefault(ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, SetContentProps)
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
    }

    MOCK_METHOD(ara::core::Result<ResourceId>,
                Insert,
                (const CryptoMaterialContentProps& contentProps,
                 const std::uint8_t* keyData,
                 size_t keyDataSize,
                 bool isReadOnly),
                (override));

    MOCK_METHOD(ara::core::Result<ResourceId>,
                DuplicateElement,
                (ResourceId resourceId, bool isReadOnly),
                (override));

    MOCK_METHOD(ara::core::Result<const CryptoMaterialDataType>,
                GetData,
                (ResourceId resourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ResourceId>,
                FindPublicKey,
                (ResourceId privKeyResourceId),
                (override, const));

    MOCK_METHOD(ara::core::Result<ResourceId>, AllocateElement, (size_t len), (override));

    MOCK_METHOD(ara::core::Result<void>,
                SetValue,
                (ResourceId resourceId, const std::uint8_t* v, size_t len),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                PopulateFromKeySlot,
                (ResourceId resourceId,
                 KeySlotIdType keySlotId,
                 IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                SetContentProps,
                (ResourceId resourceId, const CryptoMaterialContentProps& props),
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

    MOCK_METHOD(ara::core::Result<CryptoMaterialContentProps>,
                GetContentProps,
                (ResourceId resourceId),
                (override, const));
};

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc

#endif // DAEMON_MOCKS_MOCKIRAMKEYCONTAINER_HPP
