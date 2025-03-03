//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/vector.h"
#include <ara/diag/diag_error_domain.h>

// This file is included before we define private as public.
// So that it is not included with the public access specifier again by FlatCfgFactory.h.
// Otherwise it creates compilation error with some std cpp structures being redefined with public and private access specifiers.
#include "libaradiag_flatcfg_generated.h"

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.h>
#undef private
#include <atomic>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;
using ::testing::Test;

using bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager;


//Initialization of this control parameter
namespace diagConvProxyNs = ara::diag::internal::proxy;
ara::core::Result<ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType>> diagConvProxyNs::DiagnosticConversationProxy::FindService( ara::com::InstanceIdentifier id )
{
   return diagConvProxyNs::DiagnosticConversationProxyMock::GetDelegatee().FindService( id );
}

ara::core::Result<ara::com::FindServiceHandle> diagConvProxyNs::DiagnosticConversationProxy::StartFindService( ara::com::FindServiceHandler<DiagnosticConversationProxy::HandleType> f_serviceHandler,
                                                                                                               ara::com::InstanceIdentifier                                          f_instanceIdentifier )
{
   return diagConvProxyNs::DiagnosticConversationProxyMock::GetDelegatee().StartFindService( f_serviceHandler, f_instanceIdentifier );
}

void diagConvProxyNs::DiagnosticConversationProxy::StopFindService( ara::com::FindServiceHandle f_findServiceHandle )
{
   return diagConvProxyNs::DiagnosticConversationProxyMock::GetDelegatee().StopFindService( f_findServiceHandle );
}

constexpr ComErrorDomain g_ComErrorDomain;

class AraComConversationManager_UT
   : public Test
{
public:
   AraComConversationManager_UT()
   {
      ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
      {
         m_conversationImpls.push_back( f_impl );
      } );

      ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType> InstanceIds { instance_identifier };

      ON_CALL( m_aradiagmock, FindService ).WillByDefault( Return( InstanceIds ) );
   }

   virtual ~AraComConversationManager_UT()
   {
      AraComConversationManager::getInstance( nullptr ).m_isFindServiceStarted.clear();
   }

   ara::diag::ConversationImplMockHelper                                        m_conversationImplMockHelper;
   ara::core::Vector<std::reference_wrapper<ara::diag::Conversation::Impl>>     m_conversationImpls {};
   const ara::com::InstanceIdentifier                                           instance_identifier = ara::com::InstanceIdentifier( "1" );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::diag::internal::proxy::DiagnosticConversationProxyMock                  m_aradiagmock;
};

// Test the getInstance() method.
// Expected result: The function getInstance() always returns the correct Instance.
TEST_F( AraComConversationManager_UT, AraComConversationManager_getInstance_init )
{
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1 );
   EXPECT_CALL( m_aradiagmock, FindService ).Times( 1 );
   auto& conversationManager = AraComConversationManager::getInstance( nullptr );

   ASSERT_EQ( &conversationManager, &AraComConversationManager::getInstance( nullptr ) );
   EXPECT_EQ( conversationManager.m_isFindServiceStarted.test_and_set(), true );
}

// Test the getInstance() with initilization and ProxyServiceNotFound.
// Expected result: StartFindService gets called.
TEST_F( AraComConversationManager_UT, AraComConversationManager_getInstance_ProxyServiceNotFound )
{
   ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType> InstanceIds {};

   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( InstanceIds ) );
   EXPECT_CALL( m_aradiagmock, StartFindService( _, _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::com::FindServiceHandle>::FromValue() ) );
   AraComConversationManager::getInstance( nullptr );
}

// Test the getInstance() with initilization and StartFindService returning error.
// Expected result: StartFindService gets called.
TEST_F( AraComConversationManager_UT, AraComConversationManager_StartFindService_NoValue )
{
   ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType> InstanceIds {};
   auto result = ara::core::Result<ara::com::FindServiceHandle>::FromError( ara::diag::DiagErrc::kGenericError );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( InstanceIds ) );
   EXPECT_CALL( m_aradiagmock, StartFindService( _, _ ) ).Times( 1 ).WillOnce( Return( result ) );
   AraComConversationManager::getInstance( nullptr ).m_isFindServiceStarted.test_and_set();
}

