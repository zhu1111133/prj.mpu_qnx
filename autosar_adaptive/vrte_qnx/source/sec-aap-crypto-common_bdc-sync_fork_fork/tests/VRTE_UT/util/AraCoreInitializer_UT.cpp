#include <gtest/gtest.h>

#include "AraCoreInitializer.hpp"
#include "ara/core/core_error_domain.h"

namespace ara
{

// mock ara::core::Initialize/Deinitialize
namespace core
{

bool shouldFail = false;

Result<void> Initialize() noexcept
{
    if (shouldFail)
    {
        return Result<void>::FromError(CoreErrc::kInvalidArgument);
    }
    return {};
}

Result<void> Deinitialize() noexcept
{
    if (shouldFail)
    {
        return Result<void>::FromError(CoreErrc::kInvalidArgument);
    }
    return {};
}

} // namespace core

namespace crypto
{
namespace ut
{

TEST(AraCoreInitializer, Ok)
{
    AraCoreInitializer aci;
    ASSERT_TRUE(aci.Init());
}

TEST(AraCoreInitializer, Failures)
{
    ara::core::shouldFail = true;
    AraCoreInitializer aci;
    ASSERT_FALSE(aci.Init());
}

} // namespace ut
} // namespace crypto
} // namespace ara
