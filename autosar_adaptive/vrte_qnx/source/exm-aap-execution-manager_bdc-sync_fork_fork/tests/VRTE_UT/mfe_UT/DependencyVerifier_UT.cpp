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
/// @file      DependencyVerifier_UT.cpp
/// @brief     Unit tests for the DependencyVerifier class
/// @author    Shota Inoue
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/DependencyVerifier.hpp"
#include "ldr/LoaderDependency.hpp"
#include "ldr/InstanceIf.hpp"

#include "mocks/Mock_ManifestFrontEnd.hpp"
#include "mocks/Mock_InstanceIf.hpp"

namespace exm
{
namespace testing
{

/// @brief   Fixture for testing the mfe_unit - DependencyVerifier

/// @page DependencyVerifier_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DependencyVerifier_UT
///      :id: TS_UT_DependencyVerifier
///      :status: drafted
///      :tests: SC_EXM_MFE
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
///         This unit test case is to verify the functionalities of DependencyVerifier_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for DependencyVerifier_UT class.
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
///      .. doxygenpage:: DependencyVerifier_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    DependencyVerifier_UT
class DependencyVerifier_UT : public ::testing::Test
{
public:
    DependencyVerifier_UT() {}
    virtual ~DependencyVerifier_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        depVerify = new mfe::DependencyVerifier(mockMfe);

        instance.set_dbid(1);
        instance.state_machine.set_state(exm::ldr::InstanceState::INSTALLING);
        instance.state_machine.set_state(exm::ldr::InstanceState::INSTALLED);

        EXPECT_CALL(mockMfe, GetAppInstanceById(::testing::_)).WillRepeatedly(::testing::Return(nullptr));

        EXPECT_CALL(mockMfe, GetAppInstanceById(1)).WillRepeatedly(::testing::Return(&instance));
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
        delete depVerify;
    }

    mfe::DependencyVerifier* depVerify;
    ldr::Instance instance;
    ldr::Instance depInstance;

    Mock_ManifestFrontEnd mockMfe;
    Mock_InstanceIf mockInstance;
};

/// @page DependencyVerifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for DependencyVerifier get null instance**
///
/// @endverbatim
/// @}
TEST_F(DependencyVerifier_UT, DependencyVerifier_nullInstance)
{
    depInstance.set_dbid(2);
    instance.add_dependency(static_cast<ldr::InstanceIf*>(&depInstance), exm::ldr::Dependency::Type::RUNNING);

    ASSERT_EQ(depVerify->Verify(), StdReturnType::FATAL_ERROR);
}

/// @page DependencyVerifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for DependencyVerifier get invalid instance**
///
/// @endverbatim
/// @}
TEST_F(DependencyVerifier_UT, DependencyVerifier_invalidInstance)
{
    depInstance.set_dbid(utils::PROCESS_MAX + 1);
    instance.add_dependency(static_cast<ldr::InstanceIf*>(&depInstance), exm::ldr::Dependency::Type::RUNNING);

    ASSERT_EQ(depVerify->Verify(), StdReturnType::GENERAL_ERROR);
}

} // namespace testing
} // namespace exm
