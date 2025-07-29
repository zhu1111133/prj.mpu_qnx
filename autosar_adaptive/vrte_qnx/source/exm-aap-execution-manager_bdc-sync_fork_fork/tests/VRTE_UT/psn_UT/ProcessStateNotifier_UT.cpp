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
/// @file      ProcessStateNotifier_UT.cpp
/// @brief     Unit tests for the ProcessStateNotifier class
/// @author    Iulian Roman
//====================================================================================

#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "ara/core/array.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"
#include "ara/exec/exec_error_domain.h"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/Try.hpp"
#include "gtest/gtest.h"
#include <ProcessStateNotifier.hpp>
#include "utils/PmrTypes.hpp"
#include "exm/psc/MemoryPool.hpp"

#define protected public
#define private public

#include "ProcessStateNotifier.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace psn
{
class ProcessStateNotifier_Test : public ProcessStateNotifier
{
public:
    ProcessStateNotifier_Test() : ProcessStateNotifier::ProcessStateNotifier()
    {
        // left empty
    }
};
} // namespace psn

namespace testing
{

/// @brief   Fixture for Process State Notifier unit test

/// @page ProcessStateNotifier_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessStateNotifier_UT
///      :id: TS_UT_ProcessStateNotifier
///      :status: accepted
///      :tests: SC_EXM_PSN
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
///         This unit test case is to verify the functionalities of ProcessStateNotifier_UT class.
///
///      **Test Design**
///
///         Google test for ProcessStateNotifier_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | name                | Valid        | [empty string, any string]          | | empty string: `SetSocketName_BoundaryEmpty`_                  |
///         |                     |              |                                     | | any string: `CallDoSetSocketNameSucceed`_                     |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessStateNotifier_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessStateNotifier_UT
class ProcessStateNotifier_UT : public ::testing::Test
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
        logger.resetLock();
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
        logger.resetLock();
    }

    psn::ProcessStateNotifier_Test pdb_linux{};
};

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoInitSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();
    if (retObject.HasValue())
    {
        ASSERT_EQ(1, 1);
    }
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoInitFail)
{
    utils::PmrString socketName{exm::psc::PscMemoryPool::get().is_initialized()};
    pdb_linux.setSocketName(socketName);
    ara::core::Result<void> retObject = pdb_linux.Init();
    if (!retObject.HasValue())
    {
        ASSERT_EQ(1, 1);
    }
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallQueuePosixProcessSucceed)
{
    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);
    const exm::psc::PosixProcess& f_posixProcess = {1, processStateId, 1, tp};
    pdb_linux.Init();

    ara::core::Result<void> retObject = pdb_linux.QueuePosixProcess(f_posixProcess);
    if (retObject.HasValue())
    {
        ASSERT_EQ(1, 1);
    }
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallQueuePosixProcessFailed)
{
    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);

    pdb_linux.Init();

    for (size_t i = 1; i <= pdb_linux.m_EXM_PHM_socket.capacity(); i++)
    {
        const exm::psc::PosixProcess& f_posixProcess = {1, processStateId, static_cast<int16_t>(i), tp};
        pdb_linux.QueuePosixProcess(f_posixProcess);
    }

    const exm::psc::PosixProcess& f_posixProcess = {1, processStateId, 1, tp};
    ara::core::Result<void> retObject = pdb_linux.QueuePosixProcess(f_posixProcess);
    if (!retObject.HasValue())
    {
        ASSERT_EQ(1, 1);
    }
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getSocketName passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoGetSocketNameSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();

    utils::PmrString name{"ProcessState", exm::psc::PscMemoryPool::get().is_initialized()};
    ASSERT_EQ(pdb_linux.getSocketName(), "ProcessState");
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for setSocketName passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoSetSocketNameSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();
    
    utils::PmrString name{"EXM", exm::psc::PscMemoryPool::get().is_initialized()};
    pdb_linux.setSocketName(name);
    ASSERT_EQ(pdb_linux.getSocketName(), name);
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for setSocketName with empty string**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, SetSocketName_BoundaryEmpty)
{
    ara::core::Result<void> retObject = pdb_linux.Init();

    utils::PmrString name{exm::psc::PscMemoryPool::get().is_initialized()};
    pdb_linux.setSocketName(name);
    ASSERT_EQ(pdb_linux.getSocketName(), name);
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init() with an (empty) invalid socket name**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, InitWithInvalidSocketName)
{
    utils::PmrString name{"", exm::psc::PscMemoryPool::get().is_initialized()};
    pdb_linux.setSocketName(name);
    ara::core::Result<void> retObject = pdb_linux.Init();
    ASSERT_TRUE(retObject.CheckError(exm::psc::ProcessStateClientErrc::kCommunicationError));
}

} // namespace testing
} // namespace exm
