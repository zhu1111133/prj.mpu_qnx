/**
 * \file       OperationCycle_UT.cpp
 *
 * \brief      Contains unit tests for class ara::diag::OperationCycle
 *
 * \details   Component Testing for ara::diag::OperationCycle Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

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
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

bool glb_EmptyProcessId_OperationCycle_UT = false; // switch if process identifier valid or not
bool glb_Called_OperationCycle_UT         = false; // flag for checking if notifier called

using StringHasher               = bosch::vrte::dia::rb_diag_common::StringHasher;
using OperationCycleProxy        = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;
using OperationCycleStateKeyType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;
using FlatCfgFactoryMock         = bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock;

std::shared_ptr<OperationCycleProxy> OperationCycleProxy::m_proxyInstance = nullptr;

/*
 * *************************************************************************************************************************
 *                                                     OperationCycle
 * *************************************************************************************************************************
 */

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
      glb_Called_OperationCycle_UT                 = false;
      ara::com::SimpleProxy::glb_InvalidInstanceId = false;
      glb_EmptyProcessId_OperationCycle_UT         = false;

      LIBARADIAGFlatBuffer::DiagnosticOperationCycle               oc;
      std::vector<LIBARADIAGFlatBuffer::DiagnosticOperationCycle*> ocVec;

      LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock>();
      ocVec.push_back( &oc );
      auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

      flatBufferPtr->DiagnosticOperationCycleVec_ptr = &ocVec;
      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &operationCycleInstanceSpecifier ) );
      LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

      EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleName() ).Times( 2 ).WillRepeatedly( Return( &operationCycleName ) );
      OperationCycleProxy::HandleType                     handle( ara::com::InstanceIdentifier( "1" ) );
      ara::core::Promise<OperationCycleProxy::HandleType> handlePromise;

      handlePromise.set_value( handle );

      EXPECT_CALL( m_proxyFactoryMock, getProxyHandleAsync( _ ) ).WillOnce( Return( ::testing::ByMove( std::move( handlePromise.get_future() ) ) ) );

      // Create operation cycle instance
      m_OpCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( operationCycleInstanceSpecifier.str() ) );
   }

   virtual void TearDown()
   {
      // reset all the UT flags to default value
      glb_Called_OperationCycle_UT                 = false;
      ara::com::SimpleProxy::glb_InvalidInstanceId = false;
      glb_EmptyProcessId_OperationCycle_UT         = false;

      LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
   }

   std::unique_ptr<ara::diag::OperationCycle>                                  m_OpCycle;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;
   FlatCfgFactoryMock                                                          m_flatCfgFactoryMock;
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

// Failed to initialize proxy, flatBufferPtr null
TEST( OperationCycle_initOperationCycleProxy, flatBufferPtr_nullptr_failedToInitialize )
{
   FlatCfgFactoryMock flatCfgFactoryMock;
   auto               opCycleImpl = std::make_unique<ara::diag::internal::OperationCycleImpl>( ara::core::InstanceSpecifier( "operationCycleMockInstance" ), nullptr );

   EXPECT_EQ( opCycleImpl->m_proxy, nullptr );
}

// Configuration mismatch
TEST( OperationCycle_initOperationCycleProxy, initOperationCycleProxy_configMismatch )
{
   FlatCfgFactoryMock flatCfgFactoryMock;

   // set flags for success case
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle               oc;
   std::vector<LIBARADIAGFlatBuffer::DiagnosticOperationCycle*> ocVec;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock>();
   ocVec.push_back( &oc );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticOperationCycleVec_ptr = &ocVec;
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &operationCycleInstanceSpecifier ) );

   auto opCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( "operationCycleMockInstance1" ) );

   EXPECT_EQ( opCycle->impl->m_proxy, nullptr );

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
}

// Proxy not initialized
TEST( OperationCycle_initOperationCycleProxy, initOperationCycleProxy_proxyNotInit )
{
   FlatCfgFactoryMock flatCfgFactoryMock;

   // set flags for success case
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = true;
   glb_EmptyProcessId_OperationCycle_UT         = false;

   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock proxyFactoryMock;
   ara::core::Promise<OperationCycleProxy::HandleType>                         handlePromise;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle               oc;
   std::vector<LIBARADIAGFlatBuffer::DiagnosticOperationCycle*> ocVec;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock>();
   ocVec.push_back( &oc );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticOperationCycleVec_ptr = &ocVec;
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &operationCycleInstanceSpecifier ) );
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleName() ).Times( 2 ).WillRepeatedly( Return( &operationCycleName ) );

   // setup OperationCycle proxy not found case
   EXPECT_CALL( proxyFactoryMock, getProxyHandleAsync( _ ) ).WillOnce( Return( ::testing::ByMove( std::move( handlePromise.get_future() ) ) ) ); /// This future is never ready

   auto opCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( operationCycleInstanceSpecifier.str() ) );

   EXPECT_EQ( opCycle->impl->m_proxy, nullptr );

   // Clean-up
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;
   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
}

