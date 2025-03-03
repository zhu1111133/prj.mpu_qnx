/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/utils/mock_crc_funcs.h"

#include "ara/per/per_error_domain.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <limits>

// stub for string length overflow test
namespace std
{
static bool use_stub { false };
static int stub_limit_max_value { 0 };

template <class T>
class stub_numeric_limits
{
public:
    static T
    max()
    {
        if (use_stub)
        {
            return static_cast<T>(stub_limit_max_value);
        }
        else
        {
            return std::numeric_limits<T>::max();
        }
    }

    static T
    min()
    {
        return std::numeric_limits<T>::min();
    }
};
}  // namespace std

#define numeric_limits stub_numeric_limits
#include "utils/ccrc.cpp"
#undef numeric_limits

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using ara::per::PerErrc;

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
    SetUpTestSuite()
    {
        mockCrcFuncsPtr = new MockCrcFuncs();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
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

namespace ccrc_ut
{

/// @brief Unit Tests for BackupInfo
///
/// @page CCRCUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CCRC_UT
///      :id: TS_UT_CCRC_UT
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal:**
///
///  All CCrC implementations together with their Functions are tested.
///
/// @endverbatim
/// @}

/// @brief call calc of "CCrcJ1850" class
TEST_F(ccrc_UT, CCrcJ1850_calc)
{
    utils::CCrcJ1850 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8(_, _, _, _)).WillOnce(Return(50U));
    auto result = crc.calc(nullptr, 0U, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(50U, result.Value());
}

/// @brief call calc of "CCrcJ1850" class for the init value overflow error case
TEST_F(ccrc_UT, CCrcJ1850_calc_init_overflow)
{
    utils::CCrcJ1850 crc;
    auto result = crc.calc(nullptr, 0U, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcJ1850" class
TEST_F(ccrc_UT, CCrcJ1850_calc_string)
{
    utils::CCrcJ1850 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8(_, _, _, _)).WillOnce(Return(50U));
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(50U, result.Value());
}

/// @brief call calc of "CCrcJ1850" class for the init value overflow error case
TEST_F(ccrc_UT, CCrcJ1850_calc_string_init_overflow)
{
    utils::CCrcJ1850 crc;
    utils::pmr::String data {};
    auto result = crc.calc(data, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcJ1850" class for the string length overflow error
/// case
TEST_F(ccrc_UT, CCrcJ1850_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrcJ1850 crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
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

/// @brief call calc of "CCrc8H2F_calc" class for the init value overflow error
/// case
TEST_F(ccrc_UT, CCrc8H2F_calc_init_overflow)
{
    utils::CCrc8H2F crc;
    auto result = crc.calc(nullptr, 0U, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrc8H2F_calc" class
TEST_F(ccrc_UT, CCrc8H2F_calc_string)
{
    utils::CCrc8H2F crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC8H2F(_, _, _, _)).WillOnce(Return(49U));
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(49U, result.Value());
}

/// @brief call calc of "CCrc8H2F_calc" class for the init value overflow error
/// case
TEST_F(ccrc_UT, CCrc8H2F_calc_string_init_overflow)
{
    utils::CCrc8H2F crc;
    utils::pmr::String data {};
    auto result = crc.calc(data, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrc8H2F_calc" class for the string length overflow
/// error case
TEST_F(ccrc_UT, CCrc8H2F_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrc8H2F crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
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

/// @brief call calc of "CCrcCCITFalse_calc" class for the init value overflow
/// error case
TEST_F(ccrc_UT, CCrcCCITFalse_calc_init_overflow)
{
    utils::CCrcCCITFalse crc;
    auto result = crc.calc(nullptr, 0U, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcCCITFalse_calc" class
TEST_F(ccrc_UT, CCrcCCITFalse_calc_string)
{
    utils::CCrcCCITFalse crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC16(_, _, _, _)).WillOnce(Return(500U));
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500U, result.Value());
}

/// @brief call calc of "CCrcCCITFalse_calc" class for the init value overflow
/// error case
TEST_F(ccrc_UT, CCrcCCITFalse_calc_string_init_overflow)
{
    utils::CCrcCCITFalse crc;
    utils::pmr::String data {};
    auto result = crc.calc(data, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcCCITFalse_calc" class for the string length
/// overflow error case
TEST_F(ccrc_UT, CCrcCCITFalse_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrcCCITFalse crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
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

/// @brief call calc of "CCrcEthernet_calc" class for the init value overflow
/// error case
TEST_F(ccrc_UT, CCrcEthernet_calc_init_overflow)
{
    utils::CCrcEthernet crc;
    auto result = crc.calc(nullptr, 0U, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcEthernet_calc" class
TEST_F(ccrc_UT, CCrcEthernet_calc_string)
{
    utils::CCrcEthernet crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32(_, _, _, _)).WillOnce(Return(500000U));
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000U, result.Value());
}

/// @brief call calc of "CCrcEthernet_calc" class for the init value overflow
/// error case
TEST_F(ccrc_UT, CCrcEthernet_calc_string_init_overflow)
{
    utils::CCrcEthernet crc;
    utils::pmr::String data {};
    auto result = crc.calc(data, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrcEthernet_calc" class for the string length overflow
/// error case
TEST_F(ccrc_UT, CCrcEthernet_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrcEthernet crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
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

/// @brief call calc of "CCrc32P4_calc" class for the init value overflow error
/// case
TEST_F(ccrc_UT, CCrc32P4_calc_init_overflow)
{
    utils::CCrc32P4 crc;
    auto result = crc.calc(nullptr, 0U, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrc32P4_calc" class
TEST_F(ccrc_UT, CCrc32P4_calc_string)
{
    utils::CCrc32P4 crc;
    EXPECT_CALL(*mockCrcFuncsPtr, Crc_CalculateCRC32P4(_, _, _, _)).WillOnce(Return(500023U));
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500023U, result.Value());
}

/// @brief call calc of "CCrc32P4_calc" class for the init value overflow error
/// case
TEST_F(ccrc_UT, CCrc32P4_calc_string_init_overflow)
{
    utils::CCrc32P4 crc;
    utils::pmr::String data {};
    auto result = crc.calc(data, std::numeric_limits<uint64_t>::max(), true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief call calc of "CCrc32P4_calc" class for the string length overflow
/// error case
TEST_F(ccrc_UT, CCrc32P4_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrc32P4 crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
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
    utils::pmr::String data {};
    auto result = crc.calc(data, 0U, true);
    ASSERT_TRUE(result);
    EXPECT_EQ(500000000ULL, result.Value());
}

/// @brief call calc of "CCrc0x42F0E1EBA9EA3693_calc" class
TEST_F(ccrc_UT, CCrc0x42F0E1EBA9EA3693_calc_string_length_overflow)
{
    std::use_stub = true;
    std::stub_limit_max_value = 0;
    utils::CCrc0x42F0E1EBA9EA3693 crc;
    utils::pmr::String data { "a" };
    auto result = crc.calc(data, 0U, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

}  // namespace ccrc_ut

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
