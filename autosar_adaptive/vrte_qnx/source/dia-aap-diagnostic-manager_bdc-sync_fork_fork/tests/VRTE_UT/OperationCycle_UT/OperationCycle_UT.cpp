//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#define private     public
#define protected   public

using ::testing::_;
using ::testing::Return;
using ::testing::ByMove;
using ::testing::DoAll;

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <ara/diag/internal/OperationCycleImpl.h>
#include <ara/diag/operation_cycle.h>

#include <ara/com/com_error_domain.h>
#include <ara/diag/diag_error_domain.h>

#include "libaradiag_flatcfg_generated.h"
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

bool glb_Called_OperationCycle_UT = false;         // flag for checking if notifier called

using OperationCycleProxy        = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;
using OperationCycleStateKeyType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

std::shared_ptr<OperationCycleProxy> OperationCycleProxy::m_proxyInstance = nullptr;

/*
 * *************************************************************************************************************************
 *                                                     OperationCycle
 * *************************************************************************************************************************
 */

///@verbatim embed:rst:leading-slashes
///.. test_spec:: OperationCycle_UT
///    :id: OperationCycle_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * OperationCycleImpl::OperationCycleImpl( const ara::core::InstanceSpecifier& f_specifier )
///         *Test techniques rationale:*
///           * equivalence classes/boundary testing methods are not applicable in this case because it directly call CAraComProxyFactory::getSingleProxyHandle().
///
///      * OperationCycleImpl::~OperationCycleImpl()
///         *Test techniques rationale:*
///           * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///             it does not have any parameters or any resources to release.
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * OperationCycleImpl::subscribeAtProxyForOperationCycleChanges()
///         * Input: m_notifier[std::function<void()>]
///            * Valid: SetNotifier_success_after_proxy_found
///            * nullptr: subscribeAtProxyForOperationCycleChanges_notifier_not_set
///         * Input: m_proxy.m_state.SetReceiveHandler().HasValue()[bool]
///            * true: SetNotifier_success_after_proxy_found
///            * false: subscribeAtProxyForOperationCycleChanges_SetReceiveHandler_error
///         * Input: m_proxy.m_state.Subscribe().HasValue()[bool]
///            * true: SetNotifier_success_after_proxy_found
///            * false: subscribeAtProxyForOperationCycleChanges_Subscribe_error
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> OperationCycleImpl::SetNotifier( std::function<void()> notifier )
///         * Input: notifier[std::function<void()>]
///            * Valid: SetNotifier_success_after_proxy_found
///            * nullptr: SetNotifier_notifier_argument_null
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> OperationCycleImpl::SetOperationCycle( OperationCycleType operation_cycle )
///         * Input: operation_cycle[OperationCycleType]
///            * kOperationCycleStart: RestartOperationCycle_success
///            * [kOperationCycleEnd, 0x02..0xFF]
///               * kOperationCycleEnd: SetOperationCycle_end
///               * 0x02: SetOperationCycle_operation_cycle_argument_invalid
///         * Input: status[ara::core::future_status]
///            * kReady: RestartOperationCycle_success
///            * kTimeout: RestartOperationCycle_State_Set_future_not_ready
///         * Input: result.HasValue()[bool]
///            * true: RestartOperationCycle_success
///            * false: RestartOperationCycle_State_Set_returns_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * OperationCycleImpl::OperationCycleStatusNotifierCallback()
///         * Input: m_notifier[std::function<void()>]
///            * Valid: OperationCycleStatusNotifierCallback_start_success
///            * nullptr: OperationCycleStatusNotifierCallback_notifier_null
///         * Input: samplePtr[ara::com::SamplePtr<OperationCycleStateKeyType>]
///            * OperationCycleStateKeyType::kStart: OperationCycleStatusNotifierCallback_start_success
///            * [OperationCycleStateKeyType::kEnd, 0x02..0xFF]
///               * kEnd: OperationCycleStatusNotifierCallback_end
///               * 0x02: OperationCycleStatusNotifierCallback_receive_invalid_value
///         * Input: result.HasValue()[bool]
///            * true: OperationCycleStatusNotifierCallback_start_success
///            * false: OperationCycleStatusNotifierCallback_end
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

