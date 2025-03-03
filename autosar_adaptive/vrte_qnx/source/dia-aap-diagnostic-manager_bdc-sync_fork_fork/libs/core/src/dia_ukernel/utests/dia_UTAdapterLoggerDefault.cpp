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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_core.h>
#include <dia_AdapterLoggerDefault.h>

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

class UTAdapterLoggerDefault
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<AdapterLoggerDefault> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTAdapterLoggerDefault::SetUp()
{
   m_TestObj.reset( new AdapterLoggerDefault( "UT_TestAdapterLoggerDefault" ) );
}

// ------------------------------------------------------------------

void UTAdapterLoggerDefault::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logFatal )
{
   m_TestObj->logFatal( "Fatal UTTest log" );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logError )
{
   m_TestObj->logError( "Error UTTest log" );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logWarning )
{
   m_TestObj->logWarning( "Warning UTTest log" );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logMinimal )
{
   m_TestObj->logMinimal( "Minimal UTTest log" );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logInfo )
{
   m_TestObj->logInfo( "Info UTTest log" );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterLoggerDefault, logDebug )
{
   m_TestObj->logDebug( "Debug UTTest log" );
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
