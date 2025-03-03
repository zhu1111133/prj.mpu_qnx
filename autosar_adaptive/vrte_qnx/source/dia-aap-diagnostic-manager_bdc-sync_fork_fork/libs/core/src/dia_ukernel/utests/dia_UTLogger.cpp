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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers

#define protected   public
#include <dia_Logger.h>
#undef protected

#include <dia_core.h>
#include <dia_MicroCore.h>
#include <dia_FileDir.h>
#include <dia_File.h>
#include "dia_AdapterLoggerDefault.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTLogger
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
      std::vector<std::string> argv { "-logmode", "on", "-loglevel", "debug", "-log2stdout", "false" };

      EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   }
};

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger to active via command line.
///
/// Expected result:
///    return Logger is active.
TEST_F( UTLogger, test_evaluateCommandLineArguments_logmode_on )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   std::vector<std::string> argv { "program_name", "-c", "dummy", "-logmode", "on" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger to de-active via command line.
///
/// Expected result:
///    return Logger is deactivated.
TEST_F( UTLogger, test_evaluateCommandLineArguments_logmode_off )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   std::vector<std::string> argv { "-logmode", "off" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_FALSE( Logger::isActive() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test invalid Logger mode via command line.
///
/// Expected result:
///    return DIA_FAILED returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_logmode_invalid )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   std::vector<std::string> argv { "-logmode", "foo" };

   EXPECT_NE( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setting Logger mode via command line "oN".
///
/// Expected result:
///    return Logger is active.
TEST_F( UTLogger, test_evaluateCommandLineArguments_caseSensitivity_logmode_1 )
{
   std::vector<std::string> argv { "-logmode", "oN" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setting Logger mode via command line.
///
/// Expected result:
///    return LogLevel is set to LogLevel::Error
TEST_F( UTLogger, test_evaluateCommandLineArguments_caseSensitivity_logmode_2 )
{
   std::vector<std::string> argv { "-lOGmoDe", "on" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger to active via command line.
///
/// Expected result:
///    return Logger is active.
TEST_F( UTLogger, test_evaluateCommandLineArguments_logcontext_1 )
{
   Logger::setLoggerMode( true );

   std::vector<std::string> argv { "logcontext", "1" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger to active via command line.
///
/// Expected result:
///    return Logger is active.
TEST_F( UTLogger, test_evaluateCommandLineArguments_logcontext_empty )
{
   Logger::setLoggerMode( true );

   std::vector<std::string> argv { "-logcontext", "" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger to de-active via command line.
///
/// Expected result:
///    return Logger is deactivated.
TEST_F( UTLogger, test_evaluateCommandLineArguments_logcontext_complex )
{
   Logger::setLoggerMode( true );

   std::vector<std::string> argv { "-logcontext", "test0:test1;test2" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test invalid Logger context via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_logcontext_foo )
{
   Logger::setLoggerMode( true );

   std::vector<std::string> argv { "-logcontext", "foo" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   EXPECT_EQ( 0U, Logger::getTraceContext( "test", false ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger context without argument via command line.
///
/// Expected result:
///    return DIA_FAILED returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_logcontext_NoArgument )
{
   Logger::setLoggerMode( true );

   std::vector<std::string> argv { "-logcontext" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2file via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2file_fileNameWithoutPath )
{
   std::vector<std::string> argv { "-log2file", "asdf.txt" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2file via command line.
///
/// Expected result:
///    return DIA_FAILED returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2file_fileNameWithPath )
{
   std::vector<std::string> argv { "-log2file", "nonexistingpath/temp/asdf.txt" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2file via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2file_existingFileNameWithPath )
{
   std::vector<std::string> argv { "-log2file", "./*" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2file via command line.
///
/// Expected result:
///    return DIA_FAILED returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2file_NoArgs )
{
   std::vector<std::string> argv { "-log2file" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2stdout via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2stdout_NoParameter )
{
   std::vector<std::string> argv { "-log2stdout" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2stdout via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2stdout_ParameterTrue )
{
   std::vector<std::string> argv { "-log2stdout", "True" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2stdout via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2stdout_ParameterFalse )
{
   std::vector<std::string> argv { "-log2stdout", "False" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger log2stdout via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_log2stdout_FollowBySameParameter )
{
   std::vector<std::string> argv { "-log2stdout", "-log2stdout" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test Logger logtimestamp via command line.
///
/// Expected result:
///    return DIA_SUCCESS returned by evaluateCommandLineArguments
TEST_F( UTLogger, test_evaluateCommandLineArguments_logtimestamp )
{
   Logger::setLogTimestamp( false );

   std::vector<std::string> argv { "-logtimestamp" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setting LogLevel via command line.
///
/// Expected result:
///    return LogLevel is set to LogLevel::Error
TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel )
{
   Logger::setLogLevel( LogLevel::Debug );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   std::vector<std::string> argv { "program_name", "-c", "dummy", "-loglevel", "error" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Error, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_fatal )
{
   std::vector<std::string> argv { "-loglevel", "fatal" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Fatal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_error )
{
   std::vector<std::string> argv { "-loglevel", "error" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Error, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_warning )
{
   std::vector<std::string> argv { "-loglevel", "warning" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Warning, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_minimal )
{
   std::vector<std::string> argv { "-loglevel", "minimal" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Minimal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_info )
{
   std::vector<std::string> argvInfo0 { "-loglevel", "info" };
   std::vector<std::string> argvInfo1 { "-loglevel", "info1" };
   std::vector<std::string> argvInfo2 { "-loglevel", "info2" };
   std::vector<std::string> argvInfo3 { "-loglevel", "info3" };
   std::vector<std::string> argvInfo4 { "-loglevel", "info4" };
   std::vector<std::string> argvInfo5 { "-loglevel", "info5" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo0 ) );
   EXPECT_EQ( LogLevel::Info, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo1 ) );
   EXPECT_EQ( LogLevel::Info1, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo2 ) );
   EXPECT_EQ( LogLevel::Info2, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo3 ) );
   EXPECT_EQ( LogLevel::Info3, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo4 ) );
   EXPECT_EQ( LogLevel::Info4, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvInfo5 ) );
   EXPECT_EQ( LogLevel::Info, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_debug )
{
   std::vector<std::string> argvVerb0 { "-loglevel", "verbose" };
   std::vector<std::string> argvDebug0 { "-loglevel", "debug" };
   std::vector<std::string> argvDebug1 { "-loglevel", "debug1" };
   std::vector<std::string> argvDebug2 { "-loglevel", "debug2" };
   std::vector<std::string> argvDebug3 { "-loglevel", "debug3" };
   std::vector<std::string> argvDebug4 { "-loglevel", "debug4" };
   std::vector<std::string> argvDebug5 { "-loglevel", "debug5" };

   std::vector<std::string> argvDbg0 { "-loglevel", "dbg" };
   std::vector<std::string> argvDbg1 { "-loglevel", "dbg1" };
   std::vector<std::string> argvDbg2 { "-loglevel", "dbg2" };
   std::vector<std::string> argvDbg3 { "-loglevel", "dbg3" };
   std::vector<std::string> argvDbg4 { "-loglevel", "dbg4" };
   std::vector<std::string> argvDbg5 { "-loglevel", "dbg5" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvVerb0 ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug0 ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug1 ) );
   EXPECT_EQ( LogLevel::Debug1, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug2 ) );
   EXPECT_EQ( LogLevel::Debug2, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug3 ) );
   EXPECT_EQ( LogLevel::Debug3, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug4 ) );
   EXPECT_EQ( LogLevel::Debug4, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDebug5 ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg0 ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg1 ) );
   EXPECT_EQ( LogLevel::Debug1, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg2 ) );
   EXPECT_EQ( LogLevel::Debug2, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg3 ) );
   EXPECT_EQ( LogLevel::Debug3, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg4 ) );
   EXPECT_EQ( LogLevel::Debug4, Logger::getLogLevel() );

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argvDbg5 ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_caseSensitivity_evaluateCommandLineArguments_loglevel )
{
   std::vector<std::string> argv { "-loglevel", "VerBOse" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_caseSensitivity_evaluateCommandLineArguments_loglevel_2 )
{
   std::vector<std::string> argv { "-lOGleVel", "verbose" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );
   EXPECT_EQ( LogLevel::Debug, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_missing_argument_check_1 )
{
   std::vector<std::string> argv { "program_name", "-c", "dummy", "-logmode", "-loglevel", "warning" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
//   EXPECT_TRUE( MicroCore::mConfigFilePathAvailable );
//   EXPECT_FALSE( MicroCore::mLogModeAvailable );
//   EXPECT_TRUE( MicroCore::mLogLevelAvailable );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_missing_argument_check_2 )
{
   std::vector<std::string> argv { "program_name", "-c", "dummy", "-loglevel", "-logmode", "on" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
//   EXPECT_TRUE( MicroCore::mConfigFilePathAvailable );
//   EXPECT_TRUE( MicroCore::mLogModeAvailable );
//   EXPECT_FALSE( MicroCore::mLogLevelAvailable );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_logmode_nextargument_not_exist )
{
   std::vector<std::string> argv { "-logmode" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments_loglevel_nextargument_not_exist )
{
   std::vector<std::string> argv { "-loglevel" };

   EXPECT_EQ( DIA_FAILED, Logger::evaluateCommandLineArguments( argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_evaluateCommandLineArguments )
{
   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_setLoggerInstance_logFilePathAvailable )
{
   std::vector<std::string> argv { "-log2file", "./*" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   Logger::setLoggerInstance( std::make_shared<ukernel::AdapterLoggerDefault>( "UTAdapterLoggerDefault" ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_createLogger_twice )
{
   Logger::createLogger( "" );
   // called 2nd time for coverage purpose
   Logger::createLogger( "" );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_queryContextByIdNullptr )
{
   auto ctxt_sp { Logger::queryContextById( 0U ) };

   EXPECT_NE( nullptr, ctxt_sp );
   EXPECT_EQ( "NONE", ctxt_sp->getName() );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_queryContextById )
{
   auto ctxt_sp { Logger::queryContextById( 99U ) };

   EXPECT_EQ( nullptr, ctxt_sp );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_queryContextIDByContextName )
{
   EXPECT_EQ( 0U, Logger::queryContextIDByContextName( "" ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    test string_format function with string type format
///
/// Expected result:
///    return correct string value
TEST_F( UTLogger, test_string_format )
{
   std::string format { "test:%d" };
   std::string expectStr { "test:10" };

   EXPECT_EQ( expectStr, Logger::string_format( format, 10 ) );
}

// ------------------------------------------------------------------------------------------------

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
   LogContextID ctxId { 1U };

   Logger::isActiveContext( ctxId );
   Logger::setLogLevelContext( ctxId, LogLevel::Info );
   Logger::getLogLevelContext( ctxId );
   Logger::setLoggerModeContext( ctxId, true );
   Logger::setLoggerModeContext( std::numeric_limits<uint16_t>::max(), true );
   std::string prefix { "#" };

#ifdef __CTC__
   LogContextID ctxIdLarge { 10U };

   Logger::logFatal( prefix, "test data is: %d", 10 );
   Logger::logFatalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logFatalCtxt( ctxIdLarge, prefix, "test data is: %d", 10 );
   Logger::logError( prefix, "test data is: %d", 10 );
   Logger::logErrorCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logWarning( prefix, "test data is: %d", 10 );
   Logger::logWarningCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logMinimal( prefix, "test data is: %d", 10 );
   Logger::logMinimalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logInfo( prefix, "test data is: %d", 10 );
   Logger::logInfoCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logDebug( prefix, "test data is: %d", 10 );
   Logger::logDebugCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logTraceCtxt( LogLevel::Debug, ctxId, prefix, "test data is: %d", 10 );
#endif // __CTC__
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTLogger, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue_logger_nullptr )
{
   #ifdef __CTC__
   Logger logger;

   logger.deleteLogger();

   EXPECT_EQ( "Test", Logger::formatLoggerOutput( "Test", LogLevel::Debug, "#" ) );
   EXPECT_EQ( "Test", Logger::formatLoggerOutput( "Test", LogLevel::Debug, 1U, "#" ) );
   Logger::setLogTimestamp( true );
   Logger::setLog2File( true, "foo" );
   Logger::setLog2StdOut( true );

   LogContextID ctxId { 1U };
   std::string  prefix { "#" };

   Logger::logFatal( prefix, "test data is: %d", 10 );
   Logger::logFatalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logError( prefix, "test data is: %d", 10 );
   Logger::logErrorCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logWarning( prefix, "test data is: %d", 10 );
   Logger::logWarningCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logMinimal( prefix, "test data is: %d", 10 );
   Logger::logMinimalCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logInfo( prefix, "test data is: %d", 10 );
   Logger::logInfoCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logDebug( prefix, "test data is: %d", 10 );
   Logger::logDebugCtxt( ctxId, prefix, "test data is: %d", 10 );
   Logger::logTraceCtxt( LogLevel::Debug, ctxId, prefix, "test data is: %d", 10 );

   //recreate the logger after deletion
   Logger::createLogger( "rb-dm" );
   Logger::setLoggerInstance( std::make_shared<dia::ukernel::AdapterLoggerDefault>( "UTAdapterLoggerDefault" ) );
   #endif // __CTC__
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_extractFunctionName_noSpace )
{
   //TODO: is this correct expected result?
   std::string expectStr { "voidfoo(...)" };
   std::string retVal { Logger::extractFunctionName( "foo", "voidfoo(" ) };

   EXPECT_EQ( expectStr, retVal );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_extractFunctionName_noParentheses )
{
   std::string expectStr { "unknown()" };
   std::string retVal { Logger::extractFunctionName( "foo", "void foo" ) };

   EXPECT_EQ( expectStr, retVal );
}

// ----------------------------------------------------------------------------

TEST_F( UTLogger, test_SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   ScopeLog( "Test" );
   Logger::setLogLevel( LogLevel::Info, false );

   std::string testString { "" };
   std::string expectStr { "???" };

   testString += ( (LogLevel) 14U );
   EXPECT_EQ( expectStr, testString );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of DIA_STD_TRACER macro
TEST_F( UTLogger, test_DIA_STD_TRACER )
{
   DIA_STD_TRACER( "Test" );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of Logger::setLoggerInstance( const std::shared_ptr<AdapterLogger>& f_adapter_sp )
// for the case that f_adapter_sp is nullptr
TEST_F( UTLogger, test_setLoggerInstance_nullptr )
{
   Logger::setLoggerInstance( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTLogger, test_setLoggerModeAndLevelContextChangeBoth )
{
   LogContextID const ctxId { Logger::createLoggerContext( "ForUtTesting" ) };
   auto               ctxt_sp { Logger::queryContextById( ctxId ) };

   ASSERT_NE( nullptr, ctxt_sp );

   auto const oldLogMode { ctxt_sp->isActive() };
   auto const oldLogLevel { ctxt_sp->getLogLevel() };
   bool const tmpLogMode { !oldLogMode };

   LogLevel const tmpLogLevel { oldLogLevel != LogLevel::Debug ? LogLevel::Debug : LogLevel::Error };

   Logger::setLoggerModeAndLevelContext( ctxId, tmpLogMode, tmpLogLevel );
   auto const changedLogMode { ctxt_sp->isActive() };
   auto const changedLogLevel { ctxt_sp->getLogLevel() };

   EXPECT_NE( oldLogMode, changedLogMode );
   EXPECT_EQ( tmpLogMode, changedLogMode );

   EXPECT_NE( oldLogLevel, changedLogLevel );
   EXPECT_EQ( tmpLogLevel, changedLogLevel );

   // change to same value again
   Logger::setLoggerModeAndLevelContext( ctxId, tmpLogMode, tmpLogLevel );

   // resetting
   Logger::setLoggerModeAndLevelContext( ctxId, oldLogMode, oldLogLevel );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTLogger, test_setLoggerModeAndLevelContextChangeStepByStep )
{
   LogContextID const ctxId { Logger::createLoggerContext( "ForUtTesting" ) };
   auto const         ctxt_sp { Logger::queryContextById( ctxId ) };

   ASSERT_NE( nullptr, ctxt_sp );

   auto const oldLogMode { ctxt_sp->isActive() };
   auto const oldLogLevel { ctxt_sp->getLogLevel() };

   const bool     tmpLogMode { !oldLogMode };
   const LogLevel tmpLogLevel { oldLogLevel != LogLevel::Debug ? LogLevel::Debug : LogLevel::Error };

   Logger::setLoggerModeAndLevelContext( ctxId, oldLogMode, tmpLogLevel );
   Logger::setLoggerModeAndLevelContext( ctxId, tmpLogMode, tmpLogLevel );

   auto const changedLogMode { ctxt_sp->isActive() };
   auto const changedLogLevel { ctxt_sp->getLogLevel() };

   EXPECT_NE( oldLogMode, changedLogMode );
   EXPECT_EQ( tmpLogMode, changedLogMode );

   EXPECT_NE( oldLogLevel, changedLogLevel );
   EXPECT_EQ( tmpLogLevel, changedLogLevel );

   // resetting
   Logger::setLoggerModeAndLevelContext( ctxId, oldLogMode, oldLogLevel );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of std::string Logger::queryContextNameByContextID( uint16_t f_ctxtId )
TEST_F( UTLogger, test_queryContextNameByContextID )
{
   EXPECT_EQ( "", Logger::queryContextNameByContextID( 0U ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of void Logger::evaluateEnvTraceMode()
// for the case that g_envVarNameTraceMode contains a valid element
TEST_F( UTLogger, test_evaluateEnvTraceMode )
{
   std::vector<std::string> argv { "-logmode", "on" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   // invalid trace mode
   Logger::evaluateEnvTraceMode();

   if( setenv( "UCORE_TRACE_MODE", "on", 1 ) != 0 )
   {
      DIA_TR_FAT( "Cannot set environment variable" );
   }

   // valid trace modes available now
   Logger::evaluateEnvTraceMode();

   if( setenv( "UCORE_TRACE_MODE", "off", 1 ) != 0 )
   {
      DIA_TR_FAT( "Cannot set environment variable" );
   }

   Logger::evaluateEnvTraceMode();
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of void Logger::evaluateEnvTraceLevel()
// for the case that g_envVarNameTraceLevel contains a valid element
TEST_F( UTLogger, test_evaluateEnvTraceLevel )
{
   std::vector<std::string> argv { "-loglevel", "warning" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   // invalid trace level
   Logger::evaluateEnvTraceLevel();

   if( setenv( "UCORE_TRACE_LEVEL", "warning", 1 ) != 0 )
   {
      DIA_TR_FAT( "Cannot set environment variable" );
   }

   // valid trace level available now
   Logger::evaluateEnvTraceLevel();
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of void Logger::evaluateEnvTraceContexts()
// for the case that g_envVarNameTraceContext contains a valid element
TEST_F( UTLogger, evaluateEnvTraceContexts )
{
   std::vector<std::string> argv { "-logcontext", "dem:info" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   // invalid trace context
   Logger::evaluateEnvTraceContexts();

   if( setenv( "UCORE_TRACE_CONTEXT_CONFIG", "dem:info", 1 ) != 0 )
   {
      DIA_TR_FAT( "Cannot set environment variable" );
   }

   // valid trace context available now
   Logger::evaluateEnvTraceContexts();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTLogger, queryContextForExistingContexts )
{
   // \todo: without deleteLogger() this test fails, because we have several names connected to the same Id. This should be examined.
   // It seems that one of the previous tests causes this.
   Logger::deleteLogger();
   Logger::getTraceContext( "dia", true );
   uint16_t contextId { Logger::queryContextIDByContextName( "dia" ) };

   EXPECT_NE( 0U, contextId );
   EXPECT_STREQ( "dia", Logger::queryContextNameByContextID( contextId ).c_str() );

   EXPECT_EQ( contextId, Logger::getTraceContext( "dia", false ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTLogger, setLoggerModeForDeletedLogger )
{
   Logger::deleteLogger();
   Logger::setLoggerMode( true );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of tracing in context dia
TEST_F( UTLogger, traceInContext_dia )
{
   std::vector<std::string> argv { "-logcontext", "dia", "-loglevel", "debug", "-logmode", "on" };

   EXPECT_EQ( DIA_SUCCESS, Logger::evaluateCommandLineArguments( argv ) );

   DIA_TR_INF( "TestOutput" );
}

} // namespace ukernel

} // namespace dia
