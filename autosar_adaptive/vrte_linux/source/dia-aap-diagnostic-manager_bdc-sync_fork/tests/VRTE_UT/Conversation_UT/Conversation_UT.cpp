/**
 * \file       Conversation_UT.cpp
 *
 * \brief      Contains unit tests for class Conversation, ConversationImpl
 *
 * \details
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "ara/core/future.h"              // mocks
#include "ara/core/promise.h"             // mocks
#include "ara/core/vector.h"              // _dep
#include "libaradiag_flatcfg_generated.h" // This file is included before we define private as public.
                                          // So that it is not included with the public access specifier again by FlatCfgFactory.h.
                                          // Otherwise it creates compilation error with some std cpp structures being redefined with public and private access specifiers.
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/internal/ConversationImpl.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.h>
using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::ByMove;
using ::testing::ByRef;
using ::testing::Test;
using ::testing::Mock;
#include <string>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/conversation.h>
#include <ara/diag/internal/diagnosticconversation_proxy.h>

class Conversation_UT
   : public Test
{
public:
   virtual ~Conversation_UT()
   {
      LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock.reset();
      LIBARADIAGFlatBuffer::Session::m_SessionMock.reset();
   }

   void setConversationImplProxy( ara::diag::Conversation::Impl& conversationImpl )
   {
      ara::com::InstanceIdentifier                                             instIdent( ara::core::StringView( "1" ) );
      ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType      f_handle( instIdent );
      std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy = std::make_unique<
         ara::diag::internal::proxy::DiagnosticConversationProxy>( f_handle );

      ON_CALL( newProxy->ActivityStatus, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_activityHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );
      ON_CALL( newProxy->DiagnosticSecurityLevel, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_securityHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );
      ON_CALL( newProxy->DiagnosticSession, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_sessionHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );

      conversationImpl.setProxy( std::move( newProxy ) ); // proxy is set.
   }

   void setConversationImplProxySetReceiveHandlerError( ara::diag::Conversation::Impl& conversationImpl )
   {
      ara::com::InstanceIdentifier                                             instIdent( ara::core::StringView( "1" ) );
      ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType      f_handle( instIdent );
      std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy = std::make_unique<
         ara::diag::internal::proxy::DiagnosticConversationProxy>( f_handle );

      ON_CALL( newProxy->ActivityStatus, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_activityHandler = f_callback;
         auto result       = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

         return result;
      } );
      ON_CALL( newProxy->DiagnosticSecurityLevel, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_securityHandler = f_callback;

         auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

         return result;
      } );
      ON_CALL( newProxy->DiagnosticSession, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_sessionHandler = f_callback;

         auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

         return result;
      } );

      conversationImpl.setProxy( std::move( newProxy ) ); // proxy is set.
   }

   void setConversationImplProxySubscribeError( ara::diag::Conversation::Impl& conversationImpl )
   {
      ara::com::InstanceIdentifier                                             instIdent( ara::core::StringView( "1" ) );
      ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType      f_handle( instIdent );
      std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy = std::make_unique<
         ara::diag::internal::proxy::DiagnosticConversationProxy>( f_handle );

      ON_CALL( newProxy->ActivityStatus, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_activityHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );
      ON_CALL( newProxy->DiagnosticSecurityLevel, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_securityHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );
      ON_CALL( newProxy->DiagnosticSession, SetReceiveHandler ).WillByDefault( [&](auto f_callback)
      {
         m_sessionHandler = f_callback;

         return ara::core::Result<void>::FromValue();
      } );

      ON_CALL( newProxy->ActivityStatus, Subscribe ).WillByDefault( [&](auto samples)
      {
         (void) ( samples );

         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      } );

      ON_CALL( newProxy->DiagnosticSecurityLevel, Subscribe ).WillByDefault( [&](auto samples)
      {
         (void) ( samples );

         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      } );

      ON_CALL( newProxy->DiagnosticSession, Subscribe ).WillByDefault( [&](auto samples)
      {
         (void) ( samples );

         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      } );

      conversationImpl.setProxy( std::move( newProxy ) ); // proxy is set.
   }

   ara::com::EventReceiveHandler m_activityHandler {};
   ara::com::EventReceiveHandler m_sessionHandler {};
   ara::com::EventReceiveHandler m_securityHandler {};

   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBuffer_Ptr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();
   ara::diag::Conversation::Impl                           m_conversationImpl { flatBuffer_Ptr };
};

std::shared_ptr<LIBARADIAGFlatBuffer::SecurityLevelMock> LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = nullptr;
std::shared_ptr<LIBARADIAGFlatBuffer::SessionMock>       LIBARADIAGFlatBuffer::Session::m_SessionMock             = nullptr;

// Test that the API endpoint points to the proper implementation object.
TEST_F( Conversation_UT, Create_Conversation_impl_object )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   EXPECT_EQ( &conversationImpl.getConversation().m_impl, &conversationImpl );
}

// <dt>Description</dt><dd>Conversation_GetActivityStatus_connection_to_DM_lost</dd>
// <dt>Expected result</dt><dd>connection to DM lost</dd>
TEST_F( Conversation_UT, Conversation_GetActivityStatus_connection_to_DM_lost )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::ActivityStatusType> activity_promise;

   EXPECT_CALL( proxy->ActivityStatus, Get ).WillOnce( Return( ByMove( activity_promise.get_future() ) ) );

   ara::core::Result<ara::diag::ActivityStatusType> res_kGenericError =
      ara::core::Result<ara::diag::ActivityStatusType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::ActivityStatusType> res = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetActivityStatus_brocken_promise</dd>
// <dt>Expected result</dt><dd>promise is brocken</dd>
TEST_F( Conversation_UT, Conversation_GetActivityStatus_brocken_promise )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   {
      ara::core::Promise<ara::diag::internal::ActivityStatusType> activity_promise;
      EXPECT_CALL( proxy->ActivityStatus, Get ).WillOnce( Return( ByMove( activity_promise.get_future() ) ) );
   }

   ara::core::Result<ara::core::String>             res_broken_promise = ara::core::Result<ara::core::String>::FromError( ara::core::future_errc::broken_promise );
   ara::core::Result<ara::diag::ActivityStatusType> res                = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Error(), res_broken_promise.Error() );
}

// <dt>Description</dt><dd>Conversation_GetActivityStatus_status_is_active</dd>
// <dt>Expected result</dt><dd>status is active</dd>
TEST_F( Conversation_UT, Conversation_GetActivityStatus_status_is_active )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::ActivityStatusType> activity_promise;

   activity_promise.set_value( { ara::diag::internal::ActivityStatusEnumType::kActive } );
   EXPECT_CALL( proxy->ActivityStatus, Get ).WillOnce( Return( ByMove( activity_promise.get_future() ) ) );

   ara::core::Result<ara::diag::ActivityStatusType> res = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Value(), ara::diag::ActivityStatusType::kActive );
}

// <dt>Description</dt><dd>Conversation_GetActivityStatus_status_is_Inactive</dd>
// <dt>Expected result</dt><dd>status is Inactive</dd>
TEST_F( Conversation_UT, Conversation_GetActivityStatus_status_is_Inactive )
{
   //needs to be worked on
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::ActivityStatusType> activity_promise;

   activity_promise.set_value( { ara::diag::internal::ActivityStatusEnumType::kInactive } );
   EXPECT_CALL( proxy->ActivityStatus, Get ).WillOnce( Return( ByMove( activity_promise.get_future() ) ) );

   ara::core::Result<ara::diag::ActivityStatusType> res = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Value(), ara::diag::ActivityStatusType::kInactive );
}

// <dt>Description</dt><dd>Conversation_GetActivityStatus_without_proxy</dd>
// <dt>Expected result</dt><dd>generic error</dd>
TEST_F( Conversation_UT, Conversation_GetActivityStatus_without_proxy )
{
   ara::diag::Conversation::Impl                    conversationImpl( nullptr );
   ara::core::Result<ara::diag::ActivityStatusType> res_kGenericError =
      ara::core::Result<ara::diag::ActivityStatusType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::ActivityStatusType> res = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSession_connection_to_DM_lost</dd>
// <dt>Expected result</dt><dd>connection to DM lost</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_connection_to_DM_lost )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::DiagnosticSessionType> session_promise;

   EXPECT_CALL( proxy->DiagnosticSession, Get ).WillOnce( Return( ByMove( session_promise.get_future() ) ) );

   ara::core::Result<ara::diag::SessionControlType> res_kGenericError = ara::core::Result<ara::diag::SessionControlType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SessionControlType> res               = conversationImpl.getConversation().GetDiagnosticSession();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSession_brocken_promise</dd>
// <dt>Expected result</dt><dd>promise is brocken</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_brocken_promise )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   {
      ara::core::Promise<ara::diag::internal::DiagnosticSessionType> session_promise;
      EXPECT_CALL( proxy->DiagnosticSession, Get ).WillOnce( Return( ByMove( session_promise.get_future() ) ) );
   }

   ara::core::Result<ara::diag::SessionControlType> res_broken_promise = ara::core::Result<ara::diag::SessionControlType>::FromError( ara::core::future_errc::broken_promise );
   ara::core::Result<ara::diag::SessionControlType> res                = conversationImpl.getConversation().GetDiagnosticSession();

   EXPECT_EQ( res.Error(), res_broken_promise.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSession_value</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_value )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::DiagnosticSessionType> session_promise;

   session_promise.set_value( { 0x01 } );
   EXPECT_CALL( proxy->DiagnosticSession, Get ).WillOnce( Return( ByMove( session_promise.get_future() ) ) );

   ara::core::Result<ara::diag::SessionControlType> res = conversationImpl.getConversation().GetDiagnosticSession();

   EXPECT_EQ( res.HasValue(), true );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSession_without_proxy</dd>
// <dt>Expected result</dt><dd>generic error</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_without_proxy )
{
   ara::diag::Conversation::Impl                    conversationImpl( nullptr );
   ara::core::Result<ara::diag::SessionControlType> res_kGenericError = ara::core::Result<ara::diag::SessionControlType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SessionControlType> res               = conversationImpl.getConversation().GetDiagnosticSession();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevel_connection_to_DM_lost</dd>
// <dt>Expected result</dt><dd>connection to DM lost</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_connection_to_DM_lost )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::DiagnosticSecurityLevelType> security_level_promise;

   EXPECT_CALL( proxy->DiagnosticSecurityLevel, Get ).WillOnce( Return( ByMove( security_level_promise.get_future() ) ) );

   ara::core::Result<ara::diag::SecurityLevelType> res_kGenericError = ara::core::Result<ara::diag::SecurityLevelType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SecurityLevelType> res               = conversationImpl.getConversation().GetDiagnosticSecurityLevel();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevel_brocken_promise</dd>
// <dt>Expected result</dt><dd>promise is brocken</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_brocken_promise )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   {
      ara::core::Promise<ara::diag::internal::DiagnosticSecurityLevelType> security_level_promise;
      EXPECT_CALL( proxy->DiagnosticSecurityLevel, Get ).WillOnce( Return( ByMove( security_level_promise.get_future() ) ) );
   }

   ara::core::Result<ara::diag::SecurityLevelType> res_broken_promise = ara::core::Result<ara::diag::SecurityLevelType>::FromError( ara::core::future_errc::broken_promise );
   ara::core::Result<ara::diag::SecurityLevelType> res                = conversationImpl.getConversation().GetDiagnosticSecurityLevel();

   EXPECT_EQ( res.Error(), res_broken_promise.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevel_value</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_value )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::DiagnosticSecurityLevelType> security_level_promise;

   security_level_promise.set_value( { 0x00 } );
   EXPECT_CALL( proxy->DiagnosticSecurityLevel, Get ).WillOnce( Return( ByMove( security_level_promise.get_future() ) ) );

   ara::core::Result<ara::diag::SecurityLevelType> res = conversationImpl.getConversation().GetDiagnosticSecurityLevel();

   EXPECT_EQ( res.HasValue(), true );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevel_without_proxy</dd>
// <dt>Expected result</dt><dd>generic error</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_without_proxy )
{
   ara::diag::Conversation::Impl                   conversationImpl( nullptr );
   ara::core::Result<ara::diag::SecurityLevelType> res_kGenericError = ara::core::Result<ara::diag::SecurityLevelType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SecurityLevelType> res               = conversationImpl.getConversation().GetDiagnosticSecurityLevel();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevelShortName_m_flatBufferPt_nullptr</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_m_flatBufferPt_nullptr )
{
   m_conversationImpl.m_flatBufferPtr = nullptr;
   ara::core::Result<ara::core::StringView> res_kGenericError = ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::core::StringView> res               = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( ara::diag::SecurityLevelType::kLocked );

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument
///    :id: TS_UT_Conversation_UT_Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00007
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Security Level kLocked(0x00).
///
///    Procedure
///    ~~~~~~~~~
///
///    Call API GetDiagnosticSecurityLevelShortName() with parameter ara::diag::SecurityLevelType::kLocked. Verify that error code ara::diag::DiagErrc::kInvalidArgument is returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that error code ara::diag::DiagErrc::kInvalidArgument is returned.
///
///    Test Steps
///    ----------
///
///    1. Call the API GetDiagnosticSecurityLevelShortName() with parameter ara::diag::SecurityLevelType::kLocked.
///        **Expected Result:**
///        Error code ra::diag::DiagErrc::kInvalidArgument is returned.
///
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument )
{
   ara::core::Result<ara::core::StringView> res_kInvalidArgument = ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument );
   ara::core::Result<ara::core::StringView> res                  = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( ara::diag::SecurityLevelType::kLocked );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSecurityLevel_ShortName_nullptr</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_ShortName_nullptr )
{
   LIBARADIAGFlatBuffer::SecurityLevel               securityLevelObj;
   std::vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   securityLevelVec.push_back( &securityLevelObj );
   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, shortName() ).WillOnce( Return( nullptr ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1 ) );

   EXPECT_EQ( res.Error(), ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevel_ShortName
///    :id: TS_UT_Conversation_UT_GetDiagnosticSecurityLevelShortName
///    :status: accepted
///    :tests: SWS_DM_00708
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the GetDiagnosticSecurityLevelShortName returns security level name.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set expectations on the mocked configuration object to return correct DiagnosticSession name for a DiagnosticSessionId. Verify that the API reads and returns the name correctly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The DiagnosticSession name returned by the API should be same as the name provided by the configuration mock object.
///
///    Test Steps
///    ----------
///
///    1. Set expectation on LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock::value() function to return id 1 for the queried security level.
///        **Expected Result:**
///          Expectation is fulfilled
///    2. Set expectation on LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock::shortName() function to return SecurityLevel short name "SECA_LEV_1" for level id 1.
///        **Expected Result:**
///        Expectation is fulfilled
///    3. Call the API GetDiagnosticSecurityLevelShortName().
///        **Expected Result:**
///        Returned session name is same as provided in step 2.
///
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_ShortName )
{
   LIBARADIAGFlatBuffer::SecurityLevel               securityLevelObj;
   std::vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   securityLevelVec.push_back( &securityLevelObj );
   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 1 ) );
   std::string securityLevelName( "SECA_LEV_1" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, shortName() ).WillOnce( Return( &securityLevelName ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1 ) );

   EXPECT_EQ( res.Value(), static_cast<ara::core::StringView>( securityLevelName ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid
///    :id: TS_UT_Conversation_UT_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00008
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Security Level which is not existing / configured.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set expectations on the mocked configuration object to return a security level id different from the queried level. Verify that the API diag::Conversation::GetDiagnosticSecurityLevelShortName returns error code 'kInvalidArgument' (105).
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that error code ara::diag::DiagErrc::kInvalidArgument is returned.
///
///    Test Steps
///    ----------
///    1. Set expectation on LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock::value() function to return id 2 for the queried security level (1).
///        **Expected Result:**
///        Expectation is fulfilled
///    2. Call the API GetDiagnosticSecurityLevelShortName() with id set to ara::diag::SecurityLevelType>( 1 ).
///        **Expected Result:**
///        Error code ara::diag::DiagErrc::kInvalidArgument is returned.
///
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid )
{
   LIBARADIAGFlatBuffer::SecurityLevel               securityLevelObj;
   std::vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   securityLevelVec.push_back( &securityLevelObj );
   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 2 ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1 ) );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

// Tests that error ara::diag::DiagErrc::kInvalidArgument when no configuration is loaded.
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_Session_Return_null )
{
   LIBARADIAGFlatBuffer::Session               SessionObj;
   std::vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   flatBuffer_Ptr->SessionVec_ptr               = &SessionVec;
   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).Times( 0 );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).Times( 0 );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSessionShortName_m_flatBufferPtr_nullptr</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_m_flatBufferPtr_nullptr )
{
   ara::diag::Conversation::Impl            conversationImpl( nullptr );
   ara::core::Result<ara::core::StringView> res_kGenericError = ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::core::StringView> res               = conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetDiagnosticSessionShortName_nullptr</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_nullptr )
{
   LIBARADIAGFlatBuffer::Session SessionObj;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   std::vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( nullptr ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}


// <dt>Description</dt><dd>Conversation_GetDiagnosticSessionShortName_nullptr</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_Session_multipleObjects )
{
   LIBARADIAGFlatBuffer::Session SessionObj1, SessionObj2;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   std::vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   SessionVec.push_back( &SessionObj1 );
   SessionVec.push_back( &SessionObj2 );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( nullptr ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSessionShortName
///    :id: TS_UT_Conversation_UT_GetDiagnosticSessionShortName
///    :status: accepted
///    :tests: SWS_DM_00707
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that DiagnostiSession name is parsed and returned as configured by ara::diag::Conversation::GetDiagnosticSessionShortName() API.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set expectations on the mocked configuration object to return correct DiagnosticSession name for a DiagnosticSessionId. Verify that the API reads and returns the name correctly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The DiagnosticSession name returned by the API should be same as the name provided by the configuration mock object.
///
///    Test Steps
///    ----------
///
///    1. Set expectation on LIBARADIAGFlatBuffer::Session::m_SessionMock::id() function to return DiagnosticSessionId for Default Session (1)
///        **Expected Result:**
///        Expectation is fulfilled
///    2. Set expectation on LIBARADIAGFlatBuffer::Session::m_SessionMock::shortName() function to return DiagnosticSessionName for Default Session (1) as "Default"
///        **Expected Result:**
///        Expectation is fulfilled
///    3. Call the API GetDiagnosticSessionShortName().
///        **Expected Result:**
///        Returned session name is same as provided in step 2.
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName )
{
   LIBARADIAGFlatBuffer::Session               SessionObj;
   std::vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );
   std::string sessionShortName( "Default" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( &sessionShortName ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, static_cast<ara::core::StringView>( sessionShortName ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSessionShortName_kInvalidArgument
///    :id: TS_UT_Conversation_UT_GetDiagnosticSessionShortName_kInvalidArgument
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00009
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSessionShortName is called from application with Session Level which is not existing / configured.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set expectation on flat config mock object to return an invalid id. Thus, no configured session shall be found and error shall be returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Call to GetDiagnosticSessionShortName() returns errorcode 'kInvalidArgument' (105).
///
///    Test Steps
///    ----------
///
///    1. Set expectation on LIBARADIAGFlatBuffer::Session::m_SessionMock::id() function to return an id different than the asked id.
///        **Expected Result:**
///        Expectation is fulfilled
///    2. Call the API GetDiagnosticSessionShortName().
///        **Expected Result:**
///        'kInvalidArgument' (105) error code is returned
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_kInvalidArgument )
{
   LIBARADIAGFlatBuffer::Session               SessionObj;
   std::vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 5 ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

// <dt>Description</dt><dd>Conversation_SetFieldNotifier_SetReceiveHandler_and_Subscribe</dd>
// <dt>Expected result</dt><dd>Receivehandler is set and subscribed</dd>
TEST_F( Conversation_UT, Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   //preconditions
   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed ); // field is not subscribed by initialization.
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );

   auto activityStatusCallback = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagSessionCallback = []( ara::diag::SessionControlType )
                              {
                              };
   auto diagSecLvlCallback = []( ara::diag::SecurityLevelType )
                             {
                             };

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( activityStatusCallback );
   conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback );
   conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback );

   EXPECT_TRUE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// Tests what happens when we cannot set a receive handler on the proxy.
// Expected result: Receivehandler is cannot be set and an error is returned
TEST_F( Conversation_UT, Conversation_implSetFieldNotifier_SetReceiveHandler_return_error )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxySetReceiveHandlerError( conversationImpl );
   //preconditions
   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed ); // field is not subscribed by initialization.
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );

   auto activityStatusCallback = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagSessionCallback = []( ara::diag::SessionControlType )
                              {
                              };
   auto diagSecLvlCallback = []( ara::diag::SecurityLevelType )
                             {
                             };

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( activityStatusCallback );
   conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback );
   conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// Tests what happens when we can set a receive handler on the proxy but we cannot subscribe.
// Expected result: We can set the receive handler but the subcribing part fails and the respective flags are set.
TEST_F( Conversation_UT, Conversation_implSetFieldNotifier_SetSubscribe_return_error )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxySubscribeError( conversationImpl );
   //preconditions
   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed ); // field is not subscribed by initialization.
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );

   auto activityStatusCallback = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagSessionCallback = []( ara::diag::SessionControlType )
                              {
                              };
   auto diagSecLvlCallback = []( ara::diag::SecurityLevelType )
                             {
                             };

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( activityStatusCallback );
   conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback );
   conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// <dt>Description</dt><dd>Conversation_SetFieldNotifier_notifiers_are_callable_and_subscribed</dd>
// <dt>Expected result</dt><dd>no change in subscription status of fields</dd>
TEST_F( Conversation_UT, Conversation_implSetFieldNotifier_notifiers_are_callable_and_subscribed )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   // preconditions
   conversationImpl.isActivityStatusSubscribed          = true;
   conversationImpl.isDiagnosticSessionSubscribed       = true;
   conversationImpl.isDiagnosticSecurityLevelSubscribed = true;

   auto activityStatusCallback = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagSessionCallback = []( ara::diag::SessionControlType )
                              {
                              };
   auto diagSecLvlCallback = []( ara::diag::SecurityLevelType )
                             {
                             };

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( activityStatusCallback );
   conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback );
   conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback );

   EXPECT_TRUE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// <dt>Description</dt><dd>Conversation_SetFieldNotifiers_notifiers_are_not_callable</dd>
// <dt>Expected result</dt><dd>fields are unsubscribed</dd>
TEST_F( Conversation_UT, Conversation_implSetFieldNotifiers_notifiers_are_not_callable )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   // preconditions
   conversationImpl.isActivityStatusSubscribed          = true;
   conversationImpl.isDiagnosticSessionSubscribed       = true;
   conversationImpl.isDiagnosticSecurityLevelSubscribed = true;

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( nullptr );
   conversation.get().SetDiagnosticSessionNotifier( nullptr );
   conversation.get().SetSecurityLevelNotifier( nullptr );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// <dt>Description</dt><dd>Conversation_SetFieldNotifiers_without_proxy</dd>
// <dt>Expected result</dt><dd>fields are unsubscribed</dd>
TEST_F( Conversation_UT, Conversation_implSetFieldNotifiers_without_proxy )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   auto activityStatusCallback = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagSessionCallback = []( ara::diag::SessionControlType )
                              {
                              };
   auto diagSecLvlCallback = []( ara::diag::SecurityLevelType )
                             {
                             };

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   conversation.get().SetActivityNotifier( activityStatusCallback );
   conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback );
   conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

// <dt>Description</dt><dd>Conversation_FieldNotifierCallbacks_local_notifiers_ara_not_callable</dd>
// <dt>Expected result</dt><dd>branch for callable notifiers is NOT entered</dd>
TEST_F( Conversation_UT, Conversation_FieldNotifierCallbacks_notifier_is_not_callable )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   // not callable notifiers
   ara::diag::Conversation::Impl::ActivityStatusNotifier          activityStatusNotifier;
   ara::diag::Conversation::Impl::DiagnosticSessionNotifier       diagnosticSessionNotifier;
   ara::diag::Conversation::Impl::DiagnosticSecurityLevelNotifier diagnosticSecurityLevelNotifier;

   conversationImpl.activityStatusNotifier          = activityStatusNotifier;
   conversationImpl.diagnosticSessionNotifier       = diagnosticSessionNotifier;
   conversationImpl.diagnosticSecurityLevelNotifier = diagnosticSecurityLevelNotifier;

   EXPECT_CALL( proxy->ActivityStatus, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::ActivityStatusType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );

   EXPECT_CALL( proxy->DiagnosticSession, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSessionType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );

   EXPECT_CALL( proxy->DiagnosticSecurityLevel, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSecurityLevelType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );

   conversationImpl.activityStatusNotifierCallback();
   conversationImpl.diagnosticSessionNotifierCallback();
   conversationImpl.diagnosticSecurityLevelNotifierCallback();
}

// Test the case where the branch for callable notifiers is entered but GetNewSamples() returns an error.
TEST_F( Conversation_UT, Conversation_FieldNotifierCallbacks_return_error )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   // not callable notifiers
   ara::diag::Conversation::Impl::ActivityStatusNotifier          activityStatusNotifier;
   ara::diag::Conversation::Impl::DiagnosticSessionNotifier       diagnosticSessionNotifier;
   ara::diag::Conversation::Impl::DiagnosticSecurityLevelNotifier diagnosticSecurityLevelNotifier;

   conversationImpl.activityStatusNotifier          = activityStatusNotifier;
   conversationImpl.diagnosticSessionNotifier       = diagnosticSessionNotifier;
   conversationImpl.diagnosticSecurityLevelNotifier = diagnosticSecurityLevelNotifier;

   EXPECT_CALL( proxy->ActivityStatus, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::ActivityStatusType>() );
      auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

      return result;
   }
      );

   EXPECT_CALL( proxy->DiagnosticSession, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSessionType>() );
      auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

      return result;
   }
      );

   EXPECT_CALL( proxy->DiagnosticSecurityLevel, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSecurityLevelType>() );
      auto result = ara::core::Result<size_t>::FromError( ara::diag::DiagErrc::kGenericError );

      return result;
   }
      );

   conversationImpl.activityStatusNotifierCallback();
   conversationImpl.diagnosticSessionNotifierCallback();
   conversationImpl.diagnosticSecurityLevelNotifierCallback();
}

// <dt>Description</dt><dd>Conversation_FieldNotifierCallbacks_local_notifiers_ara_callable</dd>
// <dt>Expected result</dt><dd>branch for callable notifiers is entered</dd>
TEST_F( Conversation_UT, Conversation_FieldNotifierCallbacks_local_notifiers_ara_callable )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   // callable notifiers
   auto activityStatusNotifier = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagnosticSessionNotifier = []( ara::diag::SessionControlType )
                                    {
                                    };
   auto diagnosticSecurityLevelNotifier = []( ara::diag::SecurityLevelType )
                                          {
                                          };

   conversationImpl.activityStatusNotifier          = activityStatusNotifier;
   conversationImpl.diagnosticSessionNotifier       = diagnosticSessionNotifier;
   conversationImpl.diagnosticSecurityLevelNotifier = diagnosticSecurityLevelNotifier;

   ara::diag::internal::ActivityStatusType activityStatusType;

   EXPECT_CALL( proxy->ActivityStatus, GetNewSamplesMock ).Times( 2 ).WillRepeatedly(
      [&activityStatusType](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::ActivityStatusType>( activityStatusType ) );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );

   activityStatusType.ActivityStatus = ara::diag::internal::ActivityStatusEnumType::kActive;
   conversationImpl.activityStatusNotifierCallback();
   activityStatusType.ActivityStatus = ara::diag::internal::ActivityStatusEnumType::kInactive;
   conversationImpl.activityStatusNotifierCallback();

   EXPECT_CALL( proxy->DiagnosticSession, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSessionType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );
   conversationImpl.diagnosticSessionNotifierCallback();

   EXPECT_CALL( proxy->DiagnosticSecurityLevel, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSecurityLevelType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );
   conversationImpl.diagnosticSecurityLevelNotifierCallback();
}

// Test fixture that sets up the AraComConversationManager mock
class ConversationWithConversationManager_UT
   : public Conversation_UT
{
public:
   ConversationWithConversationManager_UT()
   {
      ON_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillByDefault( Return( flatBuffer_Ptr ) );
      ON_CALL( conversationManagerMock, getInstanceMock( ::testing::Eq( flatBuffer_Ptr ) ) ).WillByDefault( ReturnRef( conversationManagerMock ) );
   }

   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                      m_flatCfgFactoryMock;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager conversationManagerMock;
};

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetConversation_Returns_Error</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetConversation return error</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetConversation_Returns_Error )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( conversationManagerMock, GetConversation ).WillOnce( Return( ara::core::Result<ara::diag::Conversation::ConversationRef>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   auto result = ara::diag::Conversation::GetConversation( meta_info );

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetAllConversations_Returns_Empty_Vector</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetAllConversations returns empty vector</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetAllConversations_Returns_Empty_Vector )
{
   EXPECT_CALL( conversationManagerMock, GetAllConversations ).WillOnce( Return( ara::core::Vector<ara::diag::Conversation::ConversationRef>{} ) );

   auto conversations = ara::diag::Conversation::GetAllConversations();

   EXPECT_TRUE( conversations.empty() );
}

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetCurrentActiveConversations_Returns_Empty_Vector</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetCurrentActiveConversations returns empty vector</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetCurrentActiveConversations_Returns_Empty_Vector )
{
   EXPECT_CALL( conversationManagerMock, GetCurrentActiveConversations ).WillOnce( Return( ara::core::Vector<ara::diag::Conversation::ConversationRef>{} ) );

   auto conversations = ara::diag::Conversation::GetCurrentActiveConversations();

   EXPECT_TRUE( conversations.empty() );
}

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetConversation</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetConversation called</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetConversation )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( conversationManagerMock, GetConversation ).WillOnce( Return( ByRef( m_conversationImpl.getConversation() ) ) );

   auto result = ara::diag::Conversation::GetConversation( meta_info );

   EXPECT_TRUE( result.HasValue() );
   EXPECT_EQ( &result.Value().get(), &m_conversationImpl.getConversation() );
}

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetAllConversations</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetAllConversations called</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetAllConversations )
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> conversations { m_conversationImpl.getConversation() };

   EXPECT_CALL( conversationManagerMock, GetAllConversations ).WillOnce( Return( conversations ) );

   auto result = ara::diag::Conversation::GetAllConversations();

   EXPECT_FALSE( result.empty() );
}

// <dt>Description</dt><dd>Conversation_AraComConversationManager_GetCurrentActiveConversations</dd>
// <dt>Expected result</dt><dd>AraComConversationManagers GetCurrentActiveConversations called</dd>
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetCurrentActiveConversations )
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> conversations { m_conversationImpl.getConversation() };

   EXPECT_CALL( conversationManagerMock, GetCurrentActiveConversations ).WillOnce( Return( conversations ) );

   auto result = ara::diag::Conversation::GetCurrentActiveConversations();

   EXPECT_FALSE( result.empty() );
}

// <dt>Description</dt><dd>Conversation_GetConversationIdentifier_connection_to_DM_lost</dd>
// <dt>Expected result</dt><dd>connection to DM lost</dd>
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_connection_to_DM_lost )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();


   ara::core::Promise<ara::diag::internal::ConversationIdentifierType> conversation_identifier_promise;

   EXPECT_CALL( proxy->ConversationIdentifier, Get ).WillOnce( Return( ByMove( conversation_identifier_promise.get_future() ) ) );

   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res_kGenericError = ara::core::Result<
      ara::diag::Conversation::ConversationIdentifierType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res = conversationImpl.getConversation().GetConversationIdentifier();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

// <dt>Description</dt><dd>Conversation_GetConversationIdentifier_brocken_promise</dd>
// <dt>Expected result</dt><dd>promise is brocken</dd>
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_brocken_promise )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   {
      ara::core::Promise<ara::diag::internal::ConversationIdentifierType> conversation_identifier_promise;
      EXPECT_CALL( proxy->ConversationIdentifier, Get ).WillOnce( Return( ByMove( conversation_identifier_promise.get_future() ) ) );
   }

   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res_broken_promise = ara::core::Result<
      ara::diag::Conversation::ConversationIdentifierType>::FromError( ara::core::future_errc::broken_promise );
   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res = conversationImpl.getConversation().GetConversationIdentifier();

   EXPECT_EQ( res.Error(), res_broken_promise.Error() );
}

// <dt>Description</dt><dd>Conversation_GetConversationIdentifier_value</dd>
// <dt>Expected result</dt><dd>a value is returned</dd>
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_value )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::ConversationIdentifierType> conversation_identifier_promise;
   ara::diag::internal::ConversationIdentifierType                     conversationIdentifier;

   conversationIdentifier.diagnosticProtocolKind  = "";
   conversationIdentifier.diagnosticServerAddress = 0;
   conversationIdentifier.testerAddress           = 0;

   conversation_identifier_promise.set_value( conversationIdentifier );
   EXPECT_CALL( proxy->ConversationIdentifier, Get ).WillOnce( Return( ByMove( conversation_identifier_promise.get_future() ) ) );

   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res = conversationImpl.getConversation().GetConversationIdentifier();

   EXPECT_EQ( res.HasValue(), true );
}

// <dt>Description</dt><dd>Conversation_GetConversationIdentifier_without_proxy</dd>
// <dt>Expected result</dt><dd>generic error</dd>
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_without_proxy )
{
   ara::diag::Conversation::Impl                                          conversationImpl( nullptr );
   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res_kGenericError = ara::core::Result<
      ara::diag::Conversation::ConversationIdentifierType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res = conversationImpl.getConversation().GetConversationIdentifier();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_SecurityLevelTypeEnum
///    :id: TS_UT_Conversation_UT_SecurityLevelTypeEnum
///    :status: accepted
///    :tests: SWS_DM_00705
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    verify that ara::diag::SecurityLevelType is defined with the values as provided by specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the value of each element with the value as specified in the requirements.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    All the elements in ara::diag::SecurityLevelType enum are defined in accordance with the values provided by specification.
///
///    Test Steps
///    ----------
///    1. Compare each enum literal with the hardcoded value as specified in requirement.
///        **Expected Result:**
///        Values are equal.
/// @endverbatim

TEST_F( Conversation_UT, Conversation_SecurityLevelTypeEnum )
{
   EXPECT_EQ( static_cast<uint8_t>( ara::diag::SecurityLevelType::kLocked ), 0x00 );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_SessionControlTypeEnum
///    :id: TS_UT_Conversation_UT_SessionControlTypeEnum
///    :status: accepted
///    :tests: SWS_DM_00706
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that literals in ara::diag::SessionControlType enum are defined with the values as provided by specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the value of each enum literal with the value as specified in the requirement.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    All the literals in ara::diag::SessionControlType enum are defined in accordance with the values provided by specification.
///
///    Test Steps
///    ----------
///
///    1. Compare each enum literal with the hardcoded value as specified in requirement.
///        **Expected Result:**
///        Values are equal.
/// @endverbatim

TEST_F( Conversation_UT, Conversation_SessionControlTypeEnum )
{
   EXPECT_EQ( static_cast<uint8_t>( ara::diag::SessionControlType::kDefaultSession ), 0x01 );
   EXPECT_EQ( static_cast<uint8_t>( ara::diag::SessionControlType::kProgrammingSession ), 0x02 );
   EXPECT_EQ( static_cast<uint8_t>( ara::diag::SessionControlType::kExtendedDiagnosticSession ), 0x03 );
   EXPECT_EQ( static_cast<uint8_t>( ara::diag::SessionControlType::kSafetySystemDiagnosticSession ), 0x04 );
}

/// This test case tests that the call back set via SetReceiveHandler can be is called.
TEST_F( Conversation_UT, Conversation_Callback_From_SetReceiveHandler_Called )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   conversationImpl.isActivityStatusSubscribed          = false;
   conversationImpl.isDiagnosticSessionSubscribed       = false;
   conversationImpl.isDiagnosticSecurityLevelSubscribed = false;

   // callable notifiers
   auto activityStatusNotifier = []( ara::diag::ActivityStatusType )
                                 {
                                 };
   auto diagnosticSessionNotifier = []( ara::diag::SessionControlType )
                                    {
                                    };
   auto diagnosticSecurityLevelNotifier = []( ara::diag::SecurityLevelType )
                                          {
                                          };

   conversationImpl.activityStatusNotifier          = activityStatusNotifier;
   conversationImpl.diagnosticSessionNotifier       = diagnosticSessionNotifier;
   conversationImpl.diagnosticSecurityLevelNotifier = diagnosticSecurityLevelNotifier;

   setConversationImplProxy( conversationImpl );
   auto                                    proxy = conversationImpl.getProxy();
   ara::diag::internal::ActivityStatusType activityStatusType;

   activityStatusType.ActivityStatus = ara::diag::internal::ActivityStatusEnumType::kActive;

   EXPECT_CALL( proxy->ActivityStatus, GetNewSamplesMock ).Times( 1 ).WillRepeatedly(
      [&activityStatusType](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::ActivityStatusType>( activityStatusType ) );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );

   EXPECT_CALL( proxy->DiagnosticSession, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSessionType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );
   EXPECT_CALL( proxy->DiagnosticSecurityLevel, GetNewSamplesMock ).WillOnce(
      [](auto lambda, auto)
   {
      lambda( std::make_unique<ara::diag::internal::DiagnosticSecurityLevelType>() );

      return ara::core::Result<size_t>::FromValue( 1U );
   }
      );
   m_activityHandler();
   m_sessionHandler();
   m_securityHandler();
}
