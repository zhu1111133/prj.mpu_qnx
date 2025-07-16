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
/// @file      Memory_UT.cpp
/// @brief     Unit tests for the Memory class
/// @author    Masato Ieda
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "utils/memory.hpp"

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of Memory

/// @page Memory_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Memory_UT
///      :id: TS_UT_Memory
///      :status: drafted
///      :tests: SC_EXM_UTILS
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
///         This unit test case is to verify the functionalities of Memory class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Memory class.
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
///      .. doxygenpage:: Memory_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Memory_UT
class Memory_UT : public ::testing::Test
{
public:
    Memory_UT() {}
    virtual ~Memory_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}

    utils::placed_ptr<int32_t> ptr; // Object under test
};

// Class used to enable testing
class TempClass
{
public:
    TempClass(int8_t arg1, int8_t arg2) : temp1_(arg1), temp2_(arg2) {}
    int8_t temp1_;
    int8_t temp2_;
};

/// @page Memory_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Dereference pointer**
///
/// @endverbatim
/// @}
TEST_F(Memory_UT, DereferencePointer)
{
    ASSERT_EQ(&ptr.operator*(), nullptr);
    ASSERT_EQ(ptr.operator->(), nullptr);
    ptr.reset();
    ASSERT_NE(ptr.operator->(), nullptr);
}

/// @page Memory_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reset object (Call the reset function twice to pass a route that prevents memory leaks within the reset function)**
///
/// @endverbatim
/// @}
TEST_F(Memory_UT, ResetObject)
{
    ptr.reset();
    ASSERT_EQ(static_cast<bool>(ptr), true);
    ptr.reset();
}

/// @page Memory_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Destroy Object**
///
/// @endverbatim
/// @}
TEST_F(Memory_UT, DestroyObject)
{
    ptr.reset();
    ASSERT_EQ(static_cast<bool>(ptr), true);
    ptr.destroy();
    ASSERT_EQ(static_cast<bool>(ptr), false);
}

/// @page Memory_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Not destroy Object**
///
/// @endverbatim
/// @}
TEST_F(Memory_UT, NotDestroyObject)
{
    ptr.destroy();
    ASSERT_EQ(static_cast<bool>(ptr), false);
}

/// @page Memory_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Not destroy Object**
///
/// @endverbatim
/// @}
TEST_F(Memory_UT, CtorWithArgs)
{
    utils::placed_ptr<TempClass> ptr1(0x00, 0x01);
    ptr.destroy();
    EXPECT_EQ(static_cast<bool>(ptr1->temp1_), 0x00);
    EXPECT_EQ(static_cast<bool>(ptr1->temp2_), 0x01);
}

} // namespace testing
} // namespace exm
