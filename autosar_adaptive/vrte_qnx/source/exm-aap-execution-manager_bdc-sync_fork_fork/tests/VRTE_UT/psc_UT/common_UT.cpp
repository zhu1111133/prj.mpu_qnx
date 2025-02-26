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
/// @file      common_UT.cpp
/// @brief     Unit tests for common.hpp
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "gtest/gtest.h"

#include "exm/psc/common.hpp"

namespace exm
{
namespace testing
{

/// @page common_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: common_UT
///      :id: TS_UT_common
///      :status: accepted
///      :tests: SC_EXM_PSC
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of common class.
///
///      **Test Design**
///
///         Google test for common class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | index               | Valid        | UINT32_MAX+1<=index<=UINT32_MAX  | | PROCESS_MAX: `getProc_wrong_index`                            |
///         |                     |              |                                  | | UINT32_MAX: `getProc_max_index`                               |
///         |                     |              |                                  | | UINT32_MAX+1: `getProc_min_index`                             |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index               | Valid        | UINT32_MAX+1<=index<=UINT32_MAX  | | FUNCTION_GROUP_STATE_MAX: `getState_wrong_index`              |
///         |                     |              |                                  | | UINT32_MAX: `getState_max_index`                              |
///         |                     |              |                                  | | UINT32_MAX+1: `getState_min_index`                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index               | Valid        | UINT32_MAX+1<=index<=UINT32_MAX  | | PROCESS_MAX: `setProc_wrong_index`              |
///         |                     |              |                                  | | UINT32_MAX: `setProc_max_index`                              |
///         |                     |              |                                  | | UINT32_MAX+1: `setProc_min_index`                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index               | Valid        | UINT32_MAX+1<=index<=UINT32_MAX  | | FUNCTION_GROUP_STATE_MAX: `setState_wrong_index`              |
///         |                     |              |                                  | | UINT32_MAX: `setState_max_index`                              |
///         |                     |              |                                  | | UINT32_MAX+1: `setState_min_index`                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: common_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    common_UT
class common_UT : public ::testing::Test
{

};

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getProc_wrong_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t wrong_index{psc::PROCESS_MAX};
    EXPECT_EQ(proc_db.getProc(wrong_index, &path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getProc_max_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t max_index{UINT32_MAX};
    EXPECT_EQ(proc_db.getProc(max_index, &path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getProc_min_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t min_index{UINT32_MAX + 1};
    EXPECT_EQ(proc_db.getProc(min_index, &path), true);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getState_wrong_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t wrong_index{psc::FUNCTION_GROUP_STATE_MAX};
    EXPECT_EQ(proc_db.getState(wrong_index, &path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getState_max_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t max_index{UINT32_MAX};
    EXPECT_EQ(proc_db.getState(max_index, &path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::getState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, getState_min_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t min_index{UINT32_MAX+1};
    EXPECT_EQ(proc_db.getState(min_index, &path), true);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setProc_wrong_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t wrong_index{psc::PROCESS_MAX};
    EXPECT_EQ(proc_db.setProc(wrong_index, path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setProc_max_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t max_index{UINT32_MAX};
    EXPECT_EQ(proc_db.setProc(max_index, path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setProc()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setProc_min_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t min_index{UINT32_MAX+1};
    EXPECT_EQ(proc_db.setProc(min_index, path), true);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setState_wrong_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t wrong_index{psc::FUNCTION_GROUP_STATE_MAX};
    EXPECT_EQ(proc_db.setState(wrong_index, path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setState_max_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t max_index{UINT32_MAX};
    EXPECT_EQ(proc_db.setState(max_index, path), false);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, setState_min_index)
{
    psc::ProcessDatabase proc_db{};
    psc::ARPathStruct path{};
    uint32_t min_index{UINT32_MAX+1};
    EXPECT_EQ(proc_db.setState(min_index, path), true);
}

/// @page common_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessDatabase::setState()**
///
/// @endverbatim
/// @}
TEST_F(common_UT, GetUnrecoverableState)
{
    psc::UnrecoverableState state;
    EXPECT_EQ(state.GetUnrecoverableState(), static_cast<exm::psc::ProcessStateClientErrc>(-1));
}

} // namspace testing
} // namespace exm