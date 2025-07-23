/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_crc_funcs.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "utils/ccrc.cpp"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

class ccrc_UT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestCase()
    {
        mockCrcFuncsPtr = new MockCrcFuncs();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestCase()
    {
        delete mockCrcFuncsPtr;
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    { }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCrcFuncsPtr));
    }
};

/// @brief call calc of "CCrcJ1850" class
TEST_F(ccrc_UT, CCrcJ1850_calc)
{
    utils::CCrcJ1850 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8(_, _, _, _)).WillOnce(Return(50U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(50U, result.Value());
}

/// @brief call calc of "CCrcJ1850" class
TEST_F(ccrc_UT, CCrcJ1850_calc_string)
{
    utils::CCrcJ1850 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8(_, _, _, _)).WillOnce(Return(50U));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(50U, result.Value());
}

/// @brief call calc of "CCrc8H2F_calc" class
TEST_F(ccrc_UT, CCrc8H2F_calc)
{
    utils::CCrc8H2F crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8H2F(_, _, _, _)).WillOnce(Return(49U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(49U, result.Value());
}

/// @brief call calc of "CCrc8H2F_calc" class
TEST_F(ccrc_UT, CCrc8H2F_calc_string)
{
    utils::CCrc8H2F crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8H2F(_, _, _, _)).WillOnce(Return(49U));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(49U, result.Value());
}

/// @brief call calc of "CCrcCCITFalse_calc" class
TEST_F(ccrc_UT, CCrcCCITFalse_calc)
{
    utils::CCrcCCITFalse crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC16(_, _, _, _)).WillOnce(Return(500U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500U, result.Value());
}

/// @brief call calc of "CCrcCCITFalse_calc" class
TEST_F(ccrc_UT, CCrcCCITFalse_calc_string)
{
    utils::CCrcCCITFalse crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC16(_, _, _, _)).WillOnce(Return(500U));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500U, result.Value());
}

/// @brief call calc of "CCrcEthernet_calc" class
TEST_F(ccrc_UT, CCrcEthernet_calc)
{
    utils::CCrcEthernet crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32(_, _, _, _)).WillOnce(Return(500000U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000U, result.Value());
}

/// @brief call calc of "CCrcEthernet_calc" class
TEST_F(ccrc_UT, CCrcEthernet_calc_string)
{
    utils::CCrcEthernet crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32(_, _, _, _)).WillOnce(Return(500000U));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000U, result.Value());
}

/// @brief call calc of "CCrc32P4_calc" class
TEST_F(ccrc_UT, CCrc32P4_calc)
{
    utils::CCrc32P4 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32P4(_, _, _, _)).WillOnce(Return(500023U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500023U, result.Value());
}

/// @brief call calc of "CCrc32P4_calc" class
TEST_F(ccrc_UT, CCrc32P4_calc_string)
{
    utils::CCrc32P4 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32P4(_, _, _, _)).WillOnce(Return(500023U));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500023U, result.Value());
}

/// @brief call calc of "CCrc0x42F0E1EBA9EA3693_calc" class
TEST_F(ccrc_UT, CCrc0x42F0E1EBA9EA3693_calc)
{
    utils::CCrc0x42F0E1EBA9EA3693 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC64(_, _, _, _)).WillOnce(Return(500000000ULL));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000000ULL, result.Value());
}

/// @brief call calc of "CCrc0x42F0E1EBA9EA3693_calc" class
TEST_F(ccrc_UT, CCrc0x42F0E1EBA9EA3693_calc_string)
{
    utils::CCrc0x42F0E1EBA9EA3693 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC64(_, _, _, _)).WillOnce(Return(500000000ULL));
    ara::core::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000000ULL, result.Value());
}

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
