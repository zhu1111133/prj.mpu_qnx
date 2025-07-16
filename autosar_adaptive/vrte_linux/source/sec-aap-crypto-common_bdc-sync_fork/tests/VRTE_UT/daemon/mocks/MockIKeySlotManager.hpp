#ifndef MOCKIKEYSLOTMANAGER_HPP
#define MOCKIKEYSLOTMANAGER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "AraCoreResultHelper.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/IKeySlotManager.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
namespace test
{
class MockIKeySlotManager : public IKeySlotManager
{
public:
    MockIKeySlotManager()
    {
        ON_CALL(*this,
                loadKeySlot(::testing::An<const ara::core::InstanceSpecifier&>(),
                            ::testing::An<uid_t>()))
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, loadKeySlot(::testing::An<keystore::KeySlotIdType>()))
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, openKeySlot)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, loadKey)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getRuntimeVersionOfKeySlot)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, getResourceId)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, importToKeySlot)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, Clear)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
    }

    MOCK_METHOD(ara::core::Result<KeySlotIdType>,
                loadKeySlot,
                (const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid),
                (override));

    MOCK_METHOD(ara::core::Result<KeySlotIdType>,
                loadKeySlot,
                (const keystore::KeySlotIdType keySlotId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                openKeySlot,
                (KeySlotIdType keySlotId, bool rwAccess),
                (override));

    MOCK_METHOD(void, closeKeySlot, (KeySlotIdType keySlotId, bool rwHandle), (override));

    MOCK_METHOD(void, incrementRefCount, (KeySlotIdType keySlotId), (override));

    MOCK_METHOD(void, decrementRefCount, (KeySlotIdType keySlotId), (override));

    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                loadKey,
                (KeySlotIdType keySlotId),
                (override));

    MOCK_METHOD(ara::core::Result<KeySlotVersionType>,
                getRuntimeVersionOfKeySlot,
                (KeySlotIdType keySlotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                getResourceId,
                (KeySlotIdType keySlotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<void>,
                importToKeySlot,
                (KeySlotIdType keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle),
                (override));

    MOCK_METHOD(ara::core::Result<void>, Clear, (KeySlotIdType keySlotId), (override));
};

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc

#endif // MOCKIKEYSLOTMANAGER_HPP
