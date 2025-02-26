#include <gtest/gtest.h>

#include "BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

using namespace api::utils;

TEST(ByteUtil, eq)
{
    {
        constexpr uint8_t b[12]{0};
        ASSERT_FALSE(bytes::eq(nullptr, 12, b, sizeof(b)));
        ASSERT_FALSE(bytes::eq(b, sizeof(b), nullptr, 12));
    }
    {
        const std::vector<uint8_t> l{1, 2, 3};
        const std::vector<uint8_t> r{3, 2, 1};
        ASSERT_FALSE(bytes::eq(l, r));
    }
    {
        const std::vector<uint8_t> l{1, 2, 3};
        const std::vector<uint8_t> r{1, 2, 3, 4};
        ASSERT_FALSE(bytes::eq(l, r));
    }
    {
        const std::vector<uint8_t> l{1, 2, 3};
        const auto r = l;
        ASSERT_TRUE(bytes::eq(l, r));
    }
    {
        const core::Vector<core::Byte> l{core::Byte{1}, core::Byte{2}, core::Byte{3}};
        const std::vector<uint8_t> r{1, 2, 3};
        ASSERT_TRUE(bytes::eq(l, r));
    }
    {
        ASSERT_TRUE(bytes::eq(nullptr, 0, nullptr, 0));
    }
}

TEST(ByteUtil, toHex)
{
    {
        ASSERT_TRUE(bytes::toHex(nullptr, 12).empty());
    }
    {
        const std::vector<uint8_t> b{1, 2, 3};
        ASSERT_STREQ(bytes::toHex(b).c_str(), "010203");
    }
    {
        const core::Vector<core::Byte> b{core::Byte{1}, core::Byte{2}, core::Byte{3}};
        ASSERT_STREQ(bytes::toHex(b).c_str(), "010203");
    }
    {
        uint8_t b[] = {1, 2, 3};
        core::Span<const uint8_t> sp{b, sizeof(b)};
        ASSERT_STREQ(bytes::toHex(b).c_str(), "010203");
    }
    {
        auto len = std::numeric_limits<size_t>::max();
        const std::vector<uint8_t> b{1, 2, 3};
        std::string message = "Len above boundary";
        ASSERT_EQ(bytes::toHex(b.data(), len), message);
    }
}

TEST(ByteUtil, fromHex)
{
    {
        ASSERT_TRUE(bytes::fromHex(nullptr, 12).empty());
        ASSERT_TRUE(bytes::fromHex("abc", 0).empty());
    }
    {
        const uint8_t expected[] = {1, 2, 3};
        const std::string in{"010203"};

        const auto b = bytes::fromHex(in);
        ASSERT_EQ(b.size(), sizeof(expected));
        ASSERT_TRUE(memcmp(b.data(), expected, sizeof(expected)) == 0);
    }
    {
        const uint8_t expected[] = {0x12};
        const std::string in{"123"};

        const auto b = bytes::fromHex(in);
        ASSERT_EQ(b.size(), sizeof(expected));
        ASSERT_TRUE(memcmp(b.data(), expected, sizeof(expected)) == 0);
    }
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