//  initOperationCycleProxy failure, operationCycles() returns nullptr
TEST( OperationCycle_initOperationCycleProxy, initOperationCycleProxy_operationCycles_nullptr )
{
   FlatCfgFactoryMock flatCfgFactoryMock;

   // set flags for success case
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;

   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticOperationCycleVec_ptr = nullptr;
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleName( "operationCycleName" );

   // create OperationCycle instance
   auto opCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( operationCycleInstanceSpecifier.str() ) );

   EXPECT_EQ( opCycle->impl->m_proxy, nullptr );

   // Clean-up
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;
}

// initOperationCycleProxy failure, operationCycleInstanceSpecifier() returns nullptr
TEST( OperationCycle_initOperationCycleProxy, initOperationCycleProxy_operationCycleInstanceSpecifier_nullptr )
{
   FlatCfgFactoryMock flatCfgFactoryMock;

   // set flags for success case
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle               oc;
   std::vector<LIBARADIAGFlatBuffer::DiagnosticOperationCycle*> ocVec;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock>();
   ocVec.push_back( &oc );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticOperationCycleVec_ptr = &ocVec;
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleInstanceSpecifier() ).WillOnce( Return( nullptr ) );

   // setup OperationCycle proxy found successfully case
   auto opCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( operationCycleInstanceSpecifier.str() ) );

   EXPECT_EQ( opCycle->impl->m_proxy, nullptr );

   // Clean-up
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;
   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
}

// initOperationCycleProxy failure, operationCycleName() returns nullptr
TEST( OperationCycle_initOperationCycleProxy, initOperationCycleProxy_operationCycleName_nullptr )
{
   FlatCfgFactoryMock flatCfgFactoryMock;

   // set flags for success case
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle               oc;
   std::vector<LIBARADIAGFlatBuffer::DiagnosticOperationCycle*> ocVec;

   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticOperationCycleMock>();
   ocVec.push_back( &oc );
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   flatBufferPtr->DiagnosticOperationCycleVec_ptr = &ocVec;
   LIBARADIAGFlatBuffer::flatbuffer::String operationCycleInstanceSpecifier( "operationCycleMockInstance" );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &operationCycleInstanceSpecifier ) );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock, operationCycleName() ).WillOnce( Return( nullptr ) );

   // setup OperationCycle proxy found successfully case
   auto opCycle = std::make_unique<ara::diag::OperationCycle>( ara::core::InstanceSpecifier( operationCycleInstanceSpecifier.str() ) );

   EXPECT_EQ( opCycle->impl->m_proxy, nullptr );

   // Clean-up
   glb_Called_OperationCycle_UT                 = false;
   ara::com::SimpleProxy::glb_InvalidInstanceId = false;
   glb_EmptyProcessId_OperationCycle_UT         = false;
   LIBARADIAGFlatBuffer::DiagnosticOperationCycle::m_DiagnosticOperationCycleMock.reset();
}

TEST_F( OperationCycle_UT, subscribeAtProxyForOperationCycleChanges_SetReceiveHandler_error )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( Return( result ) );
   m_OpCycle->impl->subscribeAtProxyForOperationCycleChanges();
}

TEST_F( OperationCycle_UT, subscribeAtProxyForOperationCycleChanges_Subscribe_error )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Subscribe( _ ) ).Times( 1 ).WillOnce( Return( result ) );
   m_OpCycle->impl->subscribeAtProxyForOperationCycleChanges();
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_success_after_proxy_found
///     :id: TS_UT_OperationCycle_UT_SetNotifier_success_after_proxy_found
///     :status: accepted
///     :tests: SWS_DM_00755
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

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Subscribe( _ ) ).Times( 1 );
   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_proxy_not_found
///     :id: TS_UT_OperationCycle_UT_SetNotifier_proxy_not_found
///     :status: accepted
///     :tests: SWS_DM_00755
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

   m_OpCycle->impl->m_proxy = nullptr;
   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
   EXPECT_NE( nullptr, m_OpCycle->impl->m_notifier );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::SetNotifier_notifier_argument_null
///     :id: TS_UT_OperationCycle_UT_SetNotifier_notifier_argument_null
///     :status: accepted
///     :tests: SWS_DM_00755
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

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Unsubscribe() ).Times( 1 );
   auto result = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( result.HasValue() );
}

///<dt>Description</dt><dd>Validation of SetOperationCycle() API functionality when operation cycle set to ara::diag::internal::OperationCycleType::kOperationCycleEnd. </dd>
///<dt>Expected result</dt><dd>Validate API return future with any ara::diag::DiagErrc::kInvalidArgument error.</dd>
TEST_F( OperationCycle_UT, SetOperationCycle_end )
{
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Set( _ ) ).Times( 0 );

   auto result = m_OpCycle->impl->SetOperationCycle( ara::diag::internal::OperationCycleType::kOperationCycleEnd );

   // kOperationCycleEnd does not support.
   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kInvalidArgument ) );
}

