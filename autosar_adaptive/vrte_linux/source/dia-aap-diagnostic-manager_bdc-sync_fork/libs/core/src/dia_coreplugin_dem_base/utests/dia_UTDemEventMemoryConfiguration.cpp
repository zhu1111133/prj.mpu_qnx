/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_DemEventMemoryConfiguration.h>

namespace dia {

namespace dem {

class UTDemEventMemoryConfiguration
   : public ::testing::Test
{
public:
   UTDemEventMemoryConfiguration()
   {
      std::vector<EventRecordData>                  l_EventRecordData;
      std::shared_ptr<EventMemoryConfigurationData> l_CfgData =
         std::make_shared<EventMemoryConfigurationData>( "TEST", 1, 0, 0, l_EventRecordData, "TEST" );

      mTestObj = std::make_shared<EventMemoryConfiguration>( l_CfgData );
   }

   ~UTDemEventMemoryConfiguration()
   {
      mTestObj = nullptr;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<EventMemoryConfiguration> mTestObj { nullptr };
};

void UTDemEventMemoryConfiguration::SetUp()
{
}

void UTDemEventMemoryConfiguration::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

//! adding a nullptr as DATA to EventMemoryConfiguration
TEST_F( UTDemEventMemoryConfiguration, addNullptr )
{
   mTestObj = std::make_shared<EventMemoryConfiguration>( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
