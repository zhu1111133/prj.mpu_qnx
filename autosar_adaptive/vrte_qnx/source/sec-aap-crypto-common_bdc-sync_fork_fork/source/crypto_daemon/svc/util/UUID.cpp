/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "UUID.hpp"

#include <random>

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace util
{
namespace uuid
{
void GenerateUid(std::uint64_t& uuidMs, std::uint64_t& uuidLs, bool useSeed)
{
    // pack UUID from 16 uint8 to 4 uint32
    std::uint32_t uuidPart1{0U};
    std::uint32_t uuidPart2{0U};
    std::uint32_t uuidPart3{0U};
    std::uint32_t uuidPart4{0U};

    if (useSeed)
    {
        std::seed_seq seq(std::initializer_list<int>({1, 2, 3, 4, 5}));
        std::vector<std::uint32_t> seeds{0U, 0U, 0U, 0U};

        seq.generate(seeds.begin(), seeds.end());

        uuidPart1 = seeds[0U];
        uuidPart2 = seeds[1U];
        uuidPart3 = seeds[2U];
        uuidPart4 = seeds[3U];
    }
    else
    {
        // clang-format off
        // Result from generated coverity report: Object "rd" (5000 bytes) is not allocated on heap.
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive - The code respects definition of autosar rule - PWI 51870
        std::random_device rd{}; // Will be used to obtain a seed for the random number engine
        // clang-format on
        std::mt19937 gen{rd()}; // Standard mersenne_twister_engine seeded with rd()
        std::uniform_int_distribution<std::uint32_t> distrib{1, 9};

        uuidPart1 = distrib(gen) << 24U | distrib(gen) << 16U | distrib(gen) << 8U | distrib(gen);
        uuidPart2 = distrib(gen) << 24U | distrib(gen) << 16U | distrib(gen) << 8U | distrib(gen);
        uuidPart3 = distrib(gen) << 24U | distrib(gen) << 16U | distrib(gen) << 8U | distrib(gen);
        uuidPart4 = distrib(gen) << 24U | distrib(gen) << 16U | distrib(gen) << 8U | distrib(gen);
    }

    // pack UUID from 4 uint32 to 2 uint64 variables
    uuidMs = (static_cast<std::uint64_t>(uuidPart1) << 32U) | static_cast<uint64_t>(uuidPart2);
    uuidLs = (static_cast<std::uint64_t>(uuidPart3) << 32U) | static_cast<uint64_t>(uuidPart4);
}

} // namespace uuid
} // namespace util
} // namespace daemon
} // namespace crypto
} // namespace ara
