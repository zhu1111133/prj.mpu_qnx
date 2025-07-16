#include "gtest/gtest.h"

#include "Configuration.hpp"
#include "ara/crypto/common/entry_point.h"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(SeccfgConfigurationKeyStore, BT1)
{
    const auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS1
    {
        const auto result = ksp->LoadKeySlot(c1, FunctionalCluster::kAraCom);
        ASSERT_TRUE(result) << result.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
