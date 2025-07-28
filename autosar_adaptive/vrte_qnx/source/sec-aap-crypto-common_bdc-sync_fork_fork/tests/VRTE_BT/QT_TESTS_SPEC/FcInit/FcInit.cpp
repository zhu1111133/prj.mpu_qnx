/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "FcInit.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "QT_Utils.hpp"
#include "ara/core/pmr/memory_resource.h"
#include "ara/core/vector.h"
#include "crypto_provider.h"
#include "gtest/gtest.h"
#include <cstdint>

using namespace ara::crypto::cryp;
using namespace ara::crypto;
using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace qt
{

namespace
{

constexpr auto kSize = 30000;

}

TEST(FcInit, QT_1)
{
    // LoadCryptoProvider is used to load crypto_api symbols into the executable so that
    // ara_core_fcinit() gets called
    auto provider = LoadCryptoProvider(api::utils::kWolfsslInstanceSpecifier);
    ASSERT_TRUE(provider);

    PmrVector<std::uint64_t> vector{GlobalMemoryPool::get().get_memory_resource()};
    PmrVector<std::int64_t> vector2{GlobalMemoryPool::get().get_memory_resource()};

    for (unsigned i = 0; i < kSize; i++)
    {
        vector.push_back(i);
        vector2.push_back(i);
    }

    ASSERT_EQ(vector.size(), kSize);
    ASSERT_EQ(vector2.size(), kSize);
}

} // namespace qt
} // namespace crypto
} // namespace ara
