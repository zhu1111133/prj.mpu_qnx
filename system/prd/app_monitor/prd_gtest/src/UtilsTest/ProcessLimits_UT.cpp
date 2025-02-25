#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "utils/ProcessLimits.hpp"
#undef private

//#include "test_support.hpp"
#include "FileSync.hpp"

extern "C" void __gcov_flush();

namespace prd
{
namespace testing
{

class ProcessLimits_UT : public ::testing::Test
{
public:

    utils::ProcessLimits limits;    // Object under test
    ~ProcessLimits_UT() noexcept override
    {
    }   
    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }
};

TEST_F(ProcessLimits_UT, push_limit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.push_limit(tlimit),true);
}

TEST_F(ProcessLimits_UT, push_limitWhenTypeAlreadySet)
{
    utils::ProcessLimit tlimit_stack0(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.push_limit(tlimit_stack0),true);

    utils::ProcessLimit tlimit_stack1(utils::ProcessLimit::LimitType::STACK,1000);
    ASSERT_EQ(limits.push_limit(tlimit_stack1),false);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU,10);
    ASSERT_EQ(limits.push_limit(tlimit_cpu),true);
}

TEST_F(ProcessLimits_UT, push_limitWithInvalidType)
{
    utils::ProcessLimit tlimit_invalid(utils::ProcessLimit::LimitType::INVALID,100);
    ASSERT_EQ(limits.push_limit(tlimit_invalid),false);
}

TEST_F(ProcessLimits_UT, get_value_by)
{
    utils::ProcessLimit::LimitValue limitValue;

    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.push_limit(tlimit_stack),true);

    utils::ProcessLimit tlimit_cpu(utils::ProcessLimit::LimitType::CPU,1);
    ASSERT_EQ(limits.push_limit(tlimit_cpu),true);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE,10);
    ASSERT_EQ(limits.push_limit(tlimit_addressspace),true);

    bool rv = limits.get_value_by(utils::ProcessLimit::LimitType::STACK, limitValue) ;

    ASSERT_EQ(rv, true);
    ASSERT_EQ(limitValue, 100U);

    rv = limits.get_value_by(utils::ProcessLimit::LimitType::CPU, limitValue) ;

    ASSERT_EQ(rv, true);
    ASSERT_EQ(limitValue, 1U);

    rv = limits.get_value_by(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue) ;

    ASSERT_EQ(rv, true);
    ASSERT_EQ(limitValue, 10U);

}

TEST_F(ProcessLimits_UT, GetLimitByTypeNotYetSet)
{
    utils::ProcessLimit::LimitValue limitValue = 0U;
    utils::ProcessLimit tlimit_stack(utils::ProcessLimit::LimitType::STACK,100);
    ASSERT_EQ(limits.push_limit(tlimit_stack),true);

    utils::ProcessLimit tlimit_addressspace(utils::ProcessLimit::LimitType::ADDRESSSPACE,10);
    ASSERT_EQ(limits.push_limit(tlimit_addressspace),true);

    bool rv = limits.get_value_by(utils::ProcessLimit::LimitType::CPU, limitValue) ;

    ASSERT_EQ(rv, false);
    ASSERT_EQ(limitValue, 0U);

}

TEST_F(ProcessLimits_UT, test_operator_equal)
{
    utils::ProcessLimit tlimit_invalid(utils::ProcessLimit::LimitType::INVALID,100);
    utils::ProcessLimit tlimit_invalid_1(utils::ProcessLimit::LimitType::INVALID,100);
    tlimit_invalid = tlimit_invalid;
    tlimit_invalid = tlimit_invalid_1;

    utils::ProcessLimits t1;
    utils::ProcessLimits t2;
    t1 = t1;
    t1 = t2;
}

} // testing
} // prd
