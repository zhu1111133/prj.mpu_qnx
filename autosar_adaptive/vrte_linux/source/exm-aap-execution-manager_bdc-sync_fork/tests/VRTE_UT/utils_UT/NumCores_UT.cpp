//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      NumCores_UT.cpp
/// @brief     UTILS Test Cases for NumCores
/// @copyright Robert Bosch GmbH  2019
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "utils/NumCores.hpp"
#include "function_replacement/SysConf.hpp"

namespace exm
{
namespace testing
{
/// @brief Fixture for NumCores unit testing
///
/// @page NumCores_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: NumCores_UT
///      :id: TS_UT_NumCores
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on NumCores class.
///
///      **Test Design**
///
///          Google test for NumCores class.
///
///      **Test cases**
///
///      .. doxygenpage:: NumCores_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    NumCores_UT
class NumCores_UT : public ::testing::Test
{
};

#ifndef __QNX__

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use All Cores If Sys Conf Fails**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, UseAllCoresIfSysConfFails)
{
    FailSysConfIn(1, -1);
    const utils::NumCores failedCores;
    const uint32_t maxCores = utils::NumCores::MAX;
    EXPECT_EQ(failedCores.GetValue(), maxCores);
}

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Use One Core If We Have Zero Cores**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, UseOneCoreIfWeHaveZeroCores)
{
    FailSysConfIn(1, 0);
    const utils::NumCores zeroCores;
    EXPECT_EQ(zeroCores.GetValue(), 1u);
}

#endif

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Validate Mask For Mask With Core Bits That Dont Exist**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, FailsValidateMaskForMaskWithCoreBitsThatDontExist)
{
    const utils::NumCores myCores;
    if (myCores.GetValue() != utils::NumCores::MAX)
    {
        EXPECT_ERR(myCores.ValidateMask(0xFFFFFFFF));
    }
}

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Validate Mask For Zero Mask**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, FailsValidateMaskForZeroMask)
{
    const utils::NumCores myCores;
    EXPECT_ERR(myCores.ValidateMask(0));
}

} // namespace
} // namespace exm
