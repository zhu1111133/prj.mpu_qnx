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
#include <gtest/gtest.h>

#include <iostream>

#include <dia_EngineConfiguration.h>

using namespace ::testing;


namespace dia {

namespace engine {

class TestEngineConfiguration
   : public EngineConfiguration
{
public:
   TestEngineConfiguration()
      : EngineConfiguration()
   {
   }

   TestEngineConfiguration( const char* f_Name )
      : EngineConfiguration( f_Name )
   {
   }

   tDiaResult loadConfiguration() override
   {
      return DIA_SUCCESS;
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

class dia_UTEngineConfiguration
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<TestEngineConfiguration> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTEngineConfiguration::SetUp()
{
   m_TestObj = std::make_shared<TestEngineConfiguration>( "myEngineConfiguration" );
}

//------------------------------------------------------------------------------------------------------------------ //

void dia_UTEngineConfiguration::TearDown()
{
   m_TestObj = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Get Name of object.
///
/// Expected result:
///    Functions return name of object.
TEST_F( dia_UTEngineConfiguration, getName )
{
   ASSERT_STREQ( "myEngineConfiguration", m_TestObj->getName() );
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Get protocol of engine configuration.
///
/// Expected result:
///    Functions return DIA_EN_PROTOCOL_UDS value.
TEST_F( dia_UTEngineConfiguration, getProtocol )
{
   ASSERT_EQ( DIA_EN_PROTOCOL_UDS, m_TestObj->getProtocol() );
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Get protocol of engine configuration.
///
/// Expected result:
///    Functions return DIA_EN_PROTOCOL_UDS value.
TEST_F( dia_UTEngineConfiguration, getProtocol_withoutName )
{
   auto l_TestObj = std::make_shared<TestEngineConfiguration>();

   ASSERT_EQ( DIA_EN_PROTOCOL_UNKNOWN, l_TestObj->getProtocol() );

   l_TestObj.reset();
}

//------------------------------------------------------------------------------------------------------------------ //

} // namespace engine

} // namespace dia
