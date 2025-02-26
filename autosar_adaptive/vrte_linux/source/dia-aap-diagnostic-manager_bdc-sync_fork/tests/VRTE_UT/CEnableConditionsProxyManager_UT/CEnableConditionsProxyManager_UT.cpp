//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Return;
using ::testing::Test;

#define private     public
#define protected   public
#include <bosch/vrte/dia/rb_diag_eventmanagement/CEnableConditionsProxyManager.h>
#undef protected
#undef private
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h"
#include <memory>
#include <mutex>
#include <ara/core/optional.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <map>

#include <SimpleProxyMock.h>

using _TConditionProxy                    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::proxy::CRbDiagConditionProxy;
using _TConditionState                    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;
using _TAraComConditionProxy              = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy;
using EnableConditionStateChangedCallback = std::function<void ( std::string const&, _TConditionState )>;

std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitorMock> LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = nullptr;
std::vector<ara::com::SimpleProxy::HandleType>               ara::com::SimpleProxy::InstanceIds;
class CEnableConditionsProxyManager_UT
   : public Test
{
public:
   virtual ~CEnableConditionsProxyManager_UT()
   {
   }

protected:

   virtual void SetUp()
   {
      m_monitorPtr = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitor>();
      std::function<void (bool)> stateChangedCallback = [this](bool )
                                                        {
                                                           m_conditionStateChangedCallbackFlag = true;
                                                        };

      m_enableConditionProxyManager = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::CEnableConditionsProxyManager>( m_monitorPtr, stateChangedCallback );
   }

   virtual void TearDown()
   {
      LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock.reset();

      m_monitorPtr.reset();
      m_monitorPtr = nullptr;

      m_enableConditionProxyManager.reset();
      m_enableConditionProxyManager = nullptr;
   }

   std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor const>                            m_monitorPtr { nullptr };
   std::unique_ptr<bosch::vrte::dia::rb_diag_eventmanagement::CEnableConditionsProxyManager> m_enableConditionProxyManager { nullptr };

   bool                                                                        m_conditionStateChangedCallbackFlag { false };
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock;
};

/// CEnableConditionsProxyManager constructor call
/// test that the instance is not nullptr
/// getEnableConditionsState should return the default value which is true
TEST_F( CEnableConditionsProxyManager_UT, constructor_call_success )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );
   EXPECT_EQ( m_enableConditionProxyManager->getEnableConditionsState(), true );
}

/// Test the functionality of CEnableConditionsProxyManager initializeProxies method when no valid MonitorPtr present
/// no initialize should be done, proxies.size should stay 0
TEST_F( CEnableConditionsProxyManager_UT, initializeProxies_no_monitorPtr )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   m_enableConditionProxyManager->initializeProxies( nullptr );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 0U );
}

/// Test the functionality of CEnableConditionsProxyManager initializeProxies method when no valid conditionsMonitor present
/// no initialize should be done, proxies.size should stay 0
TEST_F( CEnableConditionsProxyManager_UT, initializeProxies_no_conditionsMonitor )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );
   EXPECT_CALL( *m_monitorPtr.get(), conditionsMonitor() ).Times( 1U ).WillOnce( Return( nullptr ) );

   m_enableConditionProxyManager->initializeProxies( m_monitorPtr );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 0U );
}

/// Test the functionality of CEnableConditionsProxyManager initializeProxies method when the condition has no conditionProcessIdentifier specified
/// no initialize should be done, proxies.size should  be 0
TEST_F( CEnableConditionsProxyManager_UT, initializeProxies_monitor_no_process_indentifier )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   LIBARADIAGFlatBuffer::EnableCondition    cond;
   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier { "cond" };

   EXPECT_CALL( cond, conditionInstanceSpecifier() ).Times( 1U ).WillOnce( Return( &condInstanceSpecifier ) );
   EXPECT_CALL( cond, conditionProcessIdentifier() ).Times( 1U ).WillOnce( Return( nullptr ) );

   std::vector<LIBARADIAGFlatBuffer::EnableCondition*> conditionsVec;

   conditionsVec.push_back( &cond );

   EXPECT_CALL( *m_monitorPtr.get(), conditionsMonitor() ).Times( 2U ).WillRepeatedly( Return( &conditionsVec ) );

   m_enableConditionProxyManager->initializeProxies( m_monitorPtr );
   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 0U );
}

