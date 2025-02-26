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
#include <dia_DemEventRecordDebounceStrategy_Default.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventRecordDebounceStrategy_Default
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

// protected:
//    std::shared_ptr<dem::DebounceStrategy> m_DebounceStrategy;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_Default::SetUp()
{
   // m_DebounceStrategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_Default::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_pass )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->pass() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_prepass )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->prepass() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_fail )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->fail() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_prefail )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->prefail() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_reset )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->reset() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_freeze )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->freeze() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_Default, DebounceStrategy_saveToNVM )
{
   std::shared_ptr<dem::DebounceStrategy> strategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );

   ASSERT_TRUE( strategy->saveToNVM() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
