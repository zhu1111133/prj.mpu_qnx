//! @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <iostream>
#include <ctime>
#include <string>
#include <LoggingMock.h>
#include "dia_AdapterLoggerDelegetee.h"
#include "dia_vrte_logger.h"

using ::testing::Return;
using ::testing::_;

namespace dia {

class dia_vrte_logger_UT
   : public ::testing::Test
{
};

// test dia_vrte_logger with getFormatSpecifiers
TEST_F( dia_vrte_logger_UT, getFormatSpecifiers )
{
   std::shared_ptr<dia_vrte_logger>       test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::list<ukernel::LogFormatSpecifier> formatSpec;
   std::string                            separator;
   dia::ukernel::AdapterLoggerMock        adapterLoggerMock;

   EXPECT_CALL( adapterLoggerMock, getLogTimestamp() ).Times( 1 ).WillOnce( Return( false ) );
   test->getFormatSpecifiers( formatSpec, separator );
   ASSERT_TRUE( separator.compare( ":" ) == 0 );
   int count = 0;

   for(ukernel::LogFormatSpecifier n :formatSpec)
   {
      if( n == ukernel::LogFormatSpecifier::APPNAME )
      {
         count++;
      }

      if( n == ukernel::LogFormatSpecifier::CONTEXTNAME )
      {
         count++;
      }

      if( n == ukernel::LogFormatSpecifier::THREADID )
      {
         count++;
      }

      if( n == ukernel::LogFormatSpecifier::PAYLOAD )
      {
         count++;
      }
   }
   ASSERT_EQ( count, 4 );
}

// test dia_vrte_logger with logError
TEST_F( dia_vrte_logger_UT, logError )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logErrorr";

   ASSERT_NO_FATAL_FAILURE( test->logError( str ) );
}

// test dia_vrte_logger with logWarning
TEST_F( dia_vrte_logger_UT, logWarning )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logWarning";

   ASSERT_NO_FATAL_FAILURE( test->logWarning( str ) );
}

// test dia_vrte_logger with logMinimal
TEST_F( dia_vrte_logger_UT, logMinimal )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logMinimal";

   ASSERT_NO_FATAL_FAILURE( test->logMinimal( str ) );
}

// test dia_vrte_logger with logInfo
TEST_F( dia_vrte_logger_UT, logInfo )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logInfo";

   ASSERT_NO_FATAL_FAILURE( test->logInfo( str ) );
}

// test dia_vrte_logger with logDebug
TEST_F( dia_vrte_logger_UT, logDebug )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logDebug";

   ASSERT_NO_FATAL_FAILURE( test->logDebug( str ) );
}

// test dia_vrte_logger with logFatal
TEST_F( dia_vrte_logger_UT, logFatal )
{
   std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::string                      str  = "logFatal";

   ASSERT_NO_FATAL_FAILURE( test->logFatal( str ) );
}

// test dia_vrte_logger with getLogTimestamp true
TEST_F( dia_vrte_logger_UT, getFormatSpecifiers_getLogTimestamp_true )
{
   std::shared_ptr<dia_vrte_logger>       test = std::make_shared<dia_vrte_logger>( "TestSample" );
   std::list<ukernel::LogFormatSpecifier> formatSpec;
   std::string                            separator;
   dia::ukernel::AdapterLoggerMock        adapterLoggerMock;

   EXPECT_CALL( adapterLoggerMock, getLogTimestamp() ).Times( 1 ).WillOnce( Return( true ) );
   test->getFormatSpecifiers( formatSpec, separator );
}

}  // namespace dia