/// Test the functionality of CEnableConditionsProxyManager initializeProxies method when the condition has no InstanceSpecifier
/// no initialize should be done, proxies.size 0
TEST_F( CEnableConditionsProxyManager_UT, initializeProxies_monitor_no_condition_specifier )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   LIBARADIAGFlatBuffer::EnableCondition cond;

   EXPECT_CALL( cond, conditionInstanceSpecifier() ).Times( 1U ).WillOnce( Return( nullptr ) );

   std::vector<LIBARADIAGFlatBuffer::EnableCondition*> conditionsVec;

   conditionsVec.push_back( &cond );

   EXPECT_CALL( *m_monitorPtr.get(), conditionsMonitor() ).Times( 2U ).WillRepeatedly( Return( &conditionsVec ) );

   m_enableConditionProxyManager->initializeProxies( m_monitorPtr );
   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 0U );
}

/// Test the functionality of CEnableConditionsProxyManager initializeProxies when theres a valid condition defined
/// for the condition set a kConditionTrue initial state
/// initialize should be successful, proxies.size should be 1
TEST_F( CEnableConditionsProxyManager_UT, initializeProxies_monitor_conditions_ok_initialCondState_true )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   LIBARADIAGFlatBuffer::DiagnosticMonitor::m_DiagnosticMonitorMock = std::make_shared<LIBARADIAGFlatBuffer::DiagnosticMonitorMock>();

   LIBARADIAGFlatBuffer::EnableCondition               cond;
   LIBARADIAGFlatBuffer::flatbuffer::String            condInstanceSpecifier { "cond" };
   LIBARADIAGFlatBuffer::flatbuffer::String            condProcId { "proc" };
   std::vector<LIBARADIAGFlatBuffer::EnableCondition*> conditionsVec;

   conditionsVec.push_back( &cond );

   EXPECT_CALL( cond, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &condInstanceSpecifier ) );
   EXPECT_CALL( cond, conditionProcessIdentifier() ).Times( 2U ).WillRepeatedly( Return( &condProcId ) );

   EXPECT_CALL( *m_monitorPtr.get(), conditionsMonitor() ).Times( 2U ).WillRepeatedly( Return( &conditionsVec ) );

   _TConditionProxy::HandleType handle { ara::com::InstanceIdentifier( "proxyInstance_trueConditionState" ) };

   EXPECT_CALL( m_proxyFactoryMock, getProxyHandle( _ ) ).Times( 1U ).WillOnce( Return( handle ) );

   m_enableConditionProxyManager->initializeProxies( m_monitorPtr );
   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );
}

/// Test the functionality createEnableConditionProxy when the handle is already present
/// proxies should stay unchanged, proxie.size should be 1
TEST_F( CEnableConditionsProxyManager_UT, createEnableConditionProxy_handlePresent )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   EnableConditionStateChangedCallback     callback;
   _TConditionProxy::HandleType            handle { ara::com::InstanceIdentifier( "1" ) };
   std::unique_ptr<_TAraComConditionProxy> condProxy { std::make_unique<_TAraComConditionProxy>( handle, callback ) };

   m_enableConditionProxyManager->m_proxies.insert( { "1", std::make_pair( std::move( condProxy ), _TConditionState::kConditionFalse ) } );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );

   m_enableConditionProxyManager->createEnableConditionProxy( handle );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );
}

/// Test the functionality of createEnableConditionProxy when initialState is false and the handle is not yet present
/// proxies size should increase from 0 to 1
/// getEnableConditionsState should return a false value
TEST_F( CEnableConditionsProxyManager_UT, createEnableConditionProxy_initialState_false )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );
   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 0U );

   _TConditionProxy::HandleType handle { ara::com::InstanceIdentifier( "1" ) };

   m_enableConditionProxyManager->createEnableConditionProxy( handle );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );
   EXPECT_EQ( m_enableConditionProxyManager->getEnableConditionsState(), false );
}

