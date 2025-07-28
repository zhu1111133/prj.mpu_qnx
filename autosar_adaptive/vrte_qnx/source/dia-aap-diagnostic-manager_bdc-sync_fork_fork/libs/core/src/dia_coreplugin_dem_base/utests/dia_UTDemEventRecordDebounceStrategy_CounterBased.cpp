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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <iostream>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// project headers
#include <dia_DemEventRecordDebounceStrategy_CounterBased.h>


using namespace ::testing;

namespace dia {

namespace dem {

class DebounceStrategy_CounterBased_Test
   : public DebounceStrategy_CounterBased
{
   DebounceStrategy_CounterBased_Test() = delete;

   DebounceStrategy_CounterBased_Test( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy_CounterBased_Test& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   DebounceStrategy_CounterBased_Test( std::string const& f_Name )
      : DebounceStrategy_CounterBased( f_Name )
   {
   }

   DebounceStrategy_CounterBased_Test( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold, int16_t f_CounterPassedThreshold )
      : DebounceStrategy_CounterBased( f_Name, f_Counter, f_CounterFailedThreshold, f_CounterPassedThreshold )
   {
   }

   DebounceStrategy_CounterBased_Test( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold, uint8_t f_CounterIncrementStepSize,
                                       int16_t f_CounterPassedThreshold, uint8_t f_CounterDecrementStepSize )
      : DebounceStrategy_CounterBased( f_Name, f_Counter, f_CounterFailedThreshold, f_CounterIncrementStepSize, f_CounterPassedThreshold, f_CounterDecrementStepSize )
   {
   }

   bool fail() override
   {
      return true;
   }

   bool prefail() override
   {
      return true;
   }

   bool pass() override
   {
      return true;
   }

   bool prepass() override
   {
      return true;
   }

   bool reset() override
   {
      return true;
   }

   bool freeze() override
   {
      return true;
   }

   bool saveToNVM() override
   {
      return true;
   }

   int8_t getFaultDetectionCounter() const override
   {
      return 42;
   }

   //! virtual base class destructor
   ~DebounceStrategy_CounterBased_Test() override
   {
   }
};

class UTDemEventRecordDebounceStrategy_CounterBased
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

// ----------------------------------------------------------------------------

void UTDemEventRecordDebounceStrategy_CounterBased::SetUp()
{
}

// ----------------------------------------------------------------------------

void UTDemEventRecordDebounceStrategy_CounterBased::TearDown()
{
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased, constructor_1 )
{
   // we will use fake numbers just to test constructor
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Test>( "DebounceStrategy_CounterBased_Test" ) };

   ASSERT_NE( nullptr, strategy );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased, constructor_2 )
{
   // we will use fake numbers just to test constructor
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Test>( "DebounceStrategy_CounterBased_Test", 0, 2, -2 ) };

   ASSERT_NE( nullptr, strategy );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased, constructor_3 )
{
   // we will use fake numbers just to test constructor
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Test>( "DebounceStrategy_CounterBased_Test", 0, 2, 2U, -2, 2U ) };

   ASSERT_NE( nullptr, strategy );
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
