/*!
 * \file
 *
 * \brief      UT for Logger Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_core.h>
#include <dia_Logger.h>
#include <dia_MicroCore.h>
#include <dia_FileDir.h>
#include <dia_File.h>

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

class UTLogger
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

// ------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loggermode )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "program_name" ), const_cast<char*>( "-c" ), const_cast<char*>( "dummy" ),
                    const_cast<char*>( "-logmode" ),     const_cast<char*>( "on" ), nullptr };
   int   argc = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   Logger::evaluateCommandLineArguments();
   EXPECT_TRUE( Logger::isActive() );
}

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel )
{
   Logger::setLogLevel( LogLevel::Debug );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   char* argv[] = { const_cast<char*>( "program_name" ), const_cast<char*>( "-c" ),    const_cast<char*>( "dummy" ),
                    const_cast<char*>( "-loglevel" ),    const_cast<char*>( "error" ), nullptr };
   int   argc = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   Logger::evaluateCommandLineArguments();
   EXPECT_EQ( LogLevel::Error, Logger::getLogLevel() );
}

/// Description:
///    test string_format function with string type format
///
/// Expected result:
///    return correct string value
TEST_F( UTLogger, test_string_format )
{
   std::string format    = "test:%d";
   std::string expectStr = "test:10";

   EXPECT_EQ( expectStr, Logger::string_format( format, 10 ) );
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTLogger, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   LogContext logContext( "Test" );

   logContext.getID();
   logContext.isActive();
   logContext.setMode( true );
   logContext.setLogLevel( LogLevel::Info );
   EXPECT_EQ( LogLevel::Info, logContext.getLogLevel() );
   LogContextID ctxId = 1U;

   Logger::isActiveContext( ctxId );
   Logger::setLogLevelContext( ctxId, LogLevel::Info );
   Logger::getLogLevelContext( ctxId );
   Logger::setLoggerModeContext( ctxId, true );
   std::string prefix = "#";

#ifdef DIA_C_CTC_OPTION
   Logger::logFatalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logErrorCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logWarningCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logMinimalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logInfoCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logDebugCtxt( ctxId, prefix, "test data is: %d", 10 );
#endif // DIA_C_CTC_OPTION
}

} // namespace ukernel

} // namespace dia
