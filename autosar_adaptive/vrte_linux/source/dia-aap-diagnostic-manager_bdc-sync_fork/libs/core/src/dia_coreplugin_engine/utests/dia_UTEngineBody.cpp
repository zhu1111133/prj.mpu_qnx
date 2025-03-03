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

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_MockEngineConfiguration.h>
#include <dia_Engine.h>
#include <dia_EngineBody.h>

using namespace testing;


namespace dia {

namespace engine {

class dia_TestEngineBody
   : public EngineBody
{
public:
   dia_TestEngineBody( void );

   dia_TestEngineBody( /*const*/ Engine& engine )
      : EngineBody( engine )
   {
   }

   ~dia_TestEngineBody() override
   {
   }

   void setEngine( Engine* pEngine ) override
   {
      EngineBody::setEngine( pEngine );
   }
};


class dia_UTEngineBody
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void dia_UTEngineBody::SetUp( void )
{
}

//-----------------------------------------------------------------------------

void dia_UTEngineBody::TearDown( void )
{
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    Tests work without problems and deliver correct results.
TEST_F( dia_UTEngineBody, simpleTests )
{
   std::string                 l_engineName = "MyTestEngine1";
   dia_MockEngineConfiguration l_engineConfig;
   Engine                      l_engine( l_engineName, l_engineConfig );

   dia_TestEngineBody l_testEngineBody( l_engine );

   EXPECT_EQ( DIA_SUCCESS, l_testEngineBody.setup() );
   ukernel::TimerID l_timerID( 0xFFFFFFFFU );

   l_testEngineBody.vOnTimerElapsed( l_timerID );
   l_testEngineBody.setEngine( &l_engine );
}

} // namespace engine

} // namespace dia
