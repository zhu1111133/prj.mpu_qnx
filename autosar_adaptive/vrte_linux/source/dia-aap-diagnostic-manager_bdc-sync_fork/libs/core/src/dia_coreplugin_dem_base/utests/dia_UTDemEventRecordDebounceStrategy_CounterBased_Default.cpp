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
#include <dia_DemEventRecordDebounceStrategy_CounterBased_Default.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventRecordDebounceStrategy_CounterBased_Default
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_CounterBased_Default::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordDebounceStrategy_CounterBased_Default::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, constructor_1 )
{
   // we will use fake numbers just to test constructor
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", 42, 23, 23 ) };

   ASSERT_NE( nullptr, strategy );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, constructor_2 )
{
   // we will use fake numbers just to test constructor
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", 42, 23, 1U, 23, 1U ) };

   ASSERT_NE( nullptr, strategy );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_pass )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   ASSERT_TRUE( strategy->pass() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_fail )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   ASSERT_TRUE( strategy->fail() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prepass_defaultValues )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   int8_t value { strategy->getFaultDetectionCounter() };
   int8_t tmp { 0 };

   // currently default m_CounterPassedThreshold is -5 --> 5 calls before passed (step size is 1)
   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( value, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_TRUE( strategy->prepass() );
   EXPECT_EQ( -128, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prefail_defaultValues )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   int8_t value { strategy->getFaultDetectionCounter() };
   int8_t tmp { 0 };

   // currently default m_CounterFailedThreshold is -5 --> 5 calls before failed (step size is 1)
   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( value, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_TRUE( strategy->prefail() );
   EXPECT_EQ( 127, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prefail_Constructor1 )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { 3 };
   uint8_t const counterIncrementStepSize { 3 };
   int16_t const counterPassedThreshold { 5 };
   uint8_t const counterDecrementStepSize { 5 };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterIncrementStepSize, counterPassedThreshold,
                                                        counterDecrementStepSize ) };

   int8_t const value { strategy->getFaultDetectionCounter() };

   // currently default m_CounterFailedThreshold is -5 --> 3 calls before failed (increment step size is 3, decrement step size 5)
   // first call should be true, since we hit the threshold
   ASSERT_TRUE( strategy->prefail() );
   EXPECT_LT( value, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prefail_Constructor2 )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { 3 };
   int16_t const counterPassedThreshold { -5 };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterPassedThreshold ) };

   int8_t value = strategy->getFaultDetectionCounter();
   int8_t tmp { 0 };

   // currently default m_CounterFailedThreshold is -5 --> 3 calls before failed (step size is 1)
   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( value, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prefail() );
   EXPECT_LT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   // reaching upper threashold --> FDC == max
   ASSERT_TRUE( strategy->prefail() );
   EXPECT_EQ( 127, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_FALSE( strategy->prepass() );
   EXPECT_GT( tmp, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   ASSERT_TRUE( strategy->prepass() );
   EXPECT_EQ( -128, strategy->getFaultDetectionCounter() );
   tmp = strategy->getFaultDetectionCounter();

   // since we already reached the threshold, nothing should change after calling prepass again
   ASSERT_TRUE( strategy->prepass() );
   EXPECT_EQ( -128, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prepass_false )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prepass() );
   EXPECT_NE( 0, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_prefail_false )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prefail() );
   EXPECT_NE( 0, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_allParameters_prefail )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { 3 };
   uint8_t const counterIncrementStepSize { 3 };
   int16_t const counterPassedThreshold { -5 };
   uint8_t const counterDecrementStepSize { 5 };
   bool const    counterJumpDown { true };
   int16_t const counterJumpDownValue { -10 };
   bool const    counterJumpUp { true };
   int16_t const counterJumpUpValue { 10 };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterIncrementStepSize, counterPassedThreshold,
                                                        counterDecrementStepSize, counterJumpDown, counterJumpDownValue, counterJumpUp, counterJumpUpValue ) };

   // since we start with counter == 0 and Range 3 .. -5, our init FDC is != 0
   EXPECT_NE( 0, strategy->getFaultDetectionCounter() );
   ASSERT_TRUE( strategy->prefail() );
   EXPECT_EQ( 127, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_allParameters_prepass )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { 3 };
   uint8_t const counterIncrementStepSize { 3 };
   int16_t const counterPassedThreshold { -5 };
   uint8_t const counterDecrementStepSize { 5 };
   bool const    counterJumpDown { true };
   int16_t const counterJumpDownValue { -10 };
   bool const    counterJumpUp { true };
   int16_t const counterJumpUpValue { 10 };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterIncrementStepSize, counterPassedThreshold,
                                                        counterDecrementStepSize, counterJumpDown, counterJumpDownValue, counterJumpUp, counterJumpUpValue ) };

   // since we start with counter == 0 and Range 3 .. -5, our init FDC is != 0
   EXPECT_NE( 0, strategy->getFaultDetectionCounter() );
   ASSERT_TRUE( strategy->prepass() );
   EXPECT_EQ( -128, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_allParameters_wrongRange )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { 3 };
   uint8_t const counterIncrementStepSize { 3 };
   int16_t const counterPassedThreshold { 3 };
   uint8_t const counterDecrementStepSize { 3 };
   bool const    counterJumpDown { true };
   int16_t const counterJumpDownValue { -10 };
   bool const    counterJumpUp { true };
   int16_t const counterJumpUpValue { 10 };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterIncrementStepSize, counterPassedThreshold,
                                                        counterDecrementStepSize, counterJumpDown, counterJumpDownValue, counterJumpUp, counterJumpUpValue ) };

   // since we start with counter == 0 and Range 3 .. -5, our init FDC is != 0
   EXPECT_NE( 0, strategy->getFaultDetectionCounter() );
   ASSERT_TRUE( strategy->prepass() );
   // since the range will be 0, we will get back PreFailed Threshold as defined in ISO_14229-1_2013 (== 127)
   EXPECT_EQ( 127, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //
// TODO not yet implemented ... so additional checks are needed afterwards

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_reset )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
   ASSERT_TRUE( strategy->reset() );
   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_freeze )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   ASSERT_TRUE( strategy->freeze() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_saveToNVM )
{
   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default" ) };

   ASSERT_TRUE( strategy->saveToNVM() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// max value checks

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEventRecordDebounceStrategy_CounterBased_Default, DebounceStrategy_allParameters_prepass_MAX )
{
   int32_t const counter { 0 };
   int16_t const counterFailedThreshold { INT16_MAX };
   uint8_t const counterIncrementStepSize { UINT8_MAX };
   int16_t const counterPassedThreshold { INT16_MIN };
   uint8_t const counterDecrementStepSize { UINT8_MAX };

   std::shared_ptr<dem::DebounceStrategy> strategy { std::make_shared<DebounceStrategy_CounterBased_Default>(
                                                        "DebounceStrategy_CounterBased_Default", counter, counterFailedThreshold, counterIncrementStepSize, counterPassedThreshold,
                                                        counterDecrementStepSize ) };

   // since we start with counter == 0 and Range INT16_MAX .. INT16_MIN
   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prepass() );
   EXPECT_EQ( -1, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prepass() );
   EXPECT_EQ( -2, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prefail() );
   EXPECT_EQ( -1, strategy->getFaultDetectionCounter() );
   ASSERT_FALSE( strategy->prefail() );
   EXPECT_EQ( 0, strategy->getFaultDetectionCounter() );
}

} // namespace dem

} // namespace dia
