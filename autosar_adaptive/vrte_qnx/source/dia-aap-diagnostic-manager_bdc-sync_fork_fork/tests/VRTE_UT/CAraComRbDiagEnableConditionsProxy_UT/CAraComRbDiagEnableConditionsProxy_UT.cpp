//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_proxy.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagEnableConditionsProxy.h>
#undef private
#include "ara/core/promise.h"
#include "ara/diag/diag_error_domain.h"

using ::testing::ByMove;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Return;
using ::testing::Test;

using namespace bosch::vrte::dia::rb_diag_eventmanagement::ara_com;

std::shared_ptr<CRbDiagConditionProxy> CRbDiagConditionProxy::m_conditionProxyInstance = nullptr;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CAraComRbDiagEnableConditionsProxy_UT
///    :id: CAraComRbDiagEnableConditionsProxy_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CAraComRbDiagEnableConditionsProxy::CAraComRbDiagEnableConditionsProxy( CRbDiagConditionProxy::HandleType const& f_handle, EnableConditionStateChangedCallback f_callback )
///         * Input: f_handle[CRbDiagConditionProxy::HandleType&]
///            * Any: onEnableConditionStateUpdate_stateChangedCallback_notNull
///         * Input: f_callback[EnableConditionStateChangedCallback]
///            * Any: onEnableConditionStateUpdate_stateChangedCallback_notNull
///         * Input: m_conditionProxy.m_conditionState.SetReceiveHandler().HasValue()[bool]
///            * false: constructor_SetReceiveHandler_Error
///            * true: onEnableConditionStateUpdate_stateChangedCallback_notNull
///         * Input: m_conditionProxy.m_conditionState.Subscribe().HasValue()[bool]
///            * false: constructor_Subscribe_Error
///            * true: onEnableConditionStateUpdate_stateChangedCallback_notNull
///   
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///   
///      * CAraComRbDiagEnableConditionsProxy::~CAraComRbDiagEnableConditionsProxy( )
///         * Input: result.HasValue()[bool]
///            * false: constructor_SetReceiveHandler_Error
///            * true: onEnableConditionStateUpdate_stateChangedCallback_notNull
///   
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///   
///      * EEnableConditionState CAraComRbDiagEnableConditionsProxy::getEnableConditionState()
///         * Input: futureStatus[ara::core::future_status]
///            * kReady: getEnableConditionState_success
///            * kTimeOut: getEnableConditionState_futureStatus_timeout
///         * Input: conditionStateAraComResult.HasValue()[bool]
///            * false: getEnableConditionState_noValue_in_araComResult
///            * true: getEnableConditionState_success
///   
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///   
///      * CAraComRbDiagEnableConditionsProxy::onEnableConditionStateUpdate()
///         * Input: m_stateChangedCallback[std::function<void ( std::string const&, EEnableConditionState )>]
///            * nullptr:  onEnableConditionStateUpdate_stateChangedCallback_nullptr 
///            * validPtr: onEnableConditionStateUpdate_stateChangedCallback_notNull
///         * Input: result.HasValue()[bool]
///            * false: onEnableConditionStateUpdate_GetNewSamples_error
///            * true: onEnableConditionStateUpdate_stateChangedCallback_notNull
///   
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///@endverbatim

class CAraComRbDiagEnableConditionsProxy_UT
   : public ::testing::Test
{
public:
   using EnableConditionStateChangedCallback = std::function<void ( std::string const&, EEnableConditionState )>;

   ~CAraComRbDiagEnableConditionsProxy_UT() override = default;

protected:
   virtual void SetUp()
   {
      ara::com::InstanceIdentifier        instanceIdentifier { "1" };
      CRbDiagConditionProxy::HandleType   handleType { instanceIdentifier };
      EnableConditionStateChangedCallback stateChangedCallback { [this](std::string const&, EEnableConditionState )
                                                                 {
                                                                    m_stateChangedCallbackFlag = true;
                                                                 } };

      CRbDiagConditionProxy::m_conditionProxyInstance = std::make_shared<CRbDiagConditionProxy>();
      ASSERT_NE( CRbDiagConditionProxy::m_conditionProxyInstance, nullptr );

      EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, SetReceiveHandler( _ ) ).WillOnce( DoAll( ::testing::SaveArg<0>( &m_enableConditionsStateUpdateCallback ), Return( ara::core::Result<void>::FromValue() ) ) );
      EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, Subscribe( _ ) ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

      m_EnableConditionsProxy_up = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy>( handleType, stateChangedCallback );
   }

   virtual void TearDown()
   {
      EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, Unsubscribe() ).Times( 1 );
      EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, UnsetReceiveHandler() ).Times( 1 );

      m_EnableConditionsProxy_up.reset();
   }

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy> m_EnableConditionsProxy_up { nullptr };
   std::function<void()>                                                                                   m_enableConditionsStateUpdateCallback;
   bool                                                                                                    m_stateChangedCallbackFlag { false };
};

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the constructor when there is an error calling Subscribe
///
/// Expected result:
///   Validate that Subscribe (error) is called.
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, constructor_Subscribe_Error )
{
   CRbDiagConditionProxy::HandleType   handle { ara::com::InstanceIdentifier( "1" ) };
   EnableConditionStateChangedCallback stateChangedCallback;
   ara::core::Result<void>             result { ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) };

   EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, Subscribe( _ ) ).WillOnce( Return( result ) );

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy> enableConditionsProxy_up { std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy>( handle, stateChangedCallback ) };

   EXPECT_CALL( enableConditionsProxy_up->m_conditionProxy.m_conditionState, Unsubscribe() ).Times( 1 );
   EXPECT_CALL( enableConditionsProxy_up->m_conditionProxy.m_conditionState, UnsetReceiveHandler() ).Times( 1 );

   enableConditionsProxy_up.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of the constructor when there is an error calling SetReceiveHandler
