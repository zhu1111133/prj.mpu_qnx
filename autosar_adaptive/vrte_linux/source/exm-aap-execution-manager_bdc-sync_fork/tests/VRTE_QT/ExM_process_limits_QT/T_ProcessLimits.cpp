//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   limitTypeAddSpace.cpp
/// @brief  Integration test for checking RLIMIT configuration
/// @copyright Robert Bosch GmbH 2019
/// @author    Avnish Kasbi
//=============================================================================
//=============================================================================
#include "ara/exec/execution_client.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test_support.hpp"
#include "AraExecMacros.hpp"

#include "exm_config/src/TestConfig.hpp"
#include <cstdlib>
#include <unistd.h>
#include <sys/resource.h>


TEST(ProcessLimits, LimitTypeAdrSpace)
{
        if(const char* env_p = std::getenv("LD_LIBRARY_PATH"))
        std::cout << "LimitTypeAdrSpace dir LD_LIBRARY_PATH is: " << env_p << '\n';
    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_AS, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_AS_LIMIT);
}

TEST(ProcessLimits, LimitTypeCPU)
{
        if(const char* env_p = std::getenv("LD_LIBRARY_PATH"))
        std::cout << "LimitTypeCPU dir LD_LIBRARY_PATH is: " << env_p << '\n';
    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_CPU, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_CPU_LIMIT);
}

TEST(ProcessLimits, LimitTypeHeap)
{
        if(const char* env_p = std::getenv("LD_LIBRARY_PATH"))
        std::cout << "LimitTypeHeap dir LD_LIBRARY_PATH is: " << env_p << '\n';
    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_DATA, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_HEAP_LIMIT);
}

TEST(ProcessLimits, LimitTypeAll)
{
        if(const char* env_p = std::getenv("LD_LIBRARY_PATH"))
        std::cout << "LimitTypeAll dir LD_LIBRARY_PATH is: " << env_p << '\n';
    struct rlimit curr_limits;
    uint8_t ret = getrlimit(RLIMIT_DATA, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_HEAP_LIMIT);

    ret = getrlimit(RLIMIT_AS, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_AS_LIMIT);

    ret = getrlimit(RLIMIT_CPU, &curr_limits);

    ASSERT_EQ(ret, 0);
    ASSERT_EQ(curr_limits.rlim_max, TEST_PARAM_CPU_LIMIT);
}