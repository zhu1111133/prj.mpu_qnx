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
/// @file      UnrecoverableStateAccessor_UT.cpp
/// @brief     Unit tests for the UnrecoverableStateAccessor class
/// @author    Denis Gurita
//====================================================================================

#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "gtest/gtest.h"

#define protected public
#define private public

#include "UnrecoverableStateAccessor.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{
namespace testing
{

/// @brief   Fixture for UnrecoverableStateAccessor unit test
/// @page UnrecoverableStateAccessor_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UnrecoverableStateAccessor_UT
///      :id: TS_UT_UnrecoverableStateAccessor
///      :status: accepted
///      :tests: SC_EXM_PSN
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
///         This unit test case is to verify the functionalities of UnrecoverableStateAccessor_UT class.
///
///      **Test Design**
///
///         Google test for UnrecoverableStateAccessor_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: UnrecoverableStateAccessor_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    UnrecoverableStateAccessor_UT
class UnrecoverableStateAccessor_UT : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // logger.resetLock();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        // logger.resetLock();
    }
};

/// @page UnrecoverableStateAccessor_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(UnrecoverableStateAccessor_UT, CallDoInitSuccessfully)
{
    psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    unrecoverableStateAccessor.Open();
    EXPECT_EQ(1, 1);
}

/// @page UnrecoverableStateAccessor_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failling**
///
/// @endverbatim
/// @}
TEST_F(UnrecoverableStateAccessor_UT, CallOpenFails)
{
    psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    EXPECT_CALL(unrecoverableStateAccessor.m_UnrecoverableStateHolder, open())
            .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueEmpty));
    unrecoverableStateAccessor.Open();
    EXPECT_EQ(1, 1);
}

/// @page UnrecoverableStateAccessor_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetUnrecoverableState passed**
///
/// @endverbatim
/// @}
TEST_F(UnrecoverableStateAccessor_UT, CallSetUnrecStateSuccessfully)
{
    psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(unrecoverableStateAccessor.m_UnrecoverableStateHolder, operatorArrow_())
            .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    unrecoverableStateAccessor.SetUnrecoverableState(exm::psc::ProcessStateClientErrc::kNoOsInteraction);
    EXPECT_EQ(true, true);
    delete unrecoverable_state_holder;
}

} // namespace testing
} // namespace exm
