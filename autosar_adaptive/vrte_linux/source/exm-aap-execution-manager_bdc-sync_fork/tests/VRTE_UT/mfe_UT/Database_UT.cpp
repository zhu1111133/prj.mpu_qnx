//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */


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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of Database_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Database_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: Database_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class Database_UT: public ::testing::Test
{
public:

    Database_UT()
    {

    }
    virtual ~Database_UT()
    {
    }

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
/// **Test case: test for instance_init fail due to registering FG failed**
///
/// @endverbatim
/// @}
TEST_F(Database_UT, instance_init_fail)
{
    ldr::id_t ins_id = database->instance_alloc();
    Mock_IAppInstanceFuncGroupRegistration appRegistration;

    EXPECT_CALL(appRegistration,AddApplicationToState(::testing::_,::testing::_,::testing::_) ).
                                                            Times(1).WillRepeatedly(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    mfe::InstancePriv* instance = database->instance_getter.obj_by_id(ins_id);
    FuncGroupId fg = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsid = FuncGroupStateId::FIRST_VALID_ID;
    ASSERT_EQ(instance->staticData.AddToFunctionGroupState(fg,fgsid), 0);
    ASSERT_EQ(database->instance_init(ins_id, &appRegistration), StdReturnType::GENERAL_ERROR);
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

}   // testing
}   // exm
