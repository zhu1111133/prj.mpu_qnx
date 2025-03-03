#include <gtest/gtest.h>

#include "BitwiseUtil.hpp"
#include "BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{

using namespace api::utils;

TEST(DaemonWolfsslUtil, BitwiseCompare_FullSize)
{
    const std::array<uint8_t, 4> l{0, 1, 2, 3};
    const std::array<uint8_t, 4> r{3, 2, 1, 0};

    // ==
    {
        const auto res = BitwiseCompare(l, l, l.size() * 8);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // !=
    {
        const auto res = BitwiseCompare(l, r, l.size() * 8);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_FALSE(*res);
    }
}

TEST(DaemonWolfsslUtil, BitwiseCompare_LhsBufferOverflow)
{
    const std::array<uint8_t, 4> l{};
    const std::array<uint8_t, 8> r{};

    const auto res = BitwiseCompare(l, r, l.size() * 8 + 4);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(DaemonWolfsslUtil, BitwiseCompare_RhsBufferOverflow)
{
    const std::array<uint8_t, 32> l{};
    const std::array<uint8_t, 8> r{};

    const auto res = BitwiseCompare(l, r, r.size() * 8 + 4);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument)) << res.Error().Message();
}

TEST(DaemonWolfsslUtil, BitwiseCompare_WithExtraBits)
{
    const std::array<uint8_t, 3> l{0b11111111, 0b11111111, 0b11010001};
    const std::array<uint8_t, 3> r{0b11111111, 0b11111111, 0b11011111};

    // 7 bits of 1st byte
    {
        const auto res = BitwiseCompare(l, r, 7);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // 1st byte full + 6 bits of 2nd byte
    {
        const auto res = BitwiseCompare(l, r, 8 + 6);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // first 2 bytes full + 4 bits of 3rd byte
    {
        const auto res = BitwiseCompare(l, r, 8 + 8 + 4);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_TRUE(*res);
    }

    // first 2 bytes full + 6 bits of 3rd byte
    {
        const auto res = BitwiseCompare(l, r, 8 + 8 + 6);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_FALSE(*res);
    }
}

TEST(DaemonWolfsslUtil, BitwiseCopy_FullSize)
{
    std::array<uint8_t, 32> out{};
    const std::array<uint8_t, 4> in{0, 1, 2, 3};

    const auto res = BitwiseCopy(out, in, in.size() * 8);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_EQ(*res, in.size());

    const auto want = in;
    const auto have = core::Span<uint8_t>{out}.subspan(0, *res);
    ASSERT_TRUE(bytes::eq(have, want)) << "want=" << bytes::toHex(want) << "\n"
                                       << "have=" << bytes::toHex(have);
}

TEST(DaemonWolfsslUtil, BitwiseCopy_ExtraBits)
{
    std::array<uint8_t, 32> out{};
    const std::array<uint8_t, 3> in{0b10110101, 0b11011011, 0b10100101};

    // 6 bits
    {
        const auto res = BitwiseCopy(out, in, 7);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, 1);

        const std::array<uint8_t, 1> want{(uint8_t)(in[0] & 0b11111100)};
        const auto have = core::Span<uint8_t>{out}.subspan(0, *res);
        ASSERT_TRUE(bytes::eq(have, want)) << "want=" << bytes::toHex(want) << "\n"
                                           << "have=" << bytes::toHex(have);
    }

    // 8+6 bits
    {
        const auto res = BitwiseCopy(out, in, 8 + 6);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, 2);

        const std::array<uint8_t, 2> want{in[0], (uint8_t)(in[1] & 0b11111100)};
        const auto have = core::Span<uint8_t>{out}.subspan(0, *res);
        ASSERT_TRUE(bytes::eq(have, want)) << "want=" << bytes::toHex(want) << "\n"
                                           << "have=" << bytes::toHex(have);
    }

    // 8+8+6 bits
    {
        const auto res = BitwiseCopy(out, in, 8 + 8 + 6);
        ASSERT_TRUE(res) << res.Error().Message();
        ASSERT_EQ(*res, 3);

        const std::array<uint8_t, 3> want{in[0], in[1], (uint8_t)(in[2] & 0b11111100)};
        const auto have = core::Span<uint8_t>{out}.subspan(0, *res);
        ASSERT_TRUE(bytes::eq(have, want)) << "want=" << bytes::toHex(want) << "\n"
                                           << "have=" << bytes::toHex(have);
    }
}

TEST(DaemonWolfsslUtil, BitwiseCopy_FullSizeOverflow)
{
    std::array<uint8_t, 2> out{};
    const std::array<uint8_t, 10> in{};

    const auto res = BitwiseCopy(out, in, in.size() * 8);
    ASSERT_FALSE(res);
}

TEST(DaemonWolfsslUtil, BitwiseCopy_ExtraBitsOverflow)
{
    std::array<uint8_t, 2> out{};
    const std::array<uint8_t, 10> in{};

    const auto res = BitwiseCopy(out, in, out.size() * 8 + 4);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace crypto
} // namespace ara
