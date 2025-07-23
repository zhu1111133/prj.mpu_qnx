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
/// @file      DataBase_UT.cpp
/// @brief     Unit tests for the DataBase class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "mfe/Database.hpp"
#include "mocks/Mock_IAppInstanceFuncGroupRegistration.hpp"

namespace exm
{
namespace testing
{

/// @class    Database_UT
/// @brief   Fixture for testing the mfe_unit - StateMachine
///
/// @page Database_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Database_UT
///      :id: TS_UT_Database
///      :status: accepted
///      :tests: SC_EXM_MFE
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
///         This unit test case is to verify the functionalities of Database_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Database_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | ins_id              | Valid        | [INT32_MIN <= 0 <= INT32_MAX]    | | INT32_MIN: `instance_init_boundaryChecks`_                    |
///         |                     |              |                                  | | 0: `instance_init_boundaryChecks`_                            |
///         |                     |              |                                  | | INT32_MAX: `instance_init_boundaryChecks`_                    |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | ins_id              | Valid        | [INT32_MIN <= 0 <= INT32_MAX]    | | INT32_MIN: `instance_remove_boundaryChecks`_                  |
///         |                     |              |                                  | | 0: `instance_remove`_                                         |
///         |                     |              |                                  | | INT32_MAX: `instance_remove_boundaryChecks`_                  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | ins_id              | Valid        | [INT32_MIN <= 0 <= INT32_MAX]    | | INT32_MIN: `instance_clear_boundaryChecks`_                   |
///         |                     |              |                                  | | 0: `instance_clear_boundaryChecks`_                           |
///         |                     |              |                                  | | INT32_MAX: `instance_clear_boundaryChecks`_                   |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: Database_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class Database_UT : public ::testing::Test
{
public:
    Database_UT() {}
    virtual ~Database_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        database = new mfe::Database();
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
        delete database;
    }

    mfe::Database* database;
};

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_alloc fails due to too high instance count**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instancealloc_maxInstancesExceeded)
{
    database->n_of_inst = mfe::MAX_INSTANCES + 1;
    ASSERT_EQ(database->instance_alloc(), ldr::INVALID_ID);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_alloc passes - allocate all instances**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instancealloc_allInstances)
{
    database->n_of_inst = 0;
    for (ldr::id_t i = 0; i < static_cast<ldr::id_t>(mfe::MAX_INSTANCES); i++)
    {
        ASSERT_EQ(database->instance_alloc(), i);
    }
    ASSERT_EQ(database->n_of_inst, mfe::MAX_INSTANCES);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_alloc fails due to nullptr parameter**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_init_nullptr)
{
    ldr::id_t ins_id = 0;

    ASSERT_EQ(database->instance_init(ins_id, nullptr), StdReturnType::GENERAL_ERROR);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_alloc fails due to invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_init_invalid_argument)
{
    ldr::id_t ins_id1 = -1;
    ldr::id_t ins_id2 = exm::mfe::MAX_INSTANCES;

    ASSERT_EQ(database->instance_init(ins_id1, nullptr), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(database->instance_init(ins_id2, nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_init fail due to registering FG failed**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_init_fail)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    EXPECT_CALL(appRegistration, AddApplicationToState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    mfe::InstancePriv* instance = database->instance_getter.obj_by_id(ins_id);
    FuncGroupId fg = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsid = FuncGroupStateId::FIRST_VALID_ID;
    ASSERT_EQ(instance->staticData.AddToFunctionGroupState(fg, fgsid), 0);
    ASSERT_EQ(database->instance_init(ins_id, &appRegistration), StdReturnType::GENERAL_ERROR);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the ins_id parameter of the instance_init method**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_init_boundaryChecks)
{
    ASSERT_EQ(database->instance_init(static_cast<ldr::id_t>(INT32_MIN), nullptr), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(database->instance_init(static_cast<ldr::id_t>(0), nullptr), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(database->instance_init(static_cast<ldr::id_t>(INT32_MAX), nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the ins_id parameter of the instance_remove method**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_remove_boundaryChecks)
{
    database->n_of_inst = 0;
    ASSERT_EQ(database->instance_remove(static_cast<ldr::id_t>(INT32_MIN), nullptr), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(database->instance_remove(static_cast<ldr::id_t>(INT32_MAX), nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the ins_id parameter of the instance_clear method**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_clear_boundaryChecks)
{
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    ASSERT_EQ(database->instance_clear(static_cast<ldr::id_t>(INT32_MIN), &appRegistration), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(database->instance_clear(static_cast<ldr::id_t>(0), &appRegistration), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(database->instance_clear(static_cast<ldr::id_t>(INT32_MAX), &appRegistration), StdReturnType::INVALID_ARGUMENTS);
}


/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_remove fails**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_remove)
{
    ldr::id_t ins_id = 0;
    database->n_of_inst = 0;
    ASSERT_EQ(database->instance_remove(ins_id, nullptr), StdReturnType::GENERAL_ERROR);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_remove fails due to invalid instance id**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_remove_invalid_insid)
{
    ldr::id_t ins_id = exm::mfe::MAX_INSTANCES;
    database->n_of_inst = 0;
    ASSERT_EQ(database->instance_remove(ins_id, nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_remove fails due to deregistering FGS failed**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_remove_fail)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    mfe::InstancePriv* instance = database->instance_getter.obj_by_id(ins_id);
    FuncGroupId fg = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsid = FuncGroupStateId::FIRST_VALID_ID;

    ASSERT_EQ(instance->staticData.AddToFunctionGroupState(fg, fgsid), 0);
    ASSERT_EQ(database->instance_init(ins_id, &appRegistration), StdReturnType::OK);

    EXPECT_CALL(appRegistration, RemoveApplicationFromState(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    ASSERT_EQ(database->instance_remove(ins_id, &appRegistration), StdReturnType::GENERAL_ERROR);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_clear returns OK**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_clear_OK)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    mfe::InstancePriv* instance = database->instance_getter.obj_by_id(ins_id);
    FuncGroupId fg = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsid = FuncGroupStateId::FIRST_VALID_ID;

    ASSERT_EQ(instance->staticData.AddToFunctionGroupState(fg, fgsid), 0);
    ASSERT_EQ(database->instance_init(ins_id, &appRegistration), StdReturnType::OK);
    ASSERT_EQ(database->instance_clear(ins_id, &appRegistration), StdReturnType::OK);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_clear fails when ins_id out of range**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_clear_id_out_of_range)
{
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    ASSERT_EQ(database->instance_clear(ldr::INVALID_ID, &appRegistration), StdReturnType::INVALID_ARGUMENTS);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_clear fails when state is not exm::ldr::InstanceState::INSTALLED**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_clear_not_installed)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    ASSERT_EQ(database->instance_clear(ins_id, &appRegistration), StdReturnType::GENERAL_ERROR);
}

/// @page Database_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for instance_clear fails due to AllClearregisterFgStates failed**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_clear_fail_AllClearregisterFgStates)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    mfe::InstancePriv* instance = database->instance_getter.obj_by_id(ins_id);
    FuncGroupId fg = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsid = FuncGroupStateId::FIRST_VALID_ID;

    ASSERT_EQ(instance->staticData.AddToFunctionGroupState(fg, fgsid), 0);
    ASSERT_EQ(database->instance_init(ins_id, &appRegistration), StdReturnType::OK);

    EXPECT_CALL(appRegistration, AllRemoveApplicationFromState(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    ASSERT_EQ(database->instance_clear(ins_id, &appRegistration), StdReturnType::GENERAL_ERROR);
}

} // namespace testing
} // namespace exm
