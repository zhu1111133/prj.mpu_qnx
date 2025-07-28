/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <vrte_crc_lib/Crc.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

/// @brief Tests the functions in Crc.c with full coverage
///
/// Note that these tests do not test the output values for correctness. These results are
/// covered in the BTs instead.
///

class Crc_UT : public ::testing::Test
{
protected:
    Crc_UT() : m_dataPtr { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U } {};
    uint8 m_dataPtr[10];
};

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC8
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC8 called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, CalculateCRC8NullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC8(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC8 called successfully
TEST_F(Crc_UT, CalculateCRC8Success)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC8(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC8 called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC8SuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC8(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC8(m_dataPtr + 5U, 5U, 0, false), 0);
}

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC8H2F
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC8H2F called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, CalculateCRC8H2FNullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC8H2F(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC8H2F called successfully
TEST_F(Crc_UT, CalculateCRC8H2FSuccess)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC8H2F(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC8H2F called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC8H2FSuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC8H2F(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC8H2F(m_dataPtr + 5U, 5U, 0, false), 0);
}

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC16
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC16 called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, Crc_CalculateCRC16NullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC16(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC16 called successfully
TEST_F(Crc_UT, Crc_CalculateCRC16Success)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC16(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC16 called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC16SuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC16(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC16(m_dataPtr + 5U, 5U, 0, false), 0);
}

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC32
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC32 called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, Crc_CalculateCRC32NullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC32(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC32 called successfully
TEST_F(Crc_UT, Crc_CalculateCRC32Success)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC32(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC32 called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC32SuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC32(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC32(m_dataPtr + 5U, 5U, 0, false), 0);
}

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC32P4
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC32P4 called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, Crc_CalculateCRC32P4NullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC32P4(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC32P4 called successfully
TEST_F(Crc_UT, Crc_CalculateCRC32P4Success)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC32P4(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC32P4 called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC32P4SuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC32P4(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC32P4(m_dataPtr + 5U, 5U, 0, false), 0);
}

///////////////////////////////////////////////////////////////////////////////
/// Crc_CalculateCRC64
///////////////////////////////////////////////////////////////////////////////

/// @brief Crc_CalculateCRC64 called with a nullptr Crc_DataPtr
TEST_F(Crc_UT, Crc_CalculateCRC64NullptrData)
{
    // If data passed is nullptr, returned value is 0
    EXPECT_EQ(Crc_CalculateCRC64(nullptr, 0, 0, false), 0);
}

/// @brief Crc_CalculateCRC64 called successfully
TEST_F(Crc_UT, Crc_CalculateCRC64Success)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC64(m_dataPtr, 10U, 0, true), 0);
}

/// @brief Crc_CalculateCRC64 called successfully with two separate calls
TEST_F(Crc_UT, CalculateCRC64SuccessWithTwoCalls)
{
    // Expect returned CRC values to be >0
    EXPECT_GT(Crc_CalculateCRC64(m_dataPtr, 5U, 0, true), 0);
    EXPECT_GT(Crc_CalculateCRC64(m_dataPtr + 5U, 5U, 0, false), 0);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
