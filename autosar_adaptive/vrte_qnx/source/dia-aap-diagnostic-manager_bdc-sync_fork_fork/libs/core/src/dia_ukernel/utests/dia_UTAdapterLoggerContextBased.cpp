/*!
 * \file
 *
 * \brief      UT for AdapterLoggerContextBased Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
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

class UTAdapterLoggerContextBasedDummy
   : public AdapterLoggerContextBased
{
public:
   UTAdapterLoggerContextBasedDummy() = delete;

   UTAdapterLoggerContextBasedDummy( std::string const& f_str )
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

//-----------------------------------------------------------------------------

class UTAdapterLoggerContextBased
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<UTAdapterLoggerContextBasedDummy> m_testObj_sp;
};

//-----------------------------------------------------------------------------

void UTAdapterLoggerContextBased::SetUp()
{
   m_testObj_sp.reset( new UTAdapterLoggerContextBasedDummy( "UT_TestAdapterLoggerContextBasedDummy" ) );
}

//-----------------------------------------------------------------------------

void UTAdapterLoggerContextBased::TearDown()
{
   m_testObj_sp = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logFatal )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logFatal( "logFatal" );
   EXPECT_EQ( "FAT: logFatal", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logError )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logError( "logError" );
   EXPECT_EQ( "ERR: logError", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logWarning )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logWarning( "logWarning" );
   EXPECT_EQ( "WRN: logWarning", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logMinimal )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logMinimal( "logMinimal" );
   EXPECT_EQ( "MIN: logMinimal", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logInfo )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logInfo( "logInfo" );
   EXPECT_EQ( "INF: logInfo", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, logDebug )
{
   m_testObj_sp->m_ctxtID = 0xFFFFU; // overwrite default value SYS_TRC_CTXT_ID
   m_testObj_sp->logDebug( "logDebug" );
   EXPECT_EQ( "DBG: logDebug", m_testObj_sp->m_logString );
   EXPECT_EQ( SYS_TRC_CTXT_ID, m_testObj_sp->m_ctxtID );
}

//-----------------------------------------------------------------------------

TEST_F( UTAdapterLoggerContextBased, callCtxtDefaultImplementations )
{
   // default implementation is empty but needs to be called to execute the branches
   uint16_t ctxtID { 0xFFFF };

   m_testObj_sp->logFatalCtxt( "logDebug", ctxtID );
   m_testObj_sp->logErrorCtxt( "logDebug", ctxtID );
   m_testObj_sp->logWarningCtxt( "logDebug", ctxtID );
   m_testObj_sp->logMinimalCtxt( "logDebug", ctxtID );
   m_testObj_sp->logInfoCtxt( "logDebug", ctxtID );
   m_testObj_sp->logDebugCtxt( "logDebug", ctxtID );

   m_testObj_sp->AdapterLoggerContextBased::logFatalCtxt( "logDebug", ctxtID );
   m_testObj_sp->AdapterLoggerContextBased::logErrorCtxt( "logDebug", ctxtID );
   m_testObj_sp->AdapterLoggerContextBased::logWarningCtxt( "logDebug", ctxtID );
   m_testObj_sp->AdapterLoggerContextBased::logMinimalCtxt( "logDebug", ctxtID );
   m_testObj_sp->AdapterLoggerContextBased::logInfoCtxt( "logDebug", ctxtID );
   m_testObj_sp->AdapterLoggerContextBased::logDebugCtxt( "logDebug", ctxtID );
}

} // namespace ukernel

} // namespace dia
