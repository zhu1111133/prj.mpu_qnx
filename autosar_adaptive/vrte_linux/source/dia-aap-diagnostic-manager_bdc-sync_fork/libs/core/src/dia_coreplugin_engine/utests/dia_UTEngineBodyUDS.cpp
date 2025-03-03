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
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_MockEngineConfiguration.h>
#include <dia_Engine.h>
#include <dia_EngineBodyUDS.h>

using namespace testing;

namespace dia {

namespace engine {

class dia_UTEngineBodyUDS
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void dia_UTEngineBodyUDS::SetUp( void )
{
}

//-----------------------------------------------------------------------------

void dia_UTEngineBodyUDS::TearDown( void )
{
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    Tests work without problems and deliver correct results.
TEST_F( dia_UTEngineBodyUDS, simpleTests )
{
   std::string                 l_engineName = "MyTestEngine1";
   dia_MockEngineConfiguration l_engineConfig;
   Engine                      l_engine( l_engineName, l_engineConfig );

   engine::EngineBodyUDS* pEngineBodyUds { engine::EngineBodyUDS::getInstance() };

   ASSERT_NE( nullptr, pEngineBodyUds );
   EXPECT_EQ( DIA_SUCCESS, pEngineBodyUds->setup() );
}

} // namespace engine

} // namespace dia
