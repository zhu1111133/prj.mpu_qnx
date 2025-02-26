/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "ActualInstanceSpecifier.hpp"
#include "stubs/StubExecutionClientExt.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{

TEST(ActualInstanceSpecifier, Ok)
{
    core::InstanceSpecifier ispec{"dummy"};
    auto result = CreateActualInstanceSpecifier(ispec);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST(ActualInstanceSpecifier, ProcessIdentifierIsNull)
{
    bosch::vrte::exm::GetProcessIdentifierWillReturnNull v{};

    core::InstanceSpecifier ispec{"dummy"};
    auto result = CreateActualInstanceSpecifier(ispec);
    ASSERT_FALSE(result) << result.Error().Message();
}

TEST(ActualInstanceSpecifier, ProcessIdentifierIsEmptyString)
{
    bosch::vrte::exm::GetProcessIdentifierWillReturnNull v{};

    core::InstanceSpecifier ispec{"dummy"};
    auto result = CreateActualInstanceSpecifier(ispec);
    ASSERT_FALSE(result) << result.Error().Message();
}

TEST(ActualInstanceSpecifier, DefaultInstanceSpecifier)
{
    core::InstanceSpecifier ispec{"default"};
    auto result = CreateActualInstanceSpecifier(ispec);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_TRUE(*result == ispec.ToString());
}

} // namespace ut
} // namespace crypto
} // namespace ara
