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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <dia_DemEventRecordDebounceStrategy_TimerBased_Default.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventRecordDebounceStrategy_TimerBased_Default
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_TimerBased_Default::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_TimerBased_Default::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_pass )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->pass() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_prepass )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->prepass() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_fail )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->fail() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_prefail )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->prefail() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_reset )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->reset() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_freeze )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->freeze() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_saveToNVM )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   ASSERT_TRUE( strategy->saveToNVM() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_TimerBased_Default, DebounceStrategy_getFaultDetectionCounter )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_TimerBased_Default>( "DebounceStrategy_TimerBased_Default" ) };

   // default Detection Counter is 0
   ASSERT_EQ( 0, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
