#include <gtest/gtest.h>

#include "MockKeyStorageProvider.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/UUID.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto::keystore;

TEST(DaemonUtilUUID, GenerateUidWithoutSeed)
{
    uint64_t ms = 0;
    std::uint64_t ls = 0;

    util::uuid::GenerateUid(ms, ls);

    ASSERT_NE(ms, 0);
    ASSERT_NE(ls, 0);
}

TEST(DaemonUtilUUID, GenerateUidWithSeed)
{
    uint64_t ms = 0;
    std::uint64_t ls = 0;

    util::uuid::GenerateUid(ms, ls, true);

    ASSERT_NE(ms, 0);
    ASSERT_NE(ls, 0);
}

TEST(DaemonUtilKspHelpers, ExtendKeyLifetime)
{
    NiceMock<MockKeyStorageProvider> ksp;

    // ksp fail
    EXPECT_CALL(ksp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kBruteForceRisk)));

    ASSERT_FALSE(svc::crypto::util::ksp::ExtendKeyLifetime(ksp, 1, 2));

    EXPECT_CALL(ksp, IncrementRefCountCryptoObject)
        .WillRepeatedly(Return(core::Result<void>::FromValue()));

    // oldkey not set
    ASSERT_TRUE(svc::crypto::util::ksp::ExtendKeyLifetime(ksp, 0, 2));

    // oldkey is set
    ASSERT_TRUE(svc::crypto::util::ksp::ExtendKeyLifetime(ksp, 1, 2));
}

TEST(DaemonUtilKspCryptoObjectCleanup, Test)
{
    NiceMock<MockKeyStorageProvider> ksp;

    // decrement fails
    {
        EXPECT_CALL(ksp, DecrementRefCountCryptoObject)
            .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kBruteForceRisk)));

        svc::crypto::util::ksp::CryptoObjectCleanup c{ksp, 42};
    }

    // decrement ok
    {
        EXPECT_CALL(ksp, DecrementRefCountCryptoObject)
            .WillOnce(Return(core::Result<void>::FromValue()));

        svc::crypto::util::ksp::CryptoObjectCleanup c{ksp, 42};
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