// Test the getInstance() when FindService() returns an error.
// Expected result: StartFindService is called.
TEST_F( AraComConversationManager_UT, AraComConversationManager_findService_noValue )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).WillOnce( Return( ara::core::Result<ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );
   EXPECT_CALL( m_aradiagmock, StartFindService( _, _ ) ).WillOnce( Return( ara::core::Result<ara::com::FindServiceHandle>::FromValue() ) );

   AraComConversationManager::getInstance( nullptr );
}

// Test the getInstance() wit FindService successfully returning an instance.
// Expected result: StartFindService is not called.
TEST_F( AraComConversationManager_UT, AraComConversationManager_getInstance_findService_ProxyServiceFound )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 );
   EXPECT_CALL( m_aradiagmock, StartFindService( _, _ ) ).Times( 0 );

   AraComConversationManager::getInstance( nullptr );
}

// Test GetConversation() with not empty conversationImpls.
// Expected result: The GetConversation() can return correctly.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_conversationImplsNotEmpty )
{
   ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType> InstanceIds;
   ara::com::InstanceIdentifier                                                               l_instance( "1" );
   diagConvProxyNs::DiagnosticConversationProxy::HandleType                                   h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType>>( InstanceIds ) ) );
   auto it = AraComConversationManager::getInstance( nullptr ).conversationImpls.find( instance_identifier );

   ASSERT_EQ(
      &it->second.getConversation().m_impl,
      &AraComConversationManager::getInstance( nullptr ).GetConversation( meta_info ).Value().get().m_impl );
}

// Test GetCurrentActiveConversations() with active Conversation.
// Expected result: The function GetCurrentActiveConversations() can return the active conversation vector correctly.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_kActive )
{
   ara::diag::Conversation* activeConversation_p;

   EXPECT_CALL( m_conversationImplMockHelper, ctor ).WillOnce( [&activeConversation_p](ara::diag::Conversation::Impl& f_impl, auto)
   {
      activeConversation_p = &f_impl.interfaceObj;
      EXPECT_CALL( f_impl, implGetActivityStatus ).WillOnce( Return( ara::diag::ActivityStatusType::kActive ) );
   } );
   AraComConversationManager conversationManager { nullptr };

   auto convRef_vec = conversationManager.GetCurrentActiveConversations();

   ASSERT_EQ( 1, convRef_vec.size() );
   // Check that the element in the vector points to the active conversation object.
   ASSERT_EQ( activeConversation_p, &convRef_vec[0].get() );
}


// Test GetCurrentActiveConversations() with inactive Conversation.
// Expected result: The function GetCurrentActiveConversations() can return an empty conversation vector.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_kInActive )
{
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( AtLeast( 1 ) ).WillRepeatedly( ::testing::DoDefault() );
   AraComConversationManager conversationManager { nullptr };

   auto convRef_vec = conversationManager.GetCurrentActiveConversations();

   ASSERT_TRUE( convRef_vec.empty() );
}


// Test GetCurrentActiveConversations() with error status.
// Expected result: The function GetCurrentActiveConversations() can return an empty conversation vector.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_error )
{
   EXPECT_CALL( m_conversationImplMockHelper, ctor )
   .WillOnce( [](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, implGetActivityStatus ).WillOnce( Return( ara::core::Result<ara::diag::ActivityStatusType>( ara::diag::DiagErrc::kGenericError ) ) );
   } )
   .WillRepeatedly( ::testing::DoDefault() );
   AraComConversationManager conversationManager { nullptr };

   auto convRef_vec = conversationManager.GetCurrentActiveConversations();

   ASSERT_TRUE( convRef_vec.empty() );
}

