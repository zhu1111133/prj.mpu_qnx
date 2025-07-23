/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "BytesUtil.hpp"
#include "Pkcs7Padding.hpp"
namespace ara
{
namespace crypto
{
namespace cryp
{
namespace padding
{
using namespace api::utils;

namespace
{
constexpr size_t kBlockSize{16};
constexpr size_t kCapacityPool{128UL};

class UtGlobalMemoryPool
{
};

using GlobalMemoryPool_UT = ara::core::pmr::GlobalSafeMemoryPool<UtGlobalMemoryPool>;

} // namespace

class Pkcs7Padding : public testing::Test
{
protected:
    void SetUp() override
    {
        GlobalMemoryPool_UT::get().initialize(kCapacityPool);
    }

    void TearDown() override
    {
        GlobalMemoryPool_UT::get().deinitialize();
    }
};

TEST_F(Pkcs7Padding, PadZeroBlock)
{
    const std::vector<uint8_t> expected(kBlockSize, kBlockSize);
    PmrVector<std::uint8_t> input{{GlobalMemoryPool_UT::get().get_memory_resource()}};
    Pkcs7(kBlockSize).Pad(input);
    ASSERT_EQ(input.size(), expected.size());
    ASSERT_TRUE(bytes::eq(input, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                            << "actual   = " << bytes::toHex(input);
}

TEST_F(Pkcs7Padding, PadFullBlock)
{
    const std::vector<uint8_t> expected(kBlockSize, kBlockSize);
    PmrVector<std::uint8_t> input{kBlockSize,
                                  0,
                                  {GlobalMemoryPool_UT::get().get_memory_resource()}};

    Pkcs7(kBlockSize).Pad(input);
    ASSERT_EQ(input.size(), kBlockSize * 2);

    const core::Span<uint8_t> padding{input.data() + 16, 16};
    ASSERT_TRUE(bytes::eq(padding, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                              << "actual   = " << bytes::toHex(padding);
}

TEST_F(Pkcs7Padding, PadPartialBlock)
{
    const std::vector<uint8_t> expected(kBlockSize / 2, kBlockSize / 2);
    PmrVector<std::uint8_t> input{kBlockSize / 2,
                                  0,
                                  {GlobalMemoryPool_UT::get().get_memory_resource()}};

    Pkcs7(kBlockSize).Pad(input);
    ASSERT_EQ(input.size(), kBlockSize);

    const core::Span<uint8_t> padding{input.data() + (kBlockSize / 2), (kBlockSize / 2)};
    ASSERT_TRUE(bytes::eq(padding, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                              << "actual   = " << bytes::toHex(padding);
}

TEST_F(Pkcs7Padding, UnpadZeroBlock)
{
    const core::Vector<core::Byte> input;
    const auto output = Pkcs7(kBlockSize).Unpad(input);
    ASSERT_FALSE(output);
}

TEST_F(Pkcs7Padding, UnpadInvalidInputSize)
{
    const core::Vector<core::Byte> input(kBlockSize + 1, core::Byte{0});
    const auto output = Pkcs7(kBlockSize).Unpad(input);
    ASSERT_FALSE(output);
}

TEST_F(Pkcs7Padding, UnpadFullBlockInvalidPadding)
{
    const core::Vector<core::Byte> input(kBlockSize, core::Byte{0});
    const auto output = Pkcs7(kBlockSize).Unpad(input);
    ASSERT_FALSE(output);
}

TEST_F(Pkcs7Padding, UnpadFullBlock)
{
    const core::Vector<core::Byte> input(kBlockSize, core::Byte{kBlockSize});
    const auto output = Pkcs7(kBlockSize).Unpad(input);
    ASSERT_TRUE(output) << output.Error().Message();
    ASSERT_TRUE(output->empty());
}

TEST_F(Pkcs7Padding, UnpadPartialBlock)
{
    constexpr size_t padding = 6;
    const core::Vector<core::Byte> expected(kBlockSize - padding, core::Byte{padding});
    const core::Vector<core::Byte> input(kBlockSize, core::Byte{padding});

    const auto output = Pkcs7(kBlockSize).Unpad(input);
    ASSERT_TRUE(output) << output.Error().Message();

    ASSERT_EQ(output->size(), expected.size());
    ASSERT_TRUE(bytes::eq(*output, expected)) << "expected = " << bytes::toHex(expected) << "\n"
                                              << "actual   = " << bytes::toHex(*output);
}

} // namespace padding
} // namespace cryp
} // namespace crypto
} // namespace ara
