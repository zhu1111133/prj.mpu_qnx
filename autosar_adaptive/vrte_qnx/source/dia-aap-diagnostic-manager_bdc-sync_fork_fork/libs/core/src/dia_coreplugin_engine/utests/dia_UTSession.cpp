/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include <gtest/gtest.h>
#include <dia_Session.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>

namespace dia {

namespace engine {

class dia_UnitTestSession
   : public ::testing::Test
{
public:
   dia_UnitTestSession()
      : m_MockEngineServer( nullptr )
   {
   }

protected:
   void SetUp() override
   {
      m_MockEngineServer = new dia_MockEngineServer( "MyEngineServer", m_MockEngineServerConfiguration );
   }

   void TearDown() override
   {
      delete m_MockEngineServer;
      m_MockEngineServer = nullptr;
   }

protected:
   MockEngineServerConfiguration m_MockEngineServerConfiguration;
   dia_MockEngineServer*         m_MockEngineServer;
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UnitTestSession, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   uint8_t const sessionID = 1;
   Session       session( sessionID, *m_MockEngineServer, engine::SessionTimingParameter( 51, 5010, 0, 0 ) );

   EXPECT_EQ( DIA_SUCCESS, session.onResetSession() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestSession, TestConstructor )
{
   uint8_t const sessionID = 1;

   Session              session( sessionID, *m_MockEngineServer, engine::SessionTimingParameter( 51, 5010, 0, 0 ) );
   std::vector<uint8_t> responseData;

   tDiaResult result = session.getResponseParameters( responseData );

   ASSERT_EQ( DIA_SUCCESS, result );
   ASSERT_EQ( 4U, responseData.size() );

   // 0x0033 = 51ms
   EXPECT_EQ( 0x00, responseData[0] );
   EXPECT_EQ( 0x33, responseData[1] );
   // 0x01F5 = 501 to represent 5010 ms in 10 ms resolution
   EXPECT_EQ( 0x01, responseData[2] );
   EXPECT_EQ( 0xF5, responseData[3] );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestSession, TestDeprecatedConstructor )
{
   uint8_t const sessionID = 1;

   Session              session( sessionID, *m_MockEngineServer );
   std::vector<uint8_t> responseData;

   tDiaResult result = session.getResponseParameters( responseData );

   ASSERT_EQ( DIA_SUCCESS, result );
   EXPECT_EQ( 0U, responseData.size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of setEngine
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UnitTestSession, setEngineSuccess )
{
   Session               session( 1U, *m_MockEngineServer, engine::SessionTimingParameter( 51, 5010, 0, 0 ) );
   dia_MockEngineServer* newEngine = new dia_MockEngineServer( "MyNewEngineServer", m_MockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, session.setEngine( *newEngine ) );
   EXPECT_EQ( newEngine, session.getEngine() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
