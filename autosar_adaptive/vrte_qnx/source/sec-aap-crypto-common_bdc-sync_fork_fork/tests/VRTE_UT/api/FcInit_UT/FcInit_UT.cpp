/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "FcInit.hpp"
#include "IpcHelper.hpp"
#include "ara/core/vector.h"
#include "entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

TEST(FcInit, InitDeinit)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(&features, &result);

    ASSERT_TRUE(GlobalMemoryPool::get().is_initialized());

    auto deinitStatus = ara::core::Result<void>::FromValue();
    ara_core_fcdeinit(&deinitStatus);

    ASSERT_FALSE(GlobalMemoryPool::get().is_initialized());
}

TEST(FcInit, Init_FeaturesNull)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(nullptr, &result);

    ASSERT_FALSE(GlobalMemoryPool::get().is_initialized());
}

TEST(FcInit, DeInit_ResultNull)
{
    ara::core::Vector<ara::core::String> features;
    auto result = ara::core::Result<ara::core::InitializationStatus>::FromValue(
        ara::core::InitializationStatus::DEP_NEEDED);

    ara_core_fcinit(&features, &result);

    ASSERT_TRUE(GlobalMemoryPool::get().is_initialized());

    ara_core_fcdeinit(nullptr);

    ASSERT_TRUE(GlobalMemoryPool::get().is_initialized());
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
