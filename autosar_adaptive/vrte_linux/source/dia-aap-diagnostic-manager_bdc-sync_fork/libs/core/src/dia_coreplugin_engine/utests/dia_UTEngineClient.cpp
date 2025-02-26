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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include <gtest/gtest.h>

#include <iostream>

#include <dia_EngineClientConfiguration.h>
#include <dia_EngineClient.h>
#include <dia_MockEngineConfiguration.h>
#include <dia_MockEngineBody.h>
#include <dia_Engine.h>


using namespace ::testing;


namespace dia {

namespace engine {

// ----------------------------------------------------------------------------------------------------------------- //

class dia_UTEngineClient
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTEngineClient::SetUp( void )
{
}

//-----------------------------------------------------------------------------

void dia_UTEngineClient::TearDown( void )
{
}

//-----------------------------------------------------------------------------

/// Description:
///    Test constructor and simple functions for EngineClientConfiguration
///
/// Expected result:
///    Functions return correct values.
TEST_F( dia_UTEngineClient, simpleTestsForEngineConfig )
{
   std::string               l_configName = "MyConfigName";
   EngineClientConfiguration l_clientConfig( l_configName );

   EXPECT_EQ( DIA_SUCCESS, l_clientConfig.loadConfiguration() );
   EXPECT_EQ( DIA_EN_PROTOCOL_UDS, l_clientConfig.getProtocol() );

   dia_MockEngineConfiguration l_engineConfig;
   Engine                      l_engine( "TestEngine", l_engineConfig );

   l_clientConfig.setEngine( &l_engine ); // no return value. Cannot be tested
}

/// Description:
///    Test constructor and simple functions for EngineClient. Note that some functions still need a sensible implementation.
///
/// Expected result:
///    Functions return correct values.
TEST_F( dia_UTEngineClient, simpleTestsForEngineClient )
{
   std::string               l_configName1 = "MyConfigName1";
   EngineClientConfiguration l_clientConfig1( l_configName1 );

   std::string  l_clientName1 = "MyClientName1";
   EngineClient l_engineClient1( l_clientName1, l_clientConfig1 );

   EXPECT_TRUE( l_engineClient1.isClient() );
   // just call the following function for increase of coverage
   l_engineClient1.getClientConfiguration();

   std::vector<tArgsType> args;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient1.startControl( args ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient1.startControl( args, true ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient1.stopControl() );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient1.execute() );

   EXPECT_EQ( DIA_FAILED, l_engineClient1.setup() );
   EXPECT_EQ( DIA_FAILED, l_engineClient1.setup() );

   // Tests with other constructor
   const char                l_configName2[] = "MyConfigName2";
   EngineClientConfiguration l_clientConfig2( l_configName2 );

   const char   l_clientName2[] = "MyClientName2";
   EngineClient l_engineClient2( l_clientName2, l_clientConfig2 );

   EXPECT_TRUE( l_engineClient2.isClient() );
   // just call the following function for increase of coverage
   l_engineClient2.getClientConfiguration();

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient2.startControl( args ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient2.startControl( args, true ) );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient2.stopControl() );
   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, l_engineClient2.execute() );

   dia_MockEngineBody l_body;

   l_engineClient2.setBody( l_body );
   EXPECT_EQ( DIA_SUCCESS, l_engineClient2.setup() );
   EXPECT_EQ( DIA_SUCCESS, l_engineClient2.setup() );
}

} // namespace engine

} // namespace dia
