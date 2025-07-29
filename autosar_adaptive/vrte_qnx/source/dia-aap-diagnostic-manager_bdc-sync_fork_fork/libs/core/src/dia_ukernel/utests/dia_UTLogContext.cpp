/*!
 * \file
 *
 * \brief      UT for class LogContext
 *
 * \details   This file contains the implementation of tests for class LogContext.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_LogContext.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
// -

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTLogContext
   : public ::testing::Test
{
};

// ------------------------------------------------------------------------------------------------

// This test is for coverage of LogContext( LogContext const& f_in ) and LogContext& operator=( LogContext const& f_in )
TEST_F( UTLogContext, test_copy )
{
   LogContext logContext( std::string( "test" ) );
   LogContext logContext2( logContext );
   LogContext logContext3( std::string( "test2" ) );

   logContext3 = logContext;
}

} // namespace ukernel

} // namespace dia