/// Test the functionality of handleEnableConditionStateChanged when there's no enableConditionsCallback defined
/// proxies size should stay unchanged 1
/// no conditionStateChangedCallback should happen
TEST_F( CEnableConditionsProxyManager_UT, handleEnableConditionStateChanged_no_enableConditionsCallback )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   EnableConditionStateChangedCallback     callback;
   _TConditionProxy::HandleType            handle { ara::com::InstanceIdentifier( "1" ) };
   std::unique_ptr<_TAraComConditionProxy> condProxy { std::make_unique<_TAraComConditionProxy>( handle, callback ) };

   m_enableConditionProxyManager->m_proxies.insert( { "1", std::make_pair( std::move( condProxy ), _TConditionState::kConditionFalse ) } );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );

   m_enableConditionProxyManager->m_enableConditionsCallback = nullptr;
   m_enableConditionProxyManager->handleEnableConditionStateChanged( "1", _TConditionState::kConditionFalse );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );
   EXPECT_EQ( m_conditionStateChangedCallbackFlag, false );
}

/// Test the functionality of handleEnableConditionStateChanged when a new conditionState is reported
/// start with two proxies, both having condition set to false
/// trigger a change for the first one, group state should stay false,  no conditionStateChangedCallback
/// trigger a change for the second one, group state should become true, should have a conditionStateChangedCallBack
/// getEnableConditionsState should report true after the 2 updates
TEST_F( CEnableConditionsProxyManager_UT, handleEnableConditionStateChanged_newStateReported )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );

   EnableConditionStateChangedCallback     callback;
   _TConditionProxy::HandleType            handle1 { ara::com::InstanceIdentifier( "1" ) };
   _TConditionProxy::HandleType            handle2 { ara::com::InstanceIdentifier( "2" ) };
   std::unique_ptr<_TAraComConditionProxy> condProxy1 { std::make_unique<_TAraComConditionProxy>( handle1, callback ) };
   std::unique_ptr<_TAraComConditionProxy> condProxy2 { std::make_unique<_TAraComConditionProxy>( handle2, callback ) };

   m_enableConditionProxyManager->m_proxies.insert( { "1", std::make_pair( std::move( condProxy1 ), _TConditionState::kConditionFalse ) } );
   m_enableConditionProxyManager->m_proxies.insert( { "2", std::make_pair( std::move( condProxy2 ), _TConditionState::kConditionFalse ) } );
   m_enableConditionProxyManager->m_enableConditionsState = false;

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 2U );
   EXPECT_EQ( m_enableConditionProxyManager->getEnableConditionsState(), false );

   m_enableConditionProxyManager->handleEnableConditionStateChanged( "1", _TConditionState::kConditionTrue );
   EXPECT_EQ( m_enableConditionProxyManager->m_enableConditionsState, false );
   EXPECT_EQ( m_enableConditionProxyManager->getEnableConditionsState(), false );
   EXPECT_EQ( m_conditionStateChangedCallbackFlag, false );

   m_enableConditionProxyManager->handleEnableConditionStateChanged( "2", _TConditionState::kConditionTrue );
   EXPECT_EQ( m_enableConditionProxyManager->m_enableConditionsState, true );
   EXPECT_EQ( m_enableConditionProxyManager->getEnableConditionsState(), true );
   EXPECT_EQ( m_conditionStateChangedCallbackFlag, true );
}

/// Test the functionality when handleEnableConditionStateChanged does trigger a state change
/// m_conditionStateChangedCallbackFlag should stay false
TEST_F( CEnableConditionsProxyManager_UT, handleEnableConditionStateChanged_noNewStateReported )
{
   ASSERT_NE( nullptr, m_enableConditionProxyManager );
   EXPECT_EQ( m_enableConditionProxyManager->m_enableConditionsState, true );

   EnableConditionStateChangedCallback     callback;
   _TConditionProxy::HandleType            handle { ara::com::InstanceIdentifier( "1" ) };
   std::unique_ptr<_TAraComConditionProxy> condProxy { std::make_unique<_TAraComConditionProxy>( handle, callback ) };

   m_enableConditionProxyManager->m_proxies.insert( { "1", std::make_pair( std::move( condProxy ), _TConditionState::kConditionTrue ) } );

   EXPECT_EQ( m_enableConditionProxyManager->m_proxies.size(), 1U );
   m_enableConditionProxyManager->handleEnableConditionStateChanged( "1", _TConditionState::kConditionTrue );
   EXPECT_EQ( m_enableConditionProxyManager->m_enableConditionsState, true );
   EXPECT_EQ( m_conditionStateChangedCallbackFlag, false );
}
