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
 */
// project headers
#define private   public
#include <dia_AdapterLogger.h>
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

//-----------------------------------------------------------------------------

class UTAdapterLogger
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<UTAdapterLoggerDummy> m_testObj_sp;
};

//-----------------------------------------------------------------------------

void UTAdapterLogger::SetUp()
{
   m_testObj_sp.reset( new UTAdapterLoggerDummy( "UT_TestAdapterLoggerDefault" ) );
}

//-----------------------------------------------------------------------------

void UTAdapterLogger::TearDown()
{
   m_testObj_sp = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getTimestamp )
{
   std::string timeStampValue { m_testObj_sp->getTimestamp() };
   bool        logTimestamp { m_testObj_sp->getLogTimestamp() };

   EXPECT_FALSE( timeStampValue.empty() );
   EXPECT_FALSE( logTimestamp );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getFormatSpecifiers )
{
   std::string                   separator;
   std::list<LogFormatSpecifier> formatSpecifiers;

   m_testObj_sp->getFormatSpecifiers( formatSpecifiers, separator );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logFatal )
{
   m_testObj_sp->logFatal( "Fatal UTTest log" );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logError )
{
   m_testObj_sp->logError( "Error UTTest log" );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logWarning )
{
   m_testObj_sp->logWarning( "Warning UTTest log" );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logMinimal )
{
   m_testObj_sp->logMinimal( "Minimal UTTest log" );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logInfo )
{
   m_testObj_sp->logInfo( "Info UTTest log" );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, logDebug )
{
   m_testObj_sp->logDebug( "Debug UTTest log" );
}

//-----------------------------------------------------------------------------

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
   std::size_t foundFolder = filePath.find_last_of( "/" );
   ASSERT_NE( std::string::npos, foundFolder );
   std::string folder = filePath.substr( 0, foundFolder );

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

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLogger, getLogLevelString )
{

   std::vector<std::pair<LogLevel, std::string>> levelMap = {
      { LogLevel::Fatal, "[FAT] " },
      { LogLevel::Error, "[ERR] " },
      { LogLevel::Warning, "[WRN] " },
      { LogLevel::Minimal, "[MIN] " },
      { LogLevel::Info1, "[INF1] " },
      { LogLevel::Info2, "[INF2] " },
      { LogLevel::Info3, "[INF3] " },
      { LogLevel::Info4, "[INF4] " },
      { LogLevel::Info, "[INF5] " },
      { LogLevel::Debug1, "[DBG1] " },
      { LogLevel::Debug2, "[DBG2] " },
      { LogLevel::Debug3, "[DBG3] " },
      { LogLevel::Debug4, "[DBG4] " },
      { LogLevel::Debug, "[DBG5] " }
   };

   auto testObj { std::make_shared< UTAdapterLoggerDummy>( "UT_TestAdapterLoggerDefault2" ) };

   for (auto const e : levelMap)
   {
      std::string retVal { std::string( testObj->getLogLevelString( e.first ) ) };
      EXPECT_EQ( e.second, retVal );
   }
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
