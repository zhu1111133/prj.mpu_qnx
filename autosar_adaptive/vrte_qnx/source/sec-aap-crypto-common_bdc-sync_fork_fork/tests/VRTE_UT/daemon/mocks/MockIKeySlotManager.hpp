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
namespace ksp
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
        ON_CALL(*this, loadKeySlot(::testing::An<ksp::KeySlotId>()))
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
        ON_CALL(*this, copyToKeySlot)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, saveToKeySlot)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
        ON_CALL(*this, isKeySlotEmpty)
            .WillByDefault(
                svc::crypto::test::ReturnAraCoreResultError(ara::crypto::CryptoErrc::kUnsupported));
    }

    MOCK_METHOD(ara::core::Result<KeySlotId>,
                loadKeySlot,
                (const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid),
                (override));

    MOCK_METHOD(ara::core::Result<KeySlotId>,
                loadKeySlot,
                (const ksp::KeySlotId keySlotId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                openKeySlot,
                (KeySlotId keySlotId, bool rwAccess),
                (override));

    MOCK_METHOD(void, closeKeySlot, (KeySlotId keySlotId, bool rwHandle), (override));

    MOCK_METHOD(void, incrementRefCount, (KeySlotId keySlotId), (override));

    MOCK_METHOD(void, decrementRefCount, (KeySlotId keySlotId), (override));

    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                loadKey,
                (KeySlotId keySlotId, ara::crypto::CryptoObjectType expectedType),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                copyToKeySlot,
                (KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                saveToKeySlot,
                (KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle),
                (override));

    MOCK_METHOD(ara::core::Result<KeySlotVersionType>,
                getRuntimeVersionOfKeySlot,
                (KeySlotId keySlotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<CryptoObjectHandleType>,
                getResourceId,
                (KeySlotId keySlotId),
                (override, const));

    MOCK_METHOD(ara::core::Result<void>,
                importToKeySlot,
                (KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle),
                (override));

    MOCK_METHOD(ara::core::Result<void>, Clear, (KeySlotId keySlotId), (override));

    MOCK_METHOD(ara::core::Result<bool>,
                isKeySlotEmpty,
                (KeySlotId keySlotId),
                (override, const));

};

} // namespace test
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif // MOCKIKEYSLOTMANAGER_HPP
