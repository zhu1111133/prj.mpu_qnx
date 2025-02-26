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

#include "../../common/gmock_extra_action.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"
#include "apl/ApplicationInstance.hpp" // unit under test

namespace exm
{
namespace testing
{

/// @brief Fixture for Application Instance unit testing

/// @page APL_Instance_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_Instance_UT
///      :id: TS_UT_APL_Instance
///      :status: accepted
///      :tests: SC_EXM_APL
///
///      **Test Scope**
///
///           This unit test case is to verify the creation and deletion of application instance.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APL_Instance_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_Instance_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APL_Instance_UT
class APL_Instance_UT: public ::testing::Test
{
public:
    /*! \brief AppInstance Test Constructor
        *
        */
    APL_Instance_UT()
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
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
    }

    /*! \brief Notificator Interface Mock */


    exm::apl::ApplicationInstance appInstance; //Unit under test

private:

};


/// @page APL_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: State of AppInstance should be idle before spawning**
///
/// @endverbatim
/// @}
TEST_F(APL_Instance_UT, GetStateIDLE)
{
    exm::apl::ApplicationInstance::State state;

    state =  exm::apl::ApplicationInstance::State::IDLE;
    ASSERT_EQ(appInstance.GetState(), state);
}

/// @page APL_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Destructor**
/// @endverbatim
/// @}
TEST_F(APL_Instance_UT, Destructor)
{
    exm::apl::ApplicationInstance *appInst = new  exm::apl::ApplicationInstance();
    delete appInst;
}

}   // testing
}   // exm


