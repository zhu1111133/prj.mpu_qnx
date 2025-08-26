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

#include "gtest/gtest.h"

#include "utils/IpcClient.hpp"

namespace exm
{
namespace testing
{

/// @brief Fixture for IpcClient unit testing
///
/// @page IpcClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IpcClient_UT
///      :id: TS_UT_IpcClient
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
///         This test is focusing on IpcChannel and IpcClient class.
///
///      **Test Design**
///
///         Google test for IpcClient class.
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
///      .. doxygenpage:: IpcClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    IpcClient_UT
class IpcClient_UT : public ::testing::Test
{
public:
    /*! \brief UTILS Ipc Test Constructor
     *
     */
    IpcClient_UT() {}

    /*! \brief UTILS Ipc Test Destructor
     *
     */
    virtual ~IpcClient_UT() {}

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
     */
    virtual void TearDown() {}
};

/// @page IpcClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assigning same object for increasing coverage**
///
/// @endverbatim
/// @}
TEST_F(IpcClient_UT, AssigningSameIpcClientObject)
{
    utils::IpcClient ipcClient;
    ipcClient = ipcClient;
}

} // namespace testing
} // namespace exm
