#include "gtest/gtest.h"
#include "sd_defines.h"
#include <ara/core/map.h>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDDefinesTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src1 = std::make_pair("192.168.1.10", 6001);
        dst1 = std::make_pair("192.168.1.11", 6002);
        src2 = std::make_pair("255.255.255.240", 6001);
        dst2 = std::make_pair("255.255.255.241", 6002);
    }
    virtual void TearDown() override
    {
    }
    ip_endpoint_t src1, dst1, src2, dst2;
};

///
/// @brief Tests the behavior of operator==
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when endpoints are equal
/// - return FALSE when endpoints are not equal
///
TEST_F(SDDefinesTest, EqualOperatorTest)
{
    src_dst_endpoint_s endpoint1;
    src_dst_endpoint_s endpoint2;

    // confirm the result when endpoint1 == endpoint2
    EXPECT_TRUE(endpoint1 == endpoint2);

    endpoint1.src_endpoint = src1;
    endpoint1.dst_endpoint = dst1;

    // confirm the result when endpoint1 > endpoint2
    EXPECT_FALSE(endpoint1 == endpoint2);

    endpoint2.src_endpoint = src2;
    endpoint2.dst_endpoint = dst2;

    // confirm the result when endpoint1 < endpoint2
    EXPECT_FALSE(endpoint1 == endpoint2);
}

///
/// @brief Tests the behavior of operator<
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when endpoint1 < endpoint2
/// - return FALSE when endpoint1 >= endpoint2
///
TEST_F(SDDefinesTest, LessThanOperatorTest)
{
    src_dst_endpoint_s endpoint1;
    src_dst_endpoint_s endpoint2;

    // confirm the result when endpoint1 == endpoint2
    EXPECT_FALSE(endpoint1 < endpoint2);

    endpoint1.src_endpoint = src1;
    endpoint1.dst_endpoint = dst1;

    // confirm the result when endpoint1 > endpoint2
    EXPECT_FALSE(endpoint1 < endpoint2);

    endpoint2.src_endpoint = src2;
    endpoint2.dst_endpoint = dst2;

    // confirm the result when endpoint1 < endpoint2
    EXPECT_TRUE(endpoint1 < endpoint2);
}

///
/// @brief Tests the behavior of operator<
/// when src_dst_endpoint_s is used as map key
///
/// Expected:
/// - keys are sorted in ascending order
///
TEST_F(SDDefinesTest, StructAsMapKeyTest)
{
    ara::core::Map<src_dst_endpoint_s, int> sample_map;
    const src_dst_endpoint_s key1{src1, dst1};
    const src_dst_endpoint_s key2{src2, dst2};
    const int value1 = 1;
    const int value2 = 2;
    int key_itr = 1;

    sample_map[key2] = value2;
    sample_map[key1] = value1;

    for (const auto& keys : sample_map)
    {
        ASSERT_EQ(keys.second, key_itr);
        key_itr++;
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara