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

const uint8_t engineName[] = "MyTestEngine";

//-----------------------------------------------------------------------------

class dia_MyTestEngine
   : public Engine
{
public:
   dia_MyTestEngine( const char* name, EngineBody& body, EngineConfiguration& config )
      : Engine( name, body, config )
   {
   }

   dia_MyTestEngine( const char* name, EngineConfiguration& config )
      : Engine( name, config )
   {
   }
};

//-----------------------------------------------------------------------------


class dia_UTEngine
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   ukernel::HashCalculator* mpHashCalc;
};

//-----------------------------------------------------------------------------

void dia_UTEngine::SetUp( void )
{
   mpHashCalc = ukernel::getInstanceOfHashCalculator();
}

//-----------------------------------------------------------------------------

void dia_UTEngine::TearDown( void )
{
   ukernel::releaseInstanceOfHashCalculator();
   ukernel::MockHashCalculator::useMockSingleton = false;
   mpHashCalc                                    = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngine, constructor )
{
   dia_MockEngineConfiguration engineConfig;

   // we want to fake the hash code calculation
   ukernel::releaseInstanceOfHashCalculator();

   ukernel::MockHashCalculator::useMockSingleton = true;
   mpHashCalc                                    = ukernel::getInstanceOfHashCalculator();

   EXPECT_CALL( *( (ukernel::MockHashCalculator*) mpHashCalc ), getHashCode( An<const std::string&>() ) ).WillOnce( Return( 25 ) );

   dia_MyTestEngine engine( (const char*) engineName, engineConfig );

   EXPECT_STREQ( (const char*) engineName, engine.getName() );
   EXPECT_EQ( 25U, engine.getUID() );
   EXPECT_FALSE( engine.isServer() );
   EXPECT_FALSE( engine.isClient() );
   EXPECT_EQ( &engineConfig, &( engine.getConfiguration() ) );
//   EXPECT_EQ((MessageBuffer*) 0, engine.getMessageBuffer());
}

/// Description:
///    Call different constructors of class Engine and call some test functions
///
/// Expected result:
///    Test functions return correct values.
TEST_F( dia_UTEngine, callFurtherConstructors )
{
   std::string                 l_engineName1 = "MyTestEngine1";
   dia_MockEngineConfiguration l_engineConfig;
   Engine                      l_engine1( l_engineName1, l_engineConfig );

   EXPECT_STREQ( l_engineName1.c_str(), l_engine1.getName() );
   EXPECT_EQ( &l_engineConfig, &( l_engine1.getConfiguration() ) );

   std::string        l_engineName2 = "MyTestEngine2";
   dia_MockEngineBody l_mockEngineBody( l_engine1 );

   l_mockEngineBody.setup();
   Engine l_engine2( l_engineName2, l_mockEngineBody, l_engineConfig );

   EXPECT_STREQ( l_engineName2.c_str(), l_engine2.getName() );
   EXPECT_EQ( &l_engineConfig, &( l_engine2.getConfiguration() ) );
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
   dia_MyTestEngine            engine( (const char*) engineName, mockEngineBody, mockEngineConfig );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
   EXPECT_TRUE( engine.isSetupDone() );
   // if setup is already done, the function returns DIA_SUCCESS without a need to do anything
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_ok_BodyAssignedSeparately )
{
   dia_MockEngineBody          mockEngineBody;
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) engineName, mockEngineConfig );

   engine.setBody( mockEngineBody );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_SUCCESS, engine.setup() );
   EXPECT_TRUE( engine.isSetupDone() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_failed_noBody )
{
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) engineName, mockEngineConfig );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_FAILED, engine.setup() );
   EXPECT_FALSE( engine.isSetupDone() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngine, setup_failed_bodySetupFailed )
{
   dia_MockEngineBody          mockEngineBody;
   dia_MockEngineConfiguration mockEngineConfig;
   dia_MyTestEngine            engine( (const char*) engineName, mockEngineBody, mockEngineConfig );

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_FALSE( engine.isSetupDone() );
   EXPECT_EQ( DIA_FAILED, engine.setup() );
   EXPECT_FALSE( engine.isSetupDone() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngine, shutdown_ok )
{
   dia_MockEngineConfiguration engineConfig;
   dia_MyTestEngine            engine( (const char*) engineName, engineConfig );

   EXPECT_EQ( DIA_SUCCESS, engine.shutdown() );
}

} // namespace engine

} // namespace dia
