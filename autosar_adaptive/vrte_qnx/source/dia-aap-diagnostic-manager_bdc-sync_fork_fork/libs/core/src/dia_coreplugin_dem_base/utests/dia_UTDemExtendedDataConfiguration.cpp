/*!
 * \file       dia_UTDemExtendedDataConfiguration.cpp
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_DemExtendedDataConfiguration.h"

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemExtendedDataConfiguration
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDemExtendedDataConfiguration::SetUp()
{
}

void UTDemExtendedDataConfiguration::TearDown()
{
}

TEST_F( UTDemExtendedDataConfiguration, create_default )
{
   ExtendedDataConfiguration config;

   ASSERT_EQ( 0, config.m_RecordNumber );
   ASSERT_EQ( eTriggerDataCapture::ON_FAILED, config.m_TriggerDataCapture );
   ASSERT_FALSE( config.m_IsUpdateEnabled );
}

}

}