// Test the GetCurrentActiveConversations().
// Expected result: The GetCurrentActiveConversations() can return the conversation vector correctly.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetAllConversations )
{
   ara::diag::Conversation* conversation_p;

   EXPECT_CALL( m_conversationImplMockHelper, ctor ).WillOnce( [&conversation_p](ara::diag::Conversation::Impl& f_impl, auto)
   {
      conversation_p = &f_impl.interfaceObj;
   } );
   AraComConversationManager conversationManager { nullptr };

   auto convRef_vec = conversationManager.GetAllConversations();

   ASSERT_EQ( 1, convRef_vec.size() );
   ASSERT_EQ( conversation_p, &convRef_vec[0].get() );
}

// Test GetConversation() with empty conversationImpls.
// Expected result: The function GetConversation() can return kGenericError.
// This case is not reachable in the current implementation because it will always look up the instance created in the constructor.
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_conversationImplsEmpty )
{
   auto& araComConversationManager = AraComConversationManager::getInstance( nullptr );

   araComConversationManager.conversationImpls.clear();
   ASSERT_TRUE( araComConversationManager.GetConversation( meta_info ).CheckError( ara::diag::DiagErrc::kGenericError ) );

   // As conversationImpls was cleared earlier, it is re inserted so that it can be used in below test cases.
   // Reason being that the static instance of AraComConversationManager is used.
   araComConversationManager.conversationImpls.emplace( std::piecewise_construct, std::forward_as_tuple( "1" ), std::forward_as_tuple( nullptr ) );
}

/// @brief Tests asynchronous functionality (i.e. if the DM is started after the app)
class AraComConversationManagerAsync_UT
   : public AraComConversationManager_UT
{
public:
   AraComConversationManagerAsync_UT()
   {
      ara::com::ServiceHandleContainer<diagConvProxyNs::DiagnosticConversationProxy::HandleType> InstanceIds {};

      EXPECT_CALL( m_aradiagmock, FindService( _ ) ).WillOnce( Return( InstanceIds ) );

      EXPECT_CALL( m_aradiagmock, StartFindService( _, _ ) ).WillOnce( [&](auto f_callback, auto)
      {
         m_findServiceCallback = f_callback;

         return m_findServiceHandle;
      } );
      auto& m_araComConversationManager = AraComConversationManager::getInstance( nullptr );

      EXPECT_EQ( m_araComConversationManager.m_isFindServiceStarted.test_and_set(), true );
   }

   ara::com::FindServiceHandle                                                            m_findServiceHandle {};
   ara::com::FindServiceHandler<diagConvProxyNs::DiagnosticConversationProxy::HandleType> m_findServiceCallback {};
};

// Test the StartFindServiceHandler().
// Expected result: The StartFindServiceHandler() entered.
TEST_F( AraComConversationManagerAsync_UT, AraComConversationManager_StartFindServiceHandler )
{
   ASSERT_NE( nullptr, m_findServiceCallback );
   EXPECT_CALL( AraComConversationManager::getInstance( nullptr ).conversationImpls.begin()->second, setProxy( ::testing::NotNull() ) ).Times( 1 );
   EXPECT_CALL( m_aradiagmock, StopFindService( m_findServiceHandle ) ).Times( 1 );

   ara::core::Vector<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType> serviceHandles { instance_identifier };

   m_findServiceCallback( serviceHandles, m_findServiceHandle );
}

// Test the StartFindServiceHandler() with empty handles.
// Expected result: The StartFindServiceHandler() entered but stop find service not called.
TEST_F( AraComConversationManagerAsync_UT, AraComConversationManager_StartFindServiceHandler_empty_handles )
{
   ASSERT_NE( nullptr, m_findServiceCallback );

   EXPECT_CALL( AraComConversationManager::getInstance( nullptr ).conversationImpls.begin()->second, setProxy ).Times( 0 );
   EXPECT_CALL( m_aradiagmock, StopFindService ).Times( 0 );

   ara::core::Vector<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType> serviceHandles {};

   m_findServiceCallback( serviceHandles, m_findServiceHandle );
}
