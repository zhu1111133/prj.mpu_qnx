//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h>
#undef private
#include <ara/com/com_error_domain.h>

using namespace bosch::vrte::dia::rb_diag_eventmanagement::ara_com;

using _TConditionSkeleton     = condition::skeleton::CRbDiagConditionSkeleton;
using _TConditionSkeletonMock = condition::skeleton::CRbDiagConditionSkeletonMock;

std::shared_ptr<_TConditionSkeletonMock> _TConditionSkeleton::m_conditionSkeletonMock = nullptr;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CAraComRbDiagConditionSkeleton_UT
///    :id: CAraComRbDiagConditionSkeleton_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CAraComRbDiagConditionSkeleton::CAraComRbDiagConditionSkeleton( const ara::core::InstanceSpecifier& f_specifier, ara::core::String f_process_identifier )
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied for the constructor but, to avoid redundancy, they were not specified since
///              they are already covered by the tests for offer/updateConditionState.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CAraComRbDiagConditionSkeleton::~CAraComRbDiagConditionSkeleton()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CAraComRbDiagConditionSkeleton::offer()
///         * Input: result.HasValue()[bool]
///            * false: offer_error
///            * true: offer_success
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CAraComRbDiagConditionSkeleton::stopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied.
///
///      * CAraComRbDiagConditionSkeleton::updateConditionState( EConditionState f_newState )
///         * Input: f_newState[EConditionState]
///            * 0: updateConditionState_success
///            * 1: updateConditionState_success
///         * Input: result.HasValue()[bool]
///            * false: updateConditionState_error
///               * Input: result.CheckError(kServiceNotOffered)[bool]
///                  * false: updateConditionState_error
///                  * true: updateConditionState_error_kServiceNotOffered
///            * true: updateConditionState_success
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///@endverbatim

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
///
/// Test Methods:
/// test_equi_class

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
///
/// Test Methods:
/// test_equi_class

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
///   field could not be updated properly as service not yet offered.
///
/// Expected result:
///   Verify that ara::com::Update() is called.
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagConditionSkeleton_UT, updateConditionState_error_kServiceNotOffered )
{
   EXPECT_CALL( ( *m_conditionSkeleton ).m_conditionState, Update( condition::EConditionState::kConditionTrue ) ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>::FromError( ara::com::ComErrc::kServiceNotOffered ) ) );

   m_conditionSkeleton->updateConditionState( condition::EConditionState::kConditionTrue );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the updateConditionState() method when the value of the conditionState
///   field could not be updated properly.
///
/// Expected result:
///   Verify that ara::com::Update() is called.
///
/// Test Methods:
/// test_equi_class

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
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagConditionSkeleton_UT, updateConditionState_success )
{
   EXPECT_CALL( ( *m_conditionSkeleton ).m_conditionState, Update( condition::EConditionState::kConditionFalse ) ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_conditionSkeleton->updateConditionState( condition::EConditionState::kConditionFalse );

   EXPECT_CALL( ( *m_conditionSkeleton ).m_conditionState, Update( condition::EConditionState::kConditionTrue ) ).Times( 1U ).WillOnce( ::testing::Return( ara::core::Result<void>() ) );

   m_conditionSkeleton->updateConditionState( condition::EConditionState::kConditionTrue );
}