class OperationCycle_UT
   : public ::testing::Test
{
public:
   virtual ~OperationCycle_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      // set flags for success case
      glb_Called_OperationCycle_UT = false;

      OperationCycleProxy::HandleType handle( ara::com::InstanceIdentifier( "1" ) );

      EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( ::testing::ByMove( std::move( handle ) ) ) );

      // Create operation cycle instance
      m_OpCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( "operationCycleMockInstance" ) );
   }

   virtual void TearDown()
   {
      // reset all the UT flags to default value
      glb_Called_OperationCycle_UT = false;

      LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
   }

   std::unique_ptr<ara::diag::OperationCycle>                         m_OpCycle;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;
};

// function called when OperationCycle changed (check if OperationCycle start)
void OnOperationCycleChangeForStart()
{
   glb_Called_OperationCycle_UT = true;
}

// function called when OperationCycle changed (check if OperationCycle end)
void OnOperationCycleChangeForEnd()
{
   glb_Called_OperationCycle_UT = true;
}

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock> LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = nullptr;

/// Verify that failed to set notifier when notifier is nullptr
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, subscribeAtProxyForOperationCycleChanges_notifier_not_set )
{
   // notifier is not set
   m_OpCycle->impl->subscribeAtProxyForOperationCycleChanges();
}

/// Verify that failed to set notifier when SetReceiveHandler() failed
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, subscribeAtProxyForOperationCycleChanges_SetReceiveHandler_error )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );
   m_OpCycle->impl->subscribeAtProxyForOperationCycleChanges();
}

/// Verify that failed to set notifier when Subscribe() failed
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, subscribeAtProxyForOperationCycleChanges_Subscribe_error )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Subscribe( _ ) ).Times( 1 ).WillOnce( Return( result ) );
   m_OpCycle->impl->subscribeAtProxyForOperationCycleChanges();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_success_after_proxy_found
///     :id: TS_UT_OperationCycle_UT_SetNotifier_success_after_proxy_found
///     :status: accepted
///     :tests: SWS_DM_00755, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of SetNotifier() API functionality in case of proxy found.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return future without any error
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, SetNotifier_success_after_proxy_found )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Subscribe( _ ) ).Times( 1 );
   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_proxy_not_found
///     :id: TS_UT_OperationCycle_UT_SetNotifier_proxy_not_found
///     :status: accepted
///     :tests: SWS_DM_00755, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of SetNotifier() API functionality in case of proxy not found.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return future with no error
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, SetNotifier_proxy_not_found )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
   EXPECT_NE( nullptr, m_OpCycle->impl->m_notifier );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_notifier_argument_null
///     :id: TS_UT_OperationCycle_UT_SetNotifier_notifier_argument_null
///     :status: accepted
///     :tests: SWS_DM_00755, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of SetNotifier() API functionality in case of notifier is nullptr.
///
///     Test Steps
///     ----------
///
///     1. Validate that APIs return future without any error
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, SetNotifier_notifier_argument_null )
{
   std::function<void()> notifier = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Unsubscribe() ).Times( 1 );
   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

/// Verify that SetOperationCycle() API returns kInvalidArgument error when operation cycle set to ara::diag::internal::OperationCycleType::kOperationCycleEnd.
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, SetOperationCycle_end )
{
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Set( _ ) ).Times( 0 );

   auto result = m_OpCycle->impl->SetOperationCycle( ara::diag::internal::OperationCycleType::kOperationCycleEnd );

   // kOperationCycleEnd does not support.
   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// Verify that SetOperationCycle() API returns kInvalidArgument error when operation cycle is invalid value
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, SetOperationCycle_operation_cycle_argument_invalid )
{
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Set( _ ) ).Times( 0 );

   auto result = m_OpCycle->impl->SetOperationCycle( static_cast<ara::diag::internal::OperationCycleType>( 0x02 ) ); // out of OperationCycleType range

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kInvalidArgument ) );
}


