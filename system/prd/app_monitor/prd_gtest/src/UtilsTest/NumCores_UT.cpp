#include "gtest/gtest.h"
#include "TestMacros.hpp"
#define private public
#include "utils/NumCores.hpp"
#undef private

#include "function_replacement/SysConf.hpp"


namespace prd
{
namespace testing
{

class UTILS_NumCores : public ::testing::Test
{
    ~UTILS_NumCores() noexcept override
    {
    }     
};

TEST_F(UTILS_NumCores, UseAllCoresIfSysConfFails)
{
    FailSysConfIn(1, -1);
    const utils::NumCores failedCores;
    const uint32_t maxCores = utils::NumCores::MAX;
    EXPECT_EQ(failedCores.n_cores_, maxCores);
}

TEST_F(UTILS_NumCores, UseOneCoreIfWeHaveZeroCores)
{
    FailSysConfIn(1, 0);
    const utils::NumCores zeroCores;
    EXPECT_EQ(zeroCores.n_cores_, 1u);
}

TEST_F(UTILS_NumCores, CoreExceedMax)
{
    FailSysConfIn(1, utils::NumCores::MAX+1);
    const utils::NumCores zeroCores;
    const uint32_t maxCores = utils::NumCores::MAX;
    EXPECT_EQ(zeroCores.n_cores_, maxCores);
}

// different contexts have the different number of processes
// fix that to test the interfaces as cores >= 32, (mask & cores_as_mask) != mask) never failed
TEST_F(UTILS_NumCores, validate_maskunderControl)
{
    constexpr uint32_t PROCESS_NUM = 1u;
    FailSysConfIn(1, PROCESS_NUM);
    const utils::NumCores num_core;
    EXPECT_EQ(num_core.n_cores_, PROCESS_NUM);

    EXPECT_FALSE(num_core.validate_mask(2u));
    EXPECT_FALSE(num_core.validate_mask(0u));
    EXPECT_TRUE(num_core.validate_mask(1u));
}
TEST_F(UTILS_NumCores, validate_maskunderControlWithMAX)
{
    constexpr uint32_t PROCESS_NUM = 32u;
    FailSysConfIn(1, PROCESS_NUM);
    const utils::NumCores num_core;
    EXPECT_EQ(num_core.n_cores_, PROCESS_NUM);
    std::cout << "num_core 0x" << std::hex << num_core.to_mask() << std::endl;
}

TEST_F(UTILS_NumCores, Failsvalidate_maskForZeroMask)
{
    const utils::NumCores myCores;
    EXPECT_ERR(myCores.validate_mask(0));
}

} // namespace
} // namespace prd
