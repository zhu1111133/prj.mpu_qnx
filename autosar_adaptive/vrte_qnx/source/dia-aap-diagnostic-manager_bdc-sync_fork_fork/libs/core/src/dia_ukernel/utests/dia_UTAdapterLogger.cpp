/*!
 * \file
 *
 * \brief      UT for AdapterLoggerDefault Class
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
#define private   public
#include <dia_AdapterLoggerContextBased.h>
#undef private

#include <dia_core.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTAdapterLoggerDummy
   : public AdapterLogger
{
public:
   UTAdapterLoggerDummy() = delete;

   UTAdapterLoggerDummy( std::string const& f_str )
      : AdapterLogger( f_str )
   {
   }

   const char* getLogLevelString( const LogLevel f_level ) const
   {
      return AdapterLogger::getLogLevelString( f_level );
   }
};

// ------------------------------------------------------------------------------------------------

class UTAdapterLoggerDummyWithoutTraceContextSupport
   : public AdapterLogger
{
public:
   UTAdapterLoggerDummyWithoutTraceContextSupport() = delete;

   UTAdapterLoggerDummyWithoutTraceContextSupport( std::string const& f_str )
      : AdapterLogger( f_str )
   {
   }

   void logFatal( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "FAT: " ) + f_str;
   }

   void logError( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "ERR: " ) + f_str;
   }

   void logWarning( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "WRN: " ) + f_str;
   }

   void logMinimal( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "MIN: " ) + f_str;
   }

   void logInfo( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "INF: " ) + f_str;
   }

   void logDebug( std::string const& f_str ) const noexcept override
   {
      m_logString = std::string( "DBG: " ) + f_str;
   }

   const char* getLogLevelString( const LogLevel f_level ) const
   {
      return AdapterLogger::getLogLevelString( f_level );
   }

   mutable std::string m_logString {};
};

// ------------------------------------------------------------------------------------------------

class UTAdapterLoggerDummyWithTraceContextSupport
   : public AdapterLoggerContextBased
{
public:
   UTAdapterLoggerDummyWithTraceContextSupport() = delete;

   UTAdapterLoggerDummyWithTraceContextSupport( std::string const& f_str )
      : AdapterLoggerContextBased( f_str )
   {
   }

   void logFatalCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "FAT: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   void logErrorCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "ERR: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   void logWarningCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "WRN: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   void logMinimalCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "MIN: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   void logInfoCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "INF: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   void logDebugCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept override
   {
      m_logString = std::string( "DBG: " ) + f_str;
      m_ctxtID    = f_ctxtId;
   }

   const char* getLogLevelString( const LogLevel f_level ) const
   {
      return AdapterLogger::getLogLevelString( f_level );
   }

   mutable std::string m_logString {};
   mutable uint16_t    m_ctxtID { SYS_TRC_CTXT_ID };
};

// ------------------------------------------------------------------------------------------------

class UTAdapterLogger
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<UTAdapterLoggerDummy> m_testObj_sp;
};

// ------------------------------------------------------------------------------------------------

void UTAdapterLogger::SetUp()
{
   m_testObj_sp.reset( new UTAdapterLoggerDummy( "UT_TestAdapterLoggerDefault" ) );
}

// ------------------------------------------------------------------------------------------------

void UTAdapterLogger::TearDown()
{
   m_testObj_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getTimestamp )
{
   std::string timeStampValue { m_testObj_sp->getTimestamp() };
   bool        logTimestamp { m_testObj_sp->getLogTimestamp() };

   EXPECT_FALSE( timeStampValue.empty() );
   EXPECT_FALSE( logTimestamp );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getFormatSpecifiers )
{
   std::string                   separator {};
   std::list<LogFormatSpecifier> formatSpecifiers;

   m_testObj_sp->getFormatSpecifiers( formatSpecifiers, separator );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logFatal )
{
   m_testObj_sp->logFatal( "Fatal UTTest log" );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logError )
{
   m_testObj_sp->logError( "Error UTTest log" );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logWarning )
{
   m_testObj_sp->logWarning( "Warning UTTest log" );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logMinimal )
{
   m_testObj_sp->logMinimal( "Minimal UTTest log" );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logInfo )
{
   m_testObj_sp->logInfo( "Info UTTest log" );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logDebug )
{
   m_testObj_sp->logDebug( "Debug UTTest log" );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test onRunningStateEntered() good case
///
/// Expected result:
///    no crash
TEST_F( UTAdapterLogger, setLog2File )
{
#if defined( __QNX__ )
   std::string const filePath { "/scratch/ut_rb-dm.log" };
#else
   std::string const filePath { "/tmp/ut_rb-dm.log" };
#endif

   // extract folder
   std::size_t foundFolder { filePath.find_last_of( "/" ) };
   ASSERT_NE( std::string::npos, foundFolder );
   std::string folder { filePath.substr( 0, foundFolder ) };

   // make folder if not already existing (hint: only 1 hierarchy level is allowed here!)
   if( -1 == access( folder.c_str(), W_OK ) )
   {
      ASSERT_EQ( 0, mkdir( folder.c_str(), S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH ) );
   }

   // check for access
   ASSERT_EQ( 0, access( folder.c_str(), W_OK ) );

   // Call setLog2File
   m_testObj_sp->setLog2File( true, filePath.c_str() );
   m_testObj_sp->logFatalBase( "TestLogging" );
   m_testObj_sp->logErrorBase( "TestLogging" );
   m_testObj_sp->logWarningBase( "TestLogging" );
   m_testObj_sp->logMinimalBase( "TestLogging" );
   m_testObj_sp->logInfoBase( "TestLogging" );
   m_testObj_sp->logDebugBase( "TestLogging" );
   m_testObj_sp->setLog2File( false );

   // check if file was created
   ASSERT_EQ( 0, access( filePath.c_str(), R_OK ) );

   // start reading the file
   std::ifstream readFile { filePath };
   ASSERT_TRUE( readFile.is_open() );

   // determine file length
   readFile.seekg( 0, readFile.end );
   uint32_t const fileLength { static_cast<uint32_t>( readFile.tellg() ) };
   ASSERT_EQ( 110U, fileLength );

   // read content
   readFile.seekg( 0, readFile.beg );

   char* buffer { new char[fileLength + 1U] };

   readFile.read( buffer, fileLength );
   buffer[fileLength] = 0x00;

   // compare with expected content
   EXPECT_STREQ( "[FAT] TestLogging\n[ERR] TestLogging\n[WRN] TestLogging\n[MIN] TestLogging\n[INF5] TestLogging\n[DBG5] TestLogging\n", buffer );

   // cleanup
   delete []buffer;
   buffer = nullptr;

   // remove the file (hint: the folder will not be removed for safety reasons - maybe it was existing before)
   ASSERT_EQ( 0, std::remove( filePath.c_str() ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getLogLevelString )
{
   std::vector<std::pair<LogLevel, std::string>> levelMap = {
      { LogLevel::Fatal,   "[FAT] "  },
      { LogLevel::Error,   "[ERR] "  },
      { LogLevel::Warning, "[WRN] "  },
      { LogLevel::Minimal, "[MIN] "  },
      { LogLevel::Info1,   "[INF1] " },
      { LogLevel::Info2,   "[INF2] " },
      { LogLevel::Info3,   "[INF3] " },
      { LogLevel::Info4,   "[INF4] " },
      { LogLevel::Info,    "[INF5] " },
      { LogLevel::Debug1,  "[DBG1] " },
      { LogLevel::Debug2,  "[DBG2] " },
      { LogLevel::Debug3,  "[DBG3] " },
      { LogLevel::Debug4,  "[DBG4] " },
      { LogLevel::Debug,   "[DBG5] " }
   };

   auto testObj = std::make_shared<UTAdapterLoggerDummy>( "UT_TestAdapterLoggerDefault2" );

   for(auto const& e : levelMap)
   {
      std::string retVal { std::string( testObj->getLogLevelString( e.first ) ) };
      EXPECT_EQ( e.second, retVal );
      testObj->logTraceBase( e.first, "testString", 0U );  // for coverage of function logTraceBase
   }
   EXPECT_EQ( "[---] ", std::string( testObj->getLogLevelString( static_cast<LogLevel>( levelMap.size() + 1U ) ) ) );
   testObj->logTraceBase( static_cast<LogLevel>( levelMap.size() + 1U ), "testString", 0U );   // for coverage of function logTraceBase
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logToAdapterWithoutTraceContextSupport )
{
   constexpr LogContextID                         testCtxtId { 5U };
   UTAdapterLoggerDummyWithoutTraceContextSupport testAdapter( "MyTestAdapter" );

   EXPECT_TRUE( testAdapter.m_logString.empty() );

   testAdapter.logFatal( "logFatal" );
   EXPECT_EQ( "FAT: logFatal", testAdapter.m_logString );
   testAdapter.logError( "logError" );
   EXPECT_EQ( "ERR: logError", testAdapter.m_logString );
   testAdapter.logWarning( "logWarning" );
   EXPECT_EQ( "WRN: logWarning", testAdapter.m_logString );
   testAdapter.logMinimal( "logMinimal" );
   EXPECT_EQ( "MIN: logMinimal", testAdapter.m_logString );
   testAdapter.logInfo( "logInfo" );
   EXPECT_EQ( "INF: logInfo", testAdapter.m_logString );
   testAdapter.logDebug( "logDebug" );
   EXPECT_EQ( "DBG: logDebug", testAdapter.m_logString );

   testAdapter.logFatalCtxt( "logFatalCtxt", testCtxtId );
   EXPECT_EQ( "FAT: logFatalCtxt", testAdapter.m_logString );
   testAdapter.logErrorCtxt( "logErrorCtxt", testCtxtId );
   EXPECT_EQ( "ERR: logErrorCtxt", testAdapter.m_logString );
   testAdapter.logWarningCtxt( "logWarningCtxt", testCtxtId );
   EXPECT_EQ( "WRN: logWarningCtxt", testAdapter.m_logString );
   testAdapter.logMinimalCtxt( "logMinimalCtxt", testCtxtId );
   EXPECT_EQ( "MIN: logMinimalCtxt", testAdapter.m_logString );
   testAdapter.logInfoCtxt( "logInfoCtxt", testCtxtId );
   EXPECT_EQ( "INF: logInfoCtxt", testAdapter.m_logString );
   testAdapter.logDebugCtxt( "logDebugCtxt", testCtxtId );
   EXPECT_EQ( "DBG: logDebugCtxt", testAdapter.m_logString );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logToAdapterWithTraceContextSupport )
{
   constexpr LogContextID                      testCtxtId { 5U };
   UTAdapterLoggerDummyWithTraceContextSupport testAdapter( "MyTestAdapter" );

   EXPECT_TRUE( testAdapter.m_logString.empty() );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logFatalCtxt( "logFatalCtxt", testCtxtId );
   EXPECT_EQ( "FAT: logFatalCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logFatal( "logFatal" );
   EXPECT_EQ( "FAT: logFatal", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logErrorCtxt( "logErrorCtxt", testCtxtId );
   EXPECT_EQ( "ERR: logErrorCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logError( "logError" );
   EXPECT_EQ( "ERR: logError", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logWarningCtxt( "logWarningCtxt", testCtxtId );
   EXPECT_EQ( "WRN: logWarningCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logWarning( "logWarning" );
   EXPECT_EQ( "WRN: logWarning", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logMinimalCtxt( "logMinimalCtxt", testCtxtId );
   EXPECT_EQ( "MIN: logMinimalCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logMinimal( "logMinimal" );
   EXPECT_EQ( "MIN: logMinimal", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logInfoCtxt( "logInfoCtxt", testCtxtId );
   EXPECT_EQ( "INF: logInfoCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logInfo( "logInfo" );
   EXPECT_EQ( "INF: logInfo", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );

   testAdapter.logDebugCtxt( "logDebugCtxt", testCtxtId );
   EXPECT_EQ( "DBG: logDebugCtxt", testAdapter.m_logString );
   EXPECT_EQ( testCtxtId, testAdapter.m_ctxtID );
   testAdapter.logDebug( "logDebug" );
   EXPECT_EQ( "DBG: logDebug", testAdapter.m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, testAdapter.m_ctxtID );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, onLogModeChanged )
{
   bool const mode { true };

   m_testObj_sp->onLogModeChanged( mode );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, onLogModeContextChanged )
{
   LogContextID const ctxtId { 1U };
   bool const         mode { true };

   m_testObj_sp->onLogModeContextChanged( ctxtId, mode );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, onLogLevelChanged )
{
   LogLevel const logLevel { LogLevel::Debug1 };

   m_testObj_sp->onLogLevelChanged( logLevel );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, onLogLevelContextChanged )
{
   LogContextID const ctxtId { 1U };
   LogLevel const     logLevel { LogLevel::Debug1 };

   m_testObj_sp->onLogLevelContextChanged( ctxtId, logLevel );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAdapterLogger, onLogModeAndLevelContextChanged )
{
   LogContextID const ctxtId { 1U };
   bool const         mode { true };
   LogLevel const     logLevel { LogLevel::Debug1 };

   m_testObj_sp->onLogModeAndLevelContextChanged( ctxtId, mode, logLevel );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