/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_State_Set_future_not_ready
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_State_Set_future_not_ready
///     :status: accepted
///     :tests: SWS_DM_01102, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of RestartOperationCycle() API functionality in case of State promise from SetOperationCycle() times out before setting a value.
///
///     Test Steps
///     ----------
///
///     1. Validate API return future with any ara::diag::DiagErrc::kBusy error
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, RestartOperationCycle_State_Set_future_not_ready )
{
   // prepare not ready future
   ara::core::Promise<OperationCycleStateKeyType> promise;

   ara::core::Future<OperationCycleStateKeyType> future( promise.get_future() ); //return future with promise not set

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kBusy ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_State_Set_returns_error
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_State_Set_returns_error
///     :status: accepted
///     :tests: SWS_DM_01102, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of RestartOperationCycle() API functionality in case of State promise from SetOperationCycle() returns error.
///
///     Test Steps
///     ----------
///
///     1. Validate API return future with any ara::diag::DiagErrc::kGenericError
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, RestartOperationCycle_State_Set_returns_error )
{
   // prepare invalid future
   ara::core::Promise<OperationCycleStateKeyType> promise;

   promise.SetError( ara::core::future_errc::broken_promise );
   ara::core::Future<OperationCycleStateKeyType> future( promise.get_future() );

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_success
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_success
///     :status: accepted
///     :tests: SWS_DM_01102, [[tr_link_pubif_testspec()]]
///     :tags: test_interface, test_req_based, test_equi_class
///
///     Validation of RestartOperationCycle() API sets state to ara::diag::internal::OperationCycleType::kOperationCycleStart.
///
///     Test Steps
///     ----------
///
///     1. Validate API return future without any error
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( OperationCycle_UT, RestartOperationCycle_success )
{
   // prepare valid future (value kStart)
   OperationCycleStateKeyType                     state = { OperationCycleStateKeyType::kStart };
   ara::core::Promise<OperationCycleStateKeyType> promise;

   promise.set_value( state );
   ara::core::Future<OperationCycleStateKeyType> future( promise.get_future() );

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.HasValue() );
}

/// Verify that notifier is not called when GetNewSamples() returns error
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_GetNewSamples_error )
{
   std::function<void()> notifier         = OnOperationCycleChangeForStart;
   std::function<void()> notifierCallBack = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( DoAll( ::testing::SaveArg<0>( &notifierCallBack ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Subscribe( _ ) ).Times( 1 );
   auto resultSetNotifier = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( resultSetNotifier.HasValue() );

   auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // CALL OperationCycleStatusNotifierCallback
   ASSERT_NE( notifierCallBack, nullptr );
   notifierCallBack();
}

/// Verify that notifier is called
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_start_success )
{
   std::function<void()> notifier         = OnOperationCycleChangeForStart;
   std::function<void()> notifierCallBack = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( DoAll( ::testing::SaveArg<0>( &notifierCallBack ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, Subscribe( _ ) ).Times( 1 );
   auto resultSetNotifier = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( resultSetNotifier.HasValue() );

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   ASSERT_NE( notifierCallBack, nullptr );
   notifierCallBack();

   auto sample = std::make_unique<const OperationCycleStateKeyType>( OperationCycleStateKeyType{ OperationCycleStateKeyType::kStart } );

   lambda( std::move( sample ) );

   EXPECT_TRUE( glb_Called_OperationCycle_UT );
}

/// Verify that notifier is not called when GetNewSamples() gets kEnd
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_end )
{
   std::function<void()> notifier = OnOperationCycleChangeForEnd;

   m_OpCycle->impl->m_notifier = notifier;

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();
   auto sample = std::make_unique<const OperationCycleStateKeyType>( OperationCycleStateKeyType::kEnd );

   lambda( move( sample ) );

   // Does not call callback when kEnd.
   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}

/// Verify that notifier is not called when GetNewSamples() gets invalid value
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_receive_invalid_value )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();
   auto sample = std::make_unique<const OperationCycleStateKeyType>( static_cast<OperationCycleStateKeyType>( 0x02 ) );

   lambda( move( sample ) );

   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}

/// Verify that notifier is not called when notifier is not set
///
/// Test Methods:
/// test_equi_class
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_notifier_null )
{
   m_OpCycle->impl->m_notifier = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy.m_state, GetNewSamplesMock( _, _ ) )
   .Times( 0 );
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();

   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}
