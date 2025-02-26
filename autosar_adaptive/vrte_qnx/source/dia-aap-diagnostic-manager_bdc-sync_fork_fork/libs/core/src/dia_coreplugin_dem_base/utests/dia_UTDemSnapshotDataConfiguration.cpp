/*!
 * \file       dia_UTDemSnapshotDataConfiguration.cpp
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_DemSnapshotDataConfiguraton.h"

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemSnapshotDataConfiguration
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

void UTDemSnapshotDataConfiguration::SetUp()
{
}

void UTDemSnapshotDataConfiguration::TearDown()
{
}

TEST_F( UTDemSnapshotDataConfiguration, create_default )
{
   SnapshotDataConfiguration config;

   ASSERT_EQ( 0, config.m_RecordNumber );
   ASSERT_EQ( eTriggerDataCapture::ON_FAILED, config.m_TriggerDataCapture );
   ASSERT_EQ( false, config.m_IsUpdateEnabled );
}

TEST_F( UTDemSnapshotDataConfiguration, create_custom )
{
   SnapshotDataConfiguration config( 0x25, eTriggerDataCapture::ON_PENDING, true );

   ASSERT_EQ( 0x25, config.m_RecordNumber );
   ASSERT_EQ( eTriggerDataCapture::ON_PENDING, config.m_TriggerDataCapture );
   ASSERT_EQ( true, config.m_IsUpdateEnabled );
}

}

}
