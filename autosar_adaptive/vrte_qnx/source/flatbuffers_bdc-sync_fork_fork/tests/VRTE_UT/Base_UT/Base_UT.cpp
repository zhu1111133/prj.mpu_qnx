/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#include <flatbuffers/base.h>

#include <gtest/gtest.h>

#include <cstdint>

#include "flatbuffers/flatbuffers.h"


/// @brief Test suite fixture.
class UtBase : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    { }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    { }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    { }
};

namespace base_ut
{

/// @brief Tests checking flatbuffers base functionality
///
/// @page BaseUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BaseUt
///      :id: TS_UT_FB_BASE
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * flatbuffers::EndianSwap
///  * flatbuffers::ReadScalar
///  * flatbuffers::WriteScalar
///
/// @endverbatim
/// @}

/// @brief Check that IsConstTrue works as expected.
TEST_F(UtBase, IsConstTrue)
{
    ASSERT_TRUE(IsConstTrue(293829));
    ASSERT_FALSE(IsConstTrue(0));
}

/// @brief Endian swapping a single byte does nothing.
TEST_F(UtBase, EndianSwap_1)
{
    // check size is what we expect
    static_assert(sizeof(std::int8_t) == 1U, "Bad size");

    // check that swapping a single byte object does nothing
    std::int8_t i8 = 85;
    std::uint8_t u8 = 85;
    ASSERT_EQ(i8, flatbuffers::EndianSwap(i8));
    ASSERT_EQ(u8, flatbuffers::EndianSwap(u8));
}

/// @brief Endian swapping two bytes works.
TEST_F(UtBase, EndianSwap_2)
{
    // check size is what we expect
    static_assert(sizeof(std::int16_t) == 2U, "Bad size");

    // check that swapping a double byte object works
    std::int16_t i16 = 0x0102;
    std::uint16_t u16 = 0x0102U;
    ASSERT_EQ(0x0201, flatbuffers::EndianSwap(i16));
    ASSERT_EQ(0x0201U, flatbuffers::EndianSwap(u16));
}

/// @brief Endian swapping four bytes works.
TEST_F(UtBase, EndianSwap_4)
{
    // check size is what we expect
    static_assert(sizeof(std::int32_t) == 4U, "Bad size");

    // check that swapping a quad byte object works
    std::int32_t i32 = 0x01020304L;
    std::uint32_t u32 = 0x01020304UL;
    ASSERT_EQ(0x04030201L, flatbuffers::EndianSwap(i32));
    ASSERT_EQ(0x04030201UL, flatbuffers::EndianSwap(u32));
}

/// @brief Endian swapping eight bytes works.
TEST_F(UtBase, EndianSwap_8)
{
    // check size is what we expect
    static_assert(sizeof(std::int64_t) == 8U, "Bad size");

    // check that swapping an octo byte object works
    std::int64_t i64 = 0x0102030405060708LL;
    std::uint64_t u64 = 0x0102030405060708ULL;
    ASSERT_EQ(0x0807060504030201LL, flatbuffers::EndianSwap(i64));
    ASSERT_EQ(0x0807060504030201ULL, flatbuffers::EndianSwap(u64));
}

/// @brief Endian swapping sixteen bytes does nothing.
TEST_F(UtBase, EndianSwap_Unsupported)
{
    // define basic type
    struct T128
    {
        std::uint64_t a;
        std::uint64_t b;
    };

    // check size is what we expect
    static_assert(sizeof(T128) == 16U, "Bad size");

    // check that swapping an object of unsupported size does nothing
    std::uint64_t initVal = 6148914691236517205ULL;
    T128 t128 { initVal, initVal };
    ASSERT_EQ(initVal, flatbuffers::EndianSwap(t128).a);
    ASSERT_EQ(initVal, flatbuffers::EndianSwap(t128).b);
}

/// @brief Read scalar works.
TEST_F(UtBase, ReadScalar)
{
    // set up buffer
    unsigned char buf[sizeof(std::int32_t)] {};
    std::int32_t i32 = 1431655765L;
    static_cast<void>(std::memcpy(buf, &i32, sizeof(std::int32_t)));

    // check read
    ASSERT_EQ(i32, flatbuffers::ReadScalar<std::int32_t>(buf));
}

/// @brief Write scalar type works.
TEST_F(UtBase, WriteScalar_Type)
{
    // set up buffer
    unsigned char buf_a[sizeof(std::int32_t)] {};
    std::int32_t i32 = 1431655765L;
    static_cast<void>(std::memcpy(buf_a, &i32, sizeof(std::int32_t)));

    // check write
    unsigned char buf_b[sizeof(std::int32_t)] {};
    flatbuffers::WriteScalar(buf_b, i32);
    ASSERT_EQ(0, std::memcmp(buf_a, buf_b, sizeof(std::int32_t)));
}

/// @brief Write scalar offset works.
TEST_F(UtBase, WriteScalar_Offset)
{
    // set up buffer
    unsigned char buf_a[sizeof(std::int32_t)] {};
    std::int32_t i32 = 1431655765L;
    static_cast<void>(std::memcpy(buf_a, &i32, sizeof(std::int32_t)));

    // check write
    unsigned char buf_b[sizeof(std::int32_t)] {};
    flatbuffers::WriteScalar(buf_b, flatbuffers::Offset<std::int32_t>(0));
    ASSERT_LT(0, std::memcmp(buf_a, buf_b, sizeof(std::int32_t)));
}

}  // namespace base_ut
