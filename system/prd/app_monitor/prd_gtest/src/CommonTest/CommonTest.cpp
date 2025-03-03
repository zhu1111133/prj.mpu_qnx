#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "prd_node.hpp"

namespace prd
{
namespace testing
{
class CommonTest : public ::testing::Test
{
public:
    CommonTest()
    {
    }
    ~CommonTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
};

enum class State : uint16_t
{
    A,
    B
};

TEST(CommonTest, enum_2_int)
{
    EXPECT_EQ(enum_2_int(State::A), 0u);
    EXPECT_EQ(enum_2_int(State::B), 1u);
}


}
}
