/**
 * \file       CAraComRbDiagConditionSkeleton_UT.cpp
 *
 * \brief      Contains unit tests for class CAraComRbDiagConditionSkeleton
 *
 * \details    Component Testing for CAraComRbDiagConditionSkeleton Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h>
#undef private

using namespace bosch::vrte::dia::rb_diag_eventmanagement::ara_com;

using _TConditionSkeleton     = condition::skeleton::CRbDiagConditionSkeleton;
using _TConditionSkeletonMock = condition::skeleton::CRbDiagConditionSkeletonMock;

std::shared_ptr<_TConditionSkeletonMock> _TConditionSkeleton::m_conditionSkeletonMock = nullptr;

class CAraComRbDiagConditionSkeleton_UT
   : public ::testing::Test
{
protected:
   virtual void SetUp()
   {
      _TConditionSkeleton::m_conditionSkeletonMock = std::make_shared<_TConditionSkeletonMock>();
      m_conditionSkeleton                          = std::make_unique<CAraComRbDiagConditionSkeleton>( ara::core::InstanceSpecifier( "condition_instance_specifier" ), "condition_process_identifier" );

      ASSERT_NE( nullptr, _TConditionSkeleton::m_conditionSkeletonMock );
      ASSERT_NE( nullptr, m_conditionSkeleton );
   }

   virtual void TearDown()
   {
      m_conditionSkeleton.reset();
      _TConditionSkeleton::m_conditionSkeletonMock.reset();

      m_conditionSkeleton                          = nullptr;
      _TConditionSkeleton::m_conditionSkeletonMock = nullptr;
   }

   std::unique_ptr<CAraComRbDiagConditionSkeleton> m_conditionSkeleton { nullptr };
};

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the offer() method when the service could not be offered
///
/// Expected result:
///   Verify that ara::core::Abort() is invoked.

TEST_F( CAraComRbDiagConditionSkeleton_UT, offer_error )
{
   EXPECT_DEATH(
   {
      EXPECT_CALL( ( *_TConditionSkeleton::m_conditionSkeletonMock ), OfferService() ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered ) ) );
      m_conditionSkeleton->offer();
   },
      "failed to offer the condition service instance" );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the offer() method when the service is successfully offered.
///
/// Expected result:
///   Verify that OfferService() is called.

TEST_F( CAraComRbDiagConditionSkeleton_UT, offer_success )
{
   EXPECT_CALL( ( *_TConditionSkeleton::m_conditionSkeletonMock ), OfferService() ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   m_conditionSkeleton->offer();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the stopOffer() method.
///
/// Expected result:
///   Verify that StopOfferService() is called.

TEST_F( CAraComRbDiagConditionSkeleton_UT, stopOffer_success )
{
   EXPECT_CALL( ( *_TConditionSkeleton::m_conditionSkeletonMock ), StopOfferService() ).Times( 1U );

   m_conditionSkeleton->stopOffer();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the updateConditionState() method when the value of the conditionState
///   field could not be updated properly.
///
/// Expected result:
///   Verify that ara::com::Update() is called.

TEST_F( CAraComRbDiagConditionSkeleton_UT, updateConditionState_error )
{
   EXPECT_CALL( ( *m_conditionSkeleton ).m_conditionState, Update( condition::EConditionState::kConditionTrue ) ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kFailed ) ) );

   m_conditionSkeleton->updateConditionState( condition::EConditionState::kConditionTrue );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the updateConditionState() method when the value of the conditionState
///   field is updated properly.
///
/// Expected result:
///   Verify that ara::com::Update() is called.

TEST_F( CAraComRbDiagConditionSkeleton_UT, updateConditionState_success )
{
   EXPECT_CALL( ( *m_conditionSkeleton ).m_conditionState, Update( condition::EConditionState::kConditionFalse ) ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_conditionSkeleton->updateConditionState( condition::EConditionState::kConditionFalse );
}
