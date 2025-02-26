//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      NumCores_UT.cpp
/// @brief     Unit tests for NumCores class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#ifdef __QNX__
#include "MockPosix.hpp"
#endif
#include "utils/NumCores.hpp"
#include "UnmockPosix.hpp"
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
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This test is focusing on NumCores class.
///
///      **Test Design**
///
///         Google test for NumCores class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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
#ifdef __QNX__
    void SetUp() override
    {
        mock_posix = new MockPosix();
    }
    
    void TearDown() override
    {
        delete mock_posix;
        mock_posix = nullptr;
    }
#endif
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
#else

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: num_cpu is 0**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, NumCoresZero)
{
    syspage_entry sys_page_res{};
    syspage_entry* sys_page_ptr = &sys_page_res;
    EXPECT_CALL(*mock_posix, GetSyspagePtr)
        .WillOnce( ::testing::Return(sys_page_ptr));
    const utils::NumCores myCores;
    EXPECT_EQ(myCores.GetValue(),1);
}

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: num_cpu is 2**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, NumCoresTwo)
{
    syspage_entry sys_page_res{};
    sys_page_res.num_cpu = 2;
    syspage_entry* sys_page_ptr = &sys_page_res;
    EXPECT_CALL(*mock_posix, GetSyspagePtr)
        .WillOnce( ::testing::Return(sys_page_ptr));
    const utils::NumCores myCores;
    EXPECT_EQ(myCores.GetValue(), 2);
}

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Validate Mask For Mask With Core Bits That Dont Exist**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, FailsValidateMaskForMaskWithCoreBitsThatDontExist)
{  
    syspage_entry sys_page_res{};
    syspage_entry* sys_page_ptr = &sys_page_res;
    EXPECT_CALL(*mock_posix, GetSyspagePtr)
        .WillOnce( ::testing::Return(sys_page_ptr));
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
    syspage_entry sys_page_res{};
    syspage_entry* sys_page_ptr = &sys_page_res;
    EXPECT_CALL(*mock_posix, GetSyspagePtr)
        .WillOnce( ::testing::Return(sys_page_ptr));
    const utils::NumCores myCores;
    EXPECT_ERR(myCores.ValidateMask(0));
}

/// @page NumCores_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Validate Mask For Mask one**
///
/// @endverbatim
/// @}
TEST_F(NumCores_UT, FailsValidateMaskForOneMask)
{
    syspage_entry sys_page_res{};
    syspage_entry* sys_page_ptr = &sys_page_res;
    EXPECT_CALL(*mock_posix, GetSyspagePtr)
        .WillOnce( ::testing::Return(sys_page_ptr));
    const utils::NumCores myCores;
    EXPECT_EQ(myCores.ValidateMask(1), StdReturnType::OK);
}
#endif

} // namespace testing
} // namespace exm
