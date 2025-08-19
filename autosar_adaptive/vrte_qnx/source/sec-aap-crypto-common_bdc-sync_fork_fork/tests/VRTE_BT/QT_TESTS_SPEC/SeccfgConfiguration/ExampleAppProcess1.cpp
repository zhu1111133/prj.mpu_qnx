#include "gtest/gtest.h"

#include "Configuration.hpp"
#include "ara/crypto/common/entry_point.h"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(SeccfgConfigurationKeyStore, BT3)
{
    const auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS1
    {
        const auto result = ksp->LoadKeySlot(c3);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    // TS2
    {
        const auto result = ksp->LoadKeySlot(c4);
        ASSERT_TRUE(result) << result.Error().Message();
    }
}

TEST(SeccfgConfigurationKeyStore, BT4)
{
    const auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS1
    {
        const auto result = ksp->LoadKeySlot(c3);
        ASSERT_TRUE(result) << result.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
