/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "../QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(SeccfgConfigurationCryptoProvider, BT2_CorruptCryptoProviderMappings)
{
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_FALSE(provider);
}

} // namespace qt
} // namespace crypto
} // namespace ara