///
/// Expected result:
///   Validate that Subscribe is not called anymore.
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, constructor_SetReceiveHandler_Error )
{
   CRbDiagConditionProxy::HandleType   handle { ara::com::InstanceIdentifier( "1" ) };
   EnableConditionStateChangedCallback stateChangedCallback;
   ara::core::Result<void>             result { ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) };

   EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, SetReceiveHandler( _ ) ).WillOnce( Return( result ) );
   EXPECT_CALL( ( *CRbDiagConditionProxy::m_conditionProxyInstance ).m_conditionState, Subscribe( _ ) ).Times( 0 );

   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy> enableConditionsProxy_up { std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy>( handle, stateChangedCallback ) };

   EXPECT_CALL( enableConditionsProxy_up->m_conditionProxy.m_conditionState, Unsubscribe() ).Times( 1 );
   EXPECT_CALL( enableConditionsProxy_up->m_conditionProxy.m_conditionState, UnsetReceiveHandler() ).WillOnce( Return( result ) );

   enableConditionsProxy_up.reset();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test the functionality of onEnableCondition when there is an error calling GetNewSamplesMock
///
/// Expected result:
///   Verify that call to GetNewSamples() (error) is invoked
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, onEnableConditionStateUpdate_GetNewSamples_error )
{
   ara::core::Result<size_t> res { ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError ) };

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( res ) );

   m_enableConditionsStateUpdateCallback();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///   Test onEnableConditionStateUpdate when m_stateChangedCallback is null
///
/// Expected result:
///   m_stateChangedCallback is not called
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, onEnableConditionStateUpdate_stateChangedCallback_nullptr )
{
   ara::core::Result<size_t>                                              res { 0U };
   std::function<void (ara::com::SamplePtr<const EEnableConditionState>)> getSampleCallback;

   m_EnableConditionsProxy_up->m_stateChangedCallback = nullptr;

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getSampleCallback ), ::Return( res ) ) );

   m_enableConditionsStateUpdateCallback();

   ASSERT_NE( nullptr, getSampleCallback );
   std::unique_ptr<EEnableConditionState> conditionState { std::make_unique<EEnableConditionState>() };

   *conditionState = EEnableConditionState::kConditionFalse;

   getSampleCallback( std::move( conditionState ) );

   EXPECT_FALSE( m_stateChangedCallbackFlag );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test onEnableConditionStateUpdate when m_stateChangedCallback is not null
///
/// Expected result:
///    m_stateChangedCallback is called
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, onEnableConditionStateUpdate_stateChangedCallback_notNull )
{
   ara::core::Result<size_t>                                              res { 0U };
   std::function<void (ara::com::SamplePtr<const EEnableConditionState>)> getSampleCallback;
   EnableConditionStateChangedCallback                                    stateChangedCallback { [this](std::string const&, EEnableConditionState )
                                                                                                 {
                                                                                                    m_stateChangedCallbackFlag = true;
                                                                                                 } };

   m_EnableConditionsProxy_up->m_stateChangedCallback = stateChangedCallback;

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( ::testing::DoAll( ::testing::SaveArg<0>( &getSampleCallback ), ::Return( res ) ) );

   m_enableConditionsStateUpdateCallback();

   ASSERT_NE( nullptr, getSampleCallback );
   std::unique_ptr<EEnableConditionState> conditionState { std::make_unique<EEnableConditionState>() };

   *conditionState = EEnableConditionState::kConditionFalse;

   getSampleCallback( std::move( conditionState ) );

   EXPECT_TRUE( m_stateChangedCallbackFlag );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test getEnableConditionState when the field value is successfully obtained
///
/// Expected result:
///    EEnableConditionState::kConditionFalse
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, getEnableConditionState_success )
{
   EEnableConditionState                     state { EEnableConditionState::kConditionFalse };
   ara::core::Promise<EEnableConditionState> promise;

   promise.set_value( state );

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, Get() ).Times( 1 ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   EEnableConditionState result { m_EnableConditionsProxy_up->getEnableConditionState() };

   ASSERT_EQ( EEnableConditionState::kConditionFalse, result );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test getEnableConditionState when the condition state field has no value
///
/// Expected result:
///    EEnableConditionState::kConditionTrue
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, getEnableConditionState_noValue_in_araComResult )
{
   ara::core::Promise<EEnableConditionState> promise;

   promise.SetError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, Get() ).Times( 1 ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   EEnableConditionState result { m_EnableConditionsProxy_up->getEnableConditionState() };

   ASSERT_EQ( EEnableConditionState::kConditionTrue, result );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test getEnableConditionState when the ara::com future is not ready
///
/// Expected result:
///    EEnableConditionState::kConditionTrue
///
/// Test Methods:
/// test_equi_class

TEST_F( CAraComRbDiagEnableConditionsProxy_UT, getEnableConditionState_futureStatus_timeout )
{
   ara::core::Promise<EEnableConditionState> promise;

   EXPECT_CALL( m_EnableConditionsProxy_up->m_conditionProxy.m_conditionState, Get() ).Times( 1 ).WillOnce( Return( ByMove( promise.get_future() ) ) );

   EEnableConditionState result { m_EnableConditionsProxy_up->getEnableConditionState() };

   ASSERT_EQ( EEnableConditionState::kConditionTrue, result );
}
