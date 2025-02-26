#include <gtest/gtest.h>

#include "BytesUtil.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace util
{
namespace safemem
{
namespace ut
{

using namespace api::utils;

TEST(SafeMemFunctions_UT, WithArrayDest)
{
    core::Array<uint8_t, 64> dest{};
    memset(dest.data(), 23, dest.size());

    constexpr std::array<uint8_t, 8> src{42, 42, 42, 42, 42, 42, 42, 42};
    constexpr size_t count{4};

    auto res = Copy(dest, src, count);
    ASSERT_TRUE(res) << res.Error().Message();

    const auto expected = ReadOnlyMemRegion{src.data(), count};
    const auto actual = ReadOnlyMemRegion{dest.data(), count};
    ASSERT_TRUE(bytes::eq(actual, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                             << "actual   = " << bytes::toHex(actual);
}

TEST(SafeMemFunctions_UT, WithVectorDest)
{
    core::Vector<core::Byte> dest{};
    dest.resize(64);
    for (size_t i = 0; i < dest.size(); ++i)
    {
        dest[i] = core::Byte{23};
    }

    constexpr std::array<uint8_t, 8> src{42, 42, 42, 42, 42, 42, 42, 42};
    constexpr size_t count{4};

    auto res = Copy(dest, src, count);
    ASSERT_TRUE(res) << res.Error().Message();

    const auto expected = ReadOnlyMemRegion{src.data(), count};
    const auto actual = ReadOnlyMemRegion{reinterpret_cast<const uint8_t*>(dest.data()), count};
    ASSERT_TRUE(bytes::eq(actual, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                             << "actual   = " << bytes::toHex(actual);
}

TEST(SafeMemFunctions_UT, DestSizeZero)
{
    core::Vector<core::Byte> dest{};
    constexpr std::array<uint8_t, 32> src{};
    auto res = Copy(dest, src, 16);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, DestPtrNull)
{
    core::Span<uint8_t> dest{nullptr, 32};
    constexpr std::array<uint8_t, 32> src{};
    auto res = Copy(dest, src, 16);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, SrcSizeZero)
{
    std::array<uint8_t, 64> dest{};
    auto res = Copy(dest, core::Span<uint8_t>{}, 16);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, SrcPtrNul)
{
    std::array<uint8_t, 64> dest{};
    auto res = Copy(dest, core::Span<uint8_t>{nullptr, 32}, 16);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, CountZero)
{
    std::array<uint8_t, 64> dest{};
    constexpr std::array<uint8_t, 32> src{};
    auto res = Copy(dest, src, 0);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, CountBiggerThanDest)
{
    std::array<uint8_t, 64> dest{};
    constexpr std::array<uint8_t, 32> src{};
    constexpr size_t count{dest.size() * 2};
    auto res = Copy(dest, src, count);
    ASSERT_FALSE(res);
}

TEST(SafeMemFunctions_UT, CountBiggerThanSrc)
{
    std::array<uint8_t, 64> dest{};
    constexpr std::array<uint8_t, 32> src{};
    constexpr size_t count{src.size() * 2};
    auto res = Copy(dest, src, count);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace safemem
} // namespace util
} // namespace crypto
} // namespace ara
