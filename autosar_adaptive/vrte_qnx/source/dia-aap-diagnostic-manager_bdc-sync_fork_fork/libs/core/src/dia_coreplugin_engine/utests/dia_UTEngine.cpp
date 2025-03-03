/*!
 * \file
 *
 * \brief     {insert brief description here}
 *
 * \details   {insert file description here}
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>
#include <string.h>
#include <gtest/gtest.h>

#include "dia_MockEngineBody.h"
#include "dia_MockEngineConfiguration.h"
#include <dia_MockHashCalculator.h>

#include "matchers/ByteStreamDataEq.h"
#include <dia_Engine.h>

using namespace testing;

namespace dia {

namespace engine {

const uint8_t g_engineName[] = "MyTestEngine";

// ------------------------------------------------------------------------------------------------

class dia_MyTestEngine
   : public Engine
{
public:
   dia_MyTestEngine( const char* f_name, EngineBody& f_body, EngineConfiguration& f_config )
      : Engine( f_name, f_body, f_config )
   {
   }

   dia_MyTestEngine( const char* f_name, EngineConfiguration& f_config )
      : Engine( f_name, f_config )
   {
   }
};

// ------------------------------------------------------------------------------------------------


class dia_UTEngine
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   ukernel::HashCalculator* m_hashCalc_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

void dia_UTEngine::SetUp( void )
{
   m_hashCalc_p = ukernel::getInstanceOfHashCalculator();
}

// ------------------------------------------------------------------------------------------------

void dia_UTEngine::TearDown( void )
{
   ukernel::releaseInstanceOfHashCalculator();
   ukernel::MockHashCalculator::useMockSingleton = false;
   m_hashCalc_p                                  = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngine, constructor )
{
   dia_MockEngineConfiguration engineConfig;

   // we want to fake the hash code calculation
   ukernel::releaseInstanceOfHashCalculator();

   ukernel::MockHashCalculator::useMockSingleton = true;
   m_hashCalc_p                                  = ukernel::getInstanceOfHashCalculator();
   std::string valHasString( (const char*) g_engineName );

   // we have multiple calls for all registered trace contexts aka "namespaces"
   EXPECT_CALL( *( (ukernel::MockHashCalculator*) m_hashCalc_p ), getHashCode( An<const std::string&>() ) )
   .WillRepeatedly( testing::Return( 25U ) );

   dia_MyTestEngine engine( (const char*) g_engineName, engineConfig );

   EXPECT_STREQ( (const char*) g_engineName, engine.getName() );
   EXPECT_EQ( 25U, engine.getUID() );
   EXPECT_FALSE( engine.isServer() );
   EXPECT_FALSE( engine.isClient() );
   EXPECT_EQ( &engineConfig, &( engine.getConfiguration() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call different constructors of class Engine and call some test functions
///
/// Expected result:
///    Test functions return correct values.
TEST_F( dia_UTEngine, callFurtherConstructors )
{
   std::string                 engineName1 = "MyTestEngine1";
   dia_MockEngineConfiguration engineConfig;
   Engine                      engine1( engineName1, engineConfig );

   EXPECT_STREQ( engineName1.c_str(), engine1.getName() );
   EXPECT_EQ( &engineConfig, &( engine1.getConfiguration() ) );

   std::string        engineName2 = "MyTestEngine2";
   dia_MockEngineBody mockEngineBody( engine1 );

   mockEngineBody.setup();
   Engine engine2( engineName2, mockEngineBody, engineConfig );

   EXPECT_STREQ( engineName2.c_str(), engine2.getName() );
   EXPECT_EQ( &engineConfig, &( engine2.getConfiguration() ) );
}

/// Description:
///    Call setup() and isSetupDone() for class Engine and test that functions returns correct information
///
/// Expected result:
///    Setup is successful and functions return correct values.
TEST_F( dia_UTEngine, setup_ok )
{
   dia_MockEngineBody          mockEngineBody;
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) g_engineName, mockEngineBody, mockEngineConfig );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
   EXPECT_TRUE( engine.isSetupDone() );
   // if setup is already done, the function returns DIA_SUCCESS without a need to do anything
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_ok_BodyAssignedSeparately )
{
   dia_MockEngineBody          mockEngineBody;
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) g_engineName, mockEngineConfig );

   engine.setBody( mockEngineBody );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
   EXPECT_TRUE( engine.isSetupDone() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_failed_noBody )
{
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) g_engineName, mockEngineConfig );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_FAILED, engine.setup() );
   EXPECT_FALSE( engine.isSetupDone() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_failed_bodySetupFailed )
{
   dia_MockEngineBody          mockEngineBody;
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) g_engineName, mockEngineBody, mockEngineConfig );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_FAILED, engine.setup() );
   EXPECT_FALSE( engine.isSetupDone() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngine, shutdown_ok )
{
   dia_MockEngineConfiguration engineConfig;
   dia_MyTestEngine            engine( (const char*) g_engineName, engineConfig );

   EXPECT_EQ( DIA_SUCCESS, engine.shutdown() );
}

} // namespace engine

} // namespace dia
