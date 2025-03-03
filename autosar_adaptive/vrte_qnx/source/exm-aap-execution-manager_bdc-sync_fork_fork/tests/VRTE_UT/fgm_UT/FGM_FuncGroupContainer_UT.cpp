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
/// @file      FGM_FuncGroupContainer_UT.cpp
/// @brief     Unit tests for the FuncGroupContainer class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_ICriticalError.hpp"

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgm/FuncGroupContainer.hpp"
#undef private

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroup.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for unit testing of the FGM_FuncGroupContainer_UT class.
///
/// @page FGM_FuncGroupContainer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_FuncGroupContainer_UT
///      :id: TS_UT_FGM_FuncGroupContainer
///      :status: accepted
///      :tests: SC_EXM_FGM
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
///         This unit test case is to verify the  functionalities of FGM_FuncGroupContainer_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FGM_FuncGroupContainer_UT class.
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
///      .. doxygenpage:: FGM_FuncGroupContainer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FGM_FuncGroupContainer_UT
class FGM_FuncGroupContainer_UT : public ::testing::Test
{
public:
    FGM_FuncGroupContainer_UT()
            : funcGroupContainer(appInstCtrl, staticDataAccssr, reporter),
              appInstCtrl(appInstanceWorker, staticDataAccssr, funcGroupContainer, reporter)
    {
    }

    virtual void SetUp() override {}

    virtual void TearDown() override {}

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    Mock_IFuncGroupNotificator funcGroupNotif;
    fgm::FuncGroupContainer funcGroupContainer;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    fgm::AppInstanceController appInstCtrl;
};

/// @page FGM_FuncGroupContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: StartAppInst with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupContainer_UT, GetFuncGroupInstanceMutexFails)
{
    FailLockingIn(1);
    fgm::FuncGroup funcGroup;
    fgm::FuncGroup* pfuncGroup = &funcGroup;
    funcGroupContainer.GetFuncGroupInstance(FuncGroupId::FIRST_VALID_ID, pfuncGroup);
}

} // namespace testing
} // namespace exm
