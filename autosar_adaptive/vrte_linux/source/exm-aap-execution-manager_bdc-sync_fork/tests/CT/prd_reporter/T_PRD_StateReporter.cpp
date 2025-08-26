//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      T_PRD_StateReporter.cpp
 *  \brief     APL Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "gtest/gtest.h"

#include "fds/FileDescriptorServer.hpp" // component under test: todo remove

#include "mocks/Mock_ICriticalError.hpp"

#include <pthread.h>
#include "prd_base/StateReporter.hpp" // component under test



namespace exm
{
namespace testing
{

/// @brief  Fixture for PRD component testing
class T_PRD_StateReporter: public ::testing::Test
{
public:
    /*! \brief APL Test Constructor
     *
     */
    T_PRD_StateReporter():
            criticalError(),
            fdServer(),
            stateReporter(criticalError, fdServer)
    {
    }

    /*! \brief APL Set State Test Destructor
     *
     */
    virtual ~T_PRD_StateReporter()
    {
        // intentionally left blank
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

    /*! \brief Setup REP mock to expect no critical error reporting
     *
     *  \return void
     */
    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_))
            .Times(0);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&criticalError);
    }


    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;
    fds::FileDescriptorServer fdServer; // todo: this should be moccked

    /*! \brief Component Under Test */
    prd::StateReporter stateReporter;

private:

};

// const exm::AppInstId NotConfiguredApp = static_cast<exm::AppInstId>(12345678);
// const exm::AppInstId ConfiguredAppA = static_cast<exm::AppInstId>(50);


/*! \test DoNothing */
TEST_F(T_PRD_StateReporter, DoNothing)
{
    // Do nothing, only constructor/destructor will be called.
}

}
}