///<dt>Description</dt><dd>Validation of SetOperationCycle() API functionality in case of invalid argument. </dd>
///<dt>Expected result</dt><dd>Validate API return future with any ara::diag::DiagErrc::kInvalidArgument error.</dd>
TEST_F( OperationCycle_UT, SetOperationCycle_operation_cycle_argument_invalid )
{
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Set( _ ) ).Times( 0 );

   auto result = m_OpCycle->impl->SetOperationCycle( static_cast<ara::diag::internal::OperationCycleType>( 0x02 ) ); // out of OperationCycleType range

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kInvalidArgument ) );
}

// SetOperationCycle Proxy not found
TEST_F( OperationCycle_UT, SetOperationCycle_proxy_invalid )
{
   m_OpCycle->impl->m_proxy = nullptr;

   auto result = m_OpCycle->impl->SetOperationCycle( static_cast<ara::diag::internal::OperationCycleType>( ara::diag::internal::OperationCycleType::kOperationCycleStart ) );

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_State_Set_future_not_ready
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_State_Set_future_not_ready
///     :status: accepted
///     :tests: SWS_DM_01102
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

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kBusy ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_State_Set_returns_error
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_State_Set_returns_error
///     :status: accepted
///     :tests: SWS_DM_01102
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

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OperationCycle_UT::RestartOperationCycle_success
///     :id: TS_UT_OperationCycle_UT_RestartOperationCycle_success
///     :status: accepted
///     :tests: SWS_DM_01102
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

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Set( _ ) ).Times( 1 ).WillOnce( Return( ByMove( std::move( future ) ) ) );

   auto result = m_OpCycle->RestartOperationCycle();

   EXPECT_TRUE( result.HasValue() );
}

// OperationCycleStatusNotifierCallback
TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_GetNewSamples_error )
{
   std::function<void()> notifier         = OnOperationCycleChangeForStart;
   std::function<void()> notifierCallBack = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( DoAll( ::testing::SaveArg<0>( &notifierCallBack ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Subscribe( _ ) ).Times( 1 );
   auto resultSetNotifier = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( resultSetNotifier.HasValue() );

   auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, GetNewSamplesMock( _, _ ) ).Times( 1 ).WillOnce( Return( result ) );

   // CALL OperationCycleStatusNotifierCallback
   ASSERT_NE( notifierCallBack, nullptr );
   notifierCallBack();
}

TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_start_success )
{
   std::function<void()> notifier         = OnOperationCycleChangeForStart;
   std::function<void()> notifierCallBack = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, SetReceiveHandler( _ ) ).Times( 1 ).WillOnce( DoAll( ::testing::SaveArg<0>( &notifierCallBack ), Return( ara::core::Result<void>::FromValue() ) ) );
   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, Subscribe( _ ) ).Times( 1 );
   auto resultSetNotifier = m_OpCycle->SetNotifier( notifier );

   EXPECT_TRUE( resultSetNotifier.HasValue() );

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   ASSERT_NE( notifierCallBack, nullptr );
   notifierCallBack();

   auto sample = std::make_unique<const OperationCycleStateKeyType>( OperationCycleStateKeyType{ OperationCycleStateKeyType::kStart } );

   lambda( std::move( sample ) );

   EXPECT_TRUE( glb_Called_OperationCycle_UT );
}

TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_end )
{
   std::function<void()> notifier = OnOperationCycleChangeForEnd;

   m_OpCycle->impl->m_notifier = notifier;

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();
   auto sample = std::make_unique<const OperationCycleStateKeyType>( OperationCycleStateKeyType::kEnd );

   lambda( move( sample ) );

   // Does not call callback when kEnd.
   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}

TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_receive_invalid_value )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;

   std::function<void ( ara::com::SamplePtr<OperationCycleStateKeyType> )> lambda;
   auto                                                                    result = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( testing::SaveArg<0>( &lambda ), Return( result ) ) );

   // CALL OperationCycleStatusNotifierCallback
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();
   auto sample = std::make_unique<const OperationCycleStateKeyType>( static_cast<OperationCycleStateKeyType>( 0x02 ) );

   lambda( move( sample ) );

   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}

TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_invalid_proxy )
{
   std::function<void()> notifier = OnOperationCycleChangeForStart;

   m_OpCycle->impl->m_notifier = notifier;

   m_OpCycle->impl->m_proxy = nullptr;

   m_OpCycle->impl->OperationCycleStatusNotifierCallback();
   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}

TEST_F( OperationCycle_UT, OperationCycleStatusNotifierCallback_notifier_null )
{
   m_OpCycle->impl->m_notifier = nullptr;

   EXPECT_CALL( m_OpCycle->impl->m_proxy->m_state, GetNewSamplesMock( _, _ ) )
   .Times( 0 );
   m_OpCycle->impl->OperationCycleStatusNotifierCallback();

   EXPECT_FALSE( glb_Called_OperationCycle_UT );
}
