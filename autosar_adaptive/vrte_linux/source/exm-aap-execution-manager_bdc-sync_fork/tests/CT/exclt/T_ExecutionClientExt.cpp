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

#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "exclt/ExecutionClientExtImpl.hpp"
//#include "utils/EnVariables.hpp"
#include <stdlib.h>

namespace exm
{
namespace testing
{

/*! \class    TC_ExecutionClientExt
 *  \brief    Fixture for component testing of the class ExecutionClientExt
 */

class TC_ExecutionClientExt : public ::testing::Test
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
    }

    static const char cmpString[];
};
const char TC_ExecutionClientExt::cmpString[] = "abc123";

/// \test Calling the API functions via ExecutionClientExt for coverage
TEST_F(TC_ExecutionClientExt, PublicApiCoverage)
{
    ::bosch::vrte::exm::ExecutionClientExt execlientExt;

   
}
} //namespace testing
} //namespace exm
