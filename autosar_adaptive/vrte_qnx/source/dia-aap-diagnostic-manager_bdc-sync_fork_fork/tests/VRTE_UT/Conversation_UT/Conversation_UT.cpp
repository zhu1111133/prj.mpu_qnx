//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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

namespace {

const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT
///    :id: Conversation_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * Conversation::Impl::Impl( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameter, it just initializes some members, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * Conversation& Conversation::Impl::getConversation()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void Conversation::Impl::setProxy( std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just moves it and calls other internal methods, therefore equivalence
///              classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::diag::internal::proxy::DiagnosticConversationProxy* Conversation::Impl::getProxy() const
///         *Test techniques rationale:*
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<ara::diag::ActivityStatusType> Conversation::Impl::implGetActivityStatus() const
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_GetActivityStatus_status_is_Inactive
///            * nullptr: Conversation_GetActivityStatus_without_proxy
///         * Input: futureStatus[ara::core::future_status]
///            * kReady: Conversation_GetActivityStatus_status_is_active
///            * kTimeout: Conversation_GetActivityStatus_connection_to_DM_lost
///         * Input: activityStatusAraComResult.HasValue()[bool]
///            * true: Conversation_GetActivityStatus_status_is_active
///            * false: Conversation_GetActivityStatus_broken_promise
///         * Input: activityStatusAraComResult.Value().ActivityStatus[ara::diag::internal::ActivityStatusEnumType]
///            * kActive: Conversation_GetActivityStatus_status_is_active
///            * kInactive: Conversation_GetActivityStatus_status_is_Inactive
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void Conversation::Impl::activityStatusNotifierCallback() const
///         * Input: result.HasValue()[bool]
///            * true: Conversation_FieldNotifierCallbacks_local_notifiers_ara_callable
///            * false: Conversation_FieldNotifierCallbacks_return_error
///         * Input: localActivityStatusNotifier[ActivityStatusNotifier]
///            * Valid: Conversation_Callback_From_SetReceiveHandler_Called
///            * nullptr: Conversation_FieldNotifierCallbacks_notifier_is_not_callable
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> Conversation::Impl::implSetActivityNotifier( ActivityStatusNotifier notifier )
///         * Input: notifier[ActivityStatusNotifier]
///            * Any: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_without_proxy
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::diag::SessionControlType> Conversation::Impl::implGetDiagnosticSession() const
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_GetDiagnosticSession_value
///            * nullptr: Conversation_GetDiagnosticSession_without_proxy
///         * Input: futureStatus[ara::core::future_status]
///            * kReady: Conversation_GetDiagnosticSession_value
///            * kTimeout: Conversation_GetDiagnosticSession_connection_to_DM_lost
///         * Input: diagnosticSessionAraComResult.HasValue()[bool]
///            * true: Conversation_GetDiagnosticSession_value
///            * false: Conversation_GetDiagnosticSession_broken_promise
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void Conversation::Impl::diagnosticSessionNotifierCallback() const
///         * Input: result.HasValue()[bool]
///            * true: Conversation_FieldNotifierCallbacks_local_notifiers_ara_callable
///            * false: Conversation_FieldNotifierCallbacks_return_error
///         * Input: localDiagnosticSessionNotifier[DiagnosticSessionNotifier]
///            * Valid: Conversation_Callback_From_SetReceiveHandler_Called
///            * nullptr: Conversation_FieldNotifierCallbacks_notifier_is_not_callable
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> Conversation::Impl::implSetDiagnosticSessionNotifier( DiagnosticSessionNotifier notifier )
///         * Input: notifier[DiagnosticSessionNotifier]
///            * Any: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_without_proxy
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::diag::SecurityLevelType> Conversation::Impl::implGetDiagnosticSecurityLevel() const
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_GetDiagnosticSecurityLevel_value
///            * nullptr: Conversation_GetDiagnosticSecurityLevel_without_proxy
///         * Input: futureStatus[ara::core::future_status]
///            * kReady: Conversation_GetDiagnosticSecurityLevel_value
///            * kTimeout: Conversation_GetDiagnosticSecurityLevel_connection_to_DM_lost
///         * Input: diagnosticSecurityLevelAraComResult.HasValue()[bool]
///            * true: Conversation_GetDiagnosticSecurityLevel_value
///            * false: Conversation_GetDiagnosticSecurityLevel_broken_promise
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::core::StringView> Conversation::Impl::implGetDiagnosticSecurityLevelShortName( SecurityLevelType securityLevel ) const
///         * Input: securityLevel[ara::diag::SecurityLevelType]
///            * kLocked: Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument
///            * Configured: Conversation_GetDiagnosticSecurityLevel_ShortName
///            * NotConfigured: Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid
///         * Input: m_flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: Conversation_GetDiagnosticSecurityLevel_ShortName
///            * nullptr: Conversation_GetDiagnosticSecurityLevelShortName_m_flatBufferPt_nullptr
///         * Input: m_flatBufferPtr->securityLevels()[flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*>]
///            * Empty: Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevels_Empty
///            * NonEmpty: Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevels_multipleObjects
///         * Input: shortName[const flatbuffers::String*]
///            * Valid: Conversation_GetDiagnosticSecurityLevel_ShortName
///            * nullptr: Conversation_GetDiagnosticSecurityLevel_ShortName_nullptr
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::core::StringView> Conversation::Impl::implGetDiagnosticSessionShortName( SessionControlType session ) const
///         * Input: session[ara::diag::SessionControlType]
///            * Configured: Conversation_GetDiagnosticSessionShortName
///            * NotConfigured: Conversation_GetDiagnosticSessionShortName_kInvalidArgument
///         * Input: m_flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: Conversation_GetDiagnosticSessionShortName
///            * nullptr: Conversation_GetDiagnosticSessionShortName_m_flatBufferPtr_nullptr
///         * Input: m_flatBufferPtr->sessions()[flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*>]
///            * Empty: Conversation_GetDiagnosticSessionShortName_Sessions_Empty
///            * NonEmpty: Conversation_GetDiagnosticSessionShortName_Sessions_multipleObjects
///         * Input: shortName[const flatbuffers::String*]
///            * Valid: Conversation_GetDiagnosticSessionShortName
///            * nullptr: Conversation_GetDiagnosticSessionShortName_nullptr
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void Conversation::Impl::diagnosticSecurityLevelNotifierCallback() const
///         * Input: result.HasValue()[bool]
///            * true: Conversation_FieldNotifierCallbacks_local_notifiers_ara_callable
///            * false: Conversation_FieldNotifierCallbacks_return_error
///         * Input: localDiagnosticSecurityLevelNotifier[DiagnosticSecurityLevelNotifier]
///            * Valid: Conversation_Callback_From_SetReceiveHandler_Called
///            * nullptr: Conversation_FieldNotifierCallbacks_notifier_is_not_callable
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> Conversation::Impl::implSetSecurityLevelNotifier( DiagnosticSecurityLevelNotifier notifier )
///         * Input: notifier[DiagnosticSecurityLevelNotifier]
///            * Any: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_without_proxy
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::diag::ConversationIdentifierType> Conversation::Impl::implGetConversationIdentifier() const
///         * Input: proxy[std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy>]
///            * Valid: Conversation_GetConversationIdentifier_value
///            * nullptr: Conversation_GetConversationIdentifier_without_proxy
///         * Input: futureStatus[ara::core::future_status]
///            * kReady: Conversation_GetConversationIdentifier_value
///            * kTimeout: Conversation_GetConversationIdentifier_connection_to_DM_lost
///         * Input: conversationIdentifierAraComResult.HasValue()[bool]
///            * true: Conversation_GetConversationIdentifier_value
///            * false: Conversation_GetConversationIdentifier_broken_promise
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<void> Conversation::Impl::registerActivityStatusCallback()
///         * Input: activityStatusNotifier[ActivityStatusNotifier]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_notifiers_are_not_callable
///         * Input: isActivityStatusSubscribed[bool]
///            * true: Conversation_implSetFieldNotifier_notifiers_are_callable_and_subscribed
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy->ActivityStatus.SetReceiveHandler().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_return_error
///         * Input: proxy->ActivityStatus.Subscribe().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetSubscribe_return_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> Conversation::Impl::registerDiagnosticSessionCallback()
///         * Input: diagnosticSessionNotifier[DiagnosticSessionNotifier]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_notifiers_are_not_callable
///         * Input: isDiagnosticSessionSubscribed[bool]
///            * true: Conversation_implSetFieldNotifier_notifiers_are_callable_and_subscribed
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy->DiagnosticSession.SetReceiveHandler().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_return_error
///         * Input: proxy->DiagnosticSession.Subscribe().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetSubscribe_return_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> Conversation::Impl::registerDiagnosticSecurityLevelCallback()
///         * Input: diagnosticSecurityLevelNotifier[DiagnosticSecurityLevelNotifier]
///            * Valid: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * nullptr: Conversation_implSetFieldNotifiers_notifiers_are_not_callable
///         * Input: isDiagnosticSecurityLevelSubscribed[bool]
///            * true: Conversation_implSetFieldNotifier_notifiers_are_callable_and_subscribed
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///         * Input: proxy->DiagnosticSecurityLevel.SetReceiveHandler().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetReceiveHandler_return_error
///         * Input: proxy->DiagnosticSecurityLevel.Subscribe().HasValue()[bool]
///            * true: Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///            * false: Conversation_implSetFieldNotifier_SetSubscribe_return_error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<Conversation::ConversationRef> Conversation::GetConversation( const ara::diag::MetaInfo& metaInfo )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just forwards it to other external unit, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Vector<Conversation::ConversationRef> Conversation::GetAllConversations()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Vector<Conversation::ConversationRef> Conversation::GetCurrentActiveConversations()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///@endverbatim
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

/// Check that we get an error if GetActivityStatus() is called when the connection to the DM daemon was lost.
///
/// Test Methods:
/// test_interface, test_equi_class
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

/// Check that GetActivityStatus() returns an error when the daemon's reply contains an error.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetActivityStatus_broken_promise )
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

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetActivityStatus_status_is_active
///    :id: TS_UT_Conversation_UT_Conversation_GetActivityStatus_status_is_active
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00694, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetActivityStatus returns kActive when the conversation is active.
///
///    Procedure
///    ~~~~~~~~~
///
///    Get a Conversation object and call the GetActivityStatus API on it.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kActive is returned.
///
///    Test Steps
///    ----------
///
///    1. Get a Conversation object and instruct the proxy mock to return kActive.
///    2. Call GetActivityStatus API and verify that kActive is received.
/// @endverbatim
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

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetActivityStatus_status_is_Inactive
///    :id: TS_UT_Conversation_UT_Conversation_GetActivityStatus_status_is_Inactive
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00694, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetActivityStatus returns kInactive when the conversation is inactive.
///
///    Procedure
///    ~~~~~~~~~
///
///    Get a Conversation object and call the GetActivityStatus API on it.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kInactive is returned.
///
///    Test Steps
///    ----------
///
///    1. Get a Conversation object and instruct the proxy mock to return kInactive.
///    2. Call GetActivityStatus API and verify that kInactive is received.
/// @endverbatim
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

/// Check that GetActivityStatus() returns an error when the ara::com proxy is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetActivityStatus_without_proxy )
{
   ara::diag::Conversation::Impl                    conversationImpl( nullptr );
   ara::core::Result<ara::diag::ActivityStatusType> res_kGenericError =
      ara::core::Result<ara::diag::ActivityStatusType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::ActivityStatusType> res = conversationImpl.getConversation().GetActivityStatus();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// Check that we get an error if GetDiagnosticSession() is called when the connection to the DM daemon was lost.
///
/// Test Methods:
/// test_interface, test_equi_class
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

/// Check that GetDiagnosticSession() returns an error when the daemon's reply contains an error.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_broken_promise )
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

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSession_value
///    :id: TS_UT_Conversation_UT_Conversation_GetDiagnosticSession_value
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00696, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDiagnosticSession returns the current diagnostic session of the active conversation.
///
///    Procedure
///    ~~~~~~~~~
///
///    Get a Conversation object and call the GetDiagnosticSession API on it.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the Default session id is returned.
///
///    Test Steps
///    ----------
///
///    1. Get a Conversation object and instruct the proxy mock to return the Default session id.
///    2. Call GetDiagnosticSession API and verify that the expected value is received.
/// @endverbatim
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

/// Check that GetDiagnosticSession() returns an error when the ara::com proxy is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSession_without_proxy )
{
   ara::diag::Conversation::Impl                    conversationImpl( nullptr );
   ara::core::Result<ara::diag::SessionControlType> res_kGenericError = ara::core::Result<ara::diag::SessionControlType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SessionControlType> res               = conversationImpl.getConversation().GetDiagnosticSession();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// Check that we get an error if GetDiagnosticSecurityLevel() is called when the connection to the DM daemon was lost.
///
/// Test Methods:
/// test_interface, test_equi_class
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

/// Check that GetDiagnosticSecurityLevel() returns an error when the daemon's reply contains an error.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_broken_promise )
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

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevel_value
///    :id: TS_UT_Conversation_UT_Conversation_GetDiagnosticSecurityLevel_value
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00698, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetDiagnosticSecurityLevel returns the current diagnostic SecurityLevel of the active conversation.
///
///    Procedure
///    ~~~~~~~~~
///
///    Get a Conversation object and call the GetDiagnosticSecurityLevel API on it.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the expected security level is returned.
///
///    Test Steps
///    ----------
///
///    1. Get a Conversation object and instruct the proxy mock to return a security level.
///    2. Call GetDiagnosticSecurityLevel API and verify that the expected value is received.
/// @endverbatim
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

/// Check that GetDiagnosticSecurityLevel() returns an error when the ara::com proxy is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_without_proxy )
{
   ara::diag::Conversation::Impl                   conversationImpl( nullptr );
   ara::core::Result<ara::diag::SecurityLevelType> res_kGenericError = ara::core::Result<ara::diag::SecurityLevelType>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::diag::SecurityLevelType> res               = conversationImpl.getConversation().GetDiagnosticSecurityLevel();

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// Check that GetDiagnosticSecurityLevelShortName() returns an error when the flatBuffer configuration is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_m_flatBufferPt_nullptr )
{
   m_conversationImpl.m_flatBufferPtr = nullptr;
   ara::core::Result<ara::core::StringView> res_kGenericError = ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::core::StringView> res               = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( ara::diag::SecurityLevelType::kLocked );

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// Check that GetDiagnosticSecurityLevelShortName() returns an error when no security levels are configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevels_Empty )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec {};

   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).Times( 0U );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, shortName() ).Times( 0U );
   ara::core::Result<ara::core::StringView> res { m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1U ) ) };

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// Check that GetDiagnosticSecurityLevelShortName() returns an error when multiple security levels are configured but the requested one has a nullptr shortName.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevels_multipleObjects )
{
   LIBARADIAGFlatBuffer::SecurityLevel securityLevelObj1 {}, securityLevelObj2 {};

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec {};

   securityLevelVec.push_back( &securityLevelObj1 );
   securityLevelVec.push_back( &securityLevelObj2 );

   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 1U ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, shortName() ).WillOnce( Return( nullptr ) );

   ara::core::Result<ara::core::StringView> res { m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1U ) ) };

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument
///    :id: TS_UT_Conversation_UT_Conversation_GetDiagnosticSecurityLevelShortName_kInvalidArgument
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_AUTOSAR_DIAGNOSTICS_EXT_00007, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an error code 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Security Level kLocked(0x00).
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

/// Check that GetDiagnosticSecurityLevelShortName() returns an error when the security level does not have a shortName configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_ShortName_nullptr )
{
   LIBARADIAGFlatBuffer::SecurityLevel                                            securityLevelObj;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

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
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00708, [[tr_link_pubif_testspec()]]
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
///    Set expectations on the mocked configuration object to return correct DiagnosticSecurityLevel name for a SecurityLevel id. Verify that the API reads and returns the name correctly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The DiagnosticSecurityLevel name returned by the API should be same as the name provided by the configuration mock object.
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
///        Returned security level name is same as provided in step 2.
///
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetDiagnosticSecurityLevel_ShortName )
{
   LIBARADIAGFlatBuffer::SecurityLevel                                            securityLevelObj;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   securityLevelVec.push_back( &securityLevelObj );
   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 1 ) );
   LIBARADIAGFlatBuffer::flatbuffer::String securityLevelName( "SECA_LEV_1" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, shortName() ).WillOnce( Return( &securityLevelName ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1 ) );

   EXPECT_EQ( res.Value(), static_cast<ara::core::StringView>( securityLevelName.str() ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid
///    :id: TS_UT_Conversation_UT_GetDiagnosticSecurityLevelShortName_SecurityLevel_invalid
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_AUTOSAR_DIAGNOSTICS_EXT_00008, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that an error code 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Security Level which is not existing / configured.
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
   LIBARADIAGFlatBuffer::SecurityLevel                                            securityLevelObj;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::SecurityLevel*> securityLevelVec;

   LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock = std::make_shared<LIBARADIAGFlatBuffer::SecurityLevelMock>();
   securityLevelVec.push_back( &securityLevelObj );
   flatBuffer_Ptr->SecurityVec_ptr = &securityLevelVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::SecurityLevel::m_securityLevelMock, value() ).WillOnce( Return( 2 ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSecurityLevelShortName( static_cast<ara::diag::SecurityLevelType>( 1 ) );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// Check that GetDiagnosticSessionShortName() returns an error when no sessions are configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_Sessions_Empty )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*> SessionVec {};

   flatBuffer_Ptr->SessionVec_ptr               = &SessionVec;
   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).Times( 0U );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).Times( 0U );
   ara::core::Result<ara::core::StringView> res { m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession ) };

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// Check that GetDiagnosticSessionShortName() returns an error when the flatBuffer configuration is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_m_flatBufferPtr_nullptr )
{
   ara::diag::Conversation::Impl            conversationImpl( nullptr );
   ara::core::Result<ara::core::StringView> res_kGenericError = ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   ara::core::Result<ara::core::StringView> res               = conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res.Error(), res_kGenericError.Error() );
}

/// Check that GetDiagnosticSecurityLevelShortName() returns an error when the requested session does not have a shortName configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_nullptr )
{
   LIBARADIAGFlatBuffer::Session SessionObj;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( nullptr ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// Check that GetDiagnosticSessionShortName() returns an error when multiple sessions are configured but the requested one has a nullptr shortName.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetDiagnosticSessionShortName_Sessions_multipleObjects )
{
   LIBARADIAGFlatBuffer::Session SessionObj1, SessionObj2;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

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
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00707, [[tr_link_pubif_testspec()]]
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
   LIBARADIAGFlatBuffer::Session                                            SessionObj;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 1 ) );
   LIBARADIAGFlatBuffer::flatbuffer::String sessionShortName( "Default" );

   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, shortName() ).WillOnce( Return( &sessionShortName ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, static_cast<ara::core::StringView>( sessionShortName.str() ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetDiagnosticSessionShortName_kInvalidArgument
///    :id: TS_UT_Conversation_UT_GetDiagnosticSessionShortName_kInvalidArgument
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_AUTOSAR_DIAGNOSTICS_EXT_00009, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an error code 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSessionShortName is called from application with Session Level which is not existing / configured.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set expectation on flat config mock object to return an invalid id. Thus, no configured session shall be found and error shall be returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Call to GetDiagnosticSessionShortName() returns error code 'kInvalidArgument' (105).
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
   LIBARADIAGFlatBuffer::Session                                            SessionObj;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Session*> SessionVec;

   LIBARADIAGFlatBuffer::Session::m_SessionMock = std::make_shared<LIBARADIAGFlatBuffer::SessionMock>();
   SessionVec.push_back( &SessionObj );
   flatBuffer_Ptr->SessionVec_ptr = &SessionVec;
   EXPECT_CALL( *LIBARADIAGFlatBuffer::Session::m_SessionMock, id() ).WillOnce( Return( 5 ) );
   ara::core::Result<ara::core::StringView> res = m_conversationImpl.getConversation().GetDiagnosticSessionShortName( ara::diag::SessionControlType::kDefaultSession );

   EXPECT_EQ( res, ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///    :id: TS_UT_Conversation_UT_Conversation_implSetFieldNotifier_SetReceiveHandler_and_Subscribe
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00695, SWS_DM_00697, SWS_DM_00699, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that notifier functions can be successfully registered for SecurityLevel/DiagnosticSession/ActivityStatus changes.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetActivityNotifier, SetDiagnosticSessionNotifier, SetSecurityLevelNotifier APIs on a conversation object and verify that the
///    notifier functions are successfully registered.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that all APIs return success and the received notifiers are registered.
///
///    Test Steps
///    ----------
///
///    1. Set expectation on the ara::com proxy mock to return success when registering to receive updates for the according fields.
///        **Expected Result:**
///        Expectation is fulfilled.
///    2. Call the SetActivityNotifier(), SetDiagnosticSessionNotifier(), SetSecurityLevelNotifier() APIs.
///        **Expected Result:**
///        Success.
/// @endverbatim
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

   EXPECT_TRUE( conversation.get().SetActivityNotifier( activityStatusCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback ).HasValue() );

   EXPECT_TRUE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_implSetFieldNotifier_SetReceiveHandler_return_error
///    :id: TS_UT_Conversation_UT_Conversation_implSetFieldNotifier_SetReceiveHandler_return_error
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00695, SWS_DM_00697, SWS_DM_00699, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetActivityNotifier, SetDiagnosticSessionNotifier, SetSecurityLevelNotifier APIs return an error when the notifier functions
///    could not be registered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call SetActivityNotifier, SetDiagnosticSessionNotifier, SetSecurityLevelNotifier APIs on a conversation object and verify that they
///    can return an error when something goes wrong.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that all APIs return error and the received notifiers are not registered.
///
///    Test Steps
///    ----------
///
///    1. Set expectation on the ara::com proxy mock to return error when trying to register for receiving updates on the according fields.
///        **Expected Result:**
///        Expectation is fulfilled.
///    2. Call the SetActivityNotifier(), SetDiagnosticSessionNotifier(), SetSecurityLevelNotifier() APIs.
///        **Expected Result:**
///        Error.
/// @endverbatim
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

   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetActivityNotifier( activityStatusCallback ).Error() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback ).Error() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback ).Error() );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// Check that SetActivityNotifier, SetDiagnosticSessionNotifier and SetSecurityLevelNotifier return an error when we can set a receive handler on the proxy but we cannot subscribe.
///
/// Test Methods:
/// test_interface, test_equi_class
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

   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetActivityNotifier( activityStatusCallback ).Error() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback ).Error() );
   EXPECT_EQ( ara::diag::DiagErrc::kGenericError, conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback ).Error() );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// Check that SetActivityNotifier, SetDiagnosticSessionNotifier and SetSecurityLevelNotifier do not change the subscription status and return success when the notifier functions are already registered.
///
/// Test Methods:
/// test_interface, test_equi_class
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

   EXPECT_TRUE( conversation.get().SetActivityNotifier( activityStatusCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback ).HasValue() );

   EXPECT_TRUE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_TRUE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// Check that SetActivityNotifier, SetDiagnosticSessionNotifier and SetSecurityLevelNotifier unregister the notifier functions when they are called with a nullptr.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_implSetFieldNotifiers_notifiers_are_not_callable )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   // preconditions
   conversationImpl.isActivityStatusSubscribed          = true;
   conversationImpl.isDiagnosticSessionSubscribed       = true;
   conversationImpl.isDiagnosticSecurityLevelSubscribed = true;

   ara::diag::Conversation::ConversationRef conversation = conversationImpl.getConversation();

   EXPECT_TRUE( conversation.get().SetActivityNotifier( nullptr ).HasValue() );
   EXPECT_TRUE( conversation.get().SetDiagnosticSessionNotifier( nullptr ).HasValue() );
   EXPECT_TRUE( conversation.get().SetSecurityLevelNotifier( nullptr ).HasValue() );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// Check that SetActivityNotifier, SetDiagnosticSessionNotifier and SetSecurityLevelNotifier simply return success when the ara::com proxy is nullptr.
///
/// Test Methods:
/// test_interface, test_equi_class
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

   EXPECT_TRUE( conversation.get().SetActivityNotifier( activityStatusCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetDiagnosticSessionNotifier( diagSessionCallback ).HasValue() );
   EXPECT_TRUE( conversation.get().SetSecurityLevelNotifier( diagSecLvlCallback ).HasValue() );

   EXPECT_FALSE( conversationImpl.isActivityStatusSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSessionSubscribed );
   EXPECT_FALSE( conversationImpl.isDiagnosticSecurityLevelSubscribed );
}

/// Test field notifier callbacks when the registered notifiers are not callable.
///
/// Test Methods:
/// test_equi_class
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

/// Test notifier callbacks when there is an error on getting the new value of the according field.
///
/// Test Methods:
/// test_equi_class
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

/// Test notifier callbacks when no error is detected and the registered notifiers are successfully called.
///
/// Test Methods:
/// test_equi_class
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

/// Verify that the callbacks set via SetReceiveHandler can be called.
///
/// Test Methods:
/// test_equi_class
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

/// Check that we get an error if GetConversationIdentifier() is called when the connection to the DM daemon was lost.
///
/// Test Methods:
/// test_interface, test_equi_class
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

/// Check that GetConversationIdentifier() returns an error when the daemon's reply contains an error.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_broken_promise )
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

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: Conversation_UT::Conversation_GetConversationIdentifier_value
///    :id: TS_UT_Conversation_UT_Conversation_GetConversationIdentifier_value
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00693, SWS_DM_00700, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetConversationIdentifier returns the current identification properties of the active conversation.
///
///    Procedure
///    ~~~~~~~~~
///
///    Get a Conversation object and call the GetConversationIdentifier API on it.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the expected conversation identification properties are returned.
///
///    Test Steps
///    ----------
///
///    1. Get a Conversation object and instruct the proxy mock to return some properties for that conversation.
///    2. Call GetConversationIdentifier API and verify that the expected values are received.
/// @endverbatim
TEST_F( Conversation_UT, Conversation_GetConversationIdentifier_value )
{
   ara::diag::Conversation::Impl conversationImpl( nullptr );

   setConversationImplProxy( conversationImpl );
   auto proxy = conversationImpl.getProxy();

   ara::core::Promise<ara::diag::internal::ConversationIdentifierType> conversation_identifier_promise;
   ara::diag::internal::ConversationIdentifierType                     conversationIdentifier;

   conversationIdentifier.diagnosticProtocolKind  = "UDS";
   conversationIdentifier.diagnosticServerAddress = 0x747U;
   conversationIdentifier.testerAddress           = 0x787U;

   conversation_identifier_promise.set_value( conversationIdentifier );
   EXPECT_CALL( proxy->ConversationIdentifier, Get ).WillOnce( Return( ByMove( conversation_identifier_promise.get_future() ) ) );

   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> res = conversationImpl.getConversation().GetConversationIdentifier();

   EXPECT_TRUE( res.HasValue() );
   EXPECT_EQ( conversationIdentifier.diagnosticProtocolKind, res.Value().diagnosticProtocolKind );
   EXPECT_EQ( conversationIdentifier.diagnosticServerAddress, res.Value().diagnosticServerAddress );
   EXPECT_EQ( conversationIdentifier.testerAddress, res.Value().testerAddress );
}

/// Check that GetConversationIdentifier() returns an error when the ara::com proxy is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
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
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00705, [[tr_link_pubif_testspec()]]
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
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00706, [[tr_link_pubif_testspec()]]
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

   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                      m_flatCfgFactoryMock {};
   bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager conversationManagerMock {};
};

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetConversation_Returns_Error
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetConversation_Returns_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00692, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetConversation returns an error when the conversation with the given MetaInfo could not be retrieved.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetConversation API with a specific MetaInfo.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kGenericError is returned by GetConversation API.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return an error when GetConversation() is called.
///    2. Call GetConversation API and verify that kGenericError is received.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetConversation_Returns_Error )
{
   ara::diag::MetaInfo meta_info { metaInfo };

   EXPECT_CALL( conversationManagerMock, GetConversation ).WillOnce( Return( ara::core::Result<ara::diag::Conversation::ConversationRef>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   auto result { ara::diag::Conversation::GetConversation( meta_info ) };

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetAllConversations_Returns_Empty_Vector
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetAllConversations_Returns_Empty_Vector
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00782, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetAllConversations can return an empty vector when no conversations exist.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetAllConversations API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that an empty vector is returned.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return a empty vector when GetAllConversations() is called.
///    2. Call GetAllConversations API and verify that an empty vector is received.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetAllConversations_Returns_Empty_Vector )
{
   EXPECT_CALL( conversationManagerMock, GetAllConversations ).WillOnce( Return( ara::core::Vector<ara::diag::Conversation::ConversationRef>{} ) );

   auto conversations { ara::diag::Conversation::GetAllConversations() };

   EXPECT_TRUE( conversations.empty() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetCurrentActiveConversations_Returns_Empty_Vector
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetCurrentActiveConversations_Returns_Empty_Vector
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00783, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetCurrentActiveConversations can return an empty vector when no active conversations exist.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetCurrentActiveConversations API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that an empty vector is returned.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return a empty vector when GetCurrentActiveConversations() is called.
///    2. Call GetCurrentActiveConversations API and verify that an empty vector is received.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetCurrentActiveConversations_Returns_Empty_Vector )
{
   EXPECT_CALL( conversationManagerMock, GetCurrentActiveConversations ).WillOnce( Return( ara::core::Vector<ara::diag::Conversation::ConversationRef>{} ) );

   auto conversations { ara::diag::Conversation::GetCurrentActiveConversations() };

   EXPECT_TRUE( conversations.empty() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetConversation
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetConversation
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00692, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetConversation returns the conversation object matching the provided MetaInfo.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetConversation API with a specific MetaInfo.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the proper conversation object is returned by GetConversation API.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return a valid conversation object.
///    2. Call GetConversation API and verify that it returns the object from the previous step.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetConversation )
{
   ara::diag::MetaInfo meta_info { metaInfo };

   EXPECT_CALL( conversationManagerMock, GetConversation ).WillOnce( Return( ByRef( m_conversationImpl.getConversation() ) ) );

   auto result { ara::diag::Conversation::GetConversation( meta_info ) };

   EXPECT_TRUE( result.HasValue() );
   EXPECT_EQ( &result.Value().get(), &m_conversationImpl.getConversation() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetAllConversations
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetAllConversations
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00782, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetAllConversations returns a vector containing all existing conversations.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetAllConversations API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a vector containing the expected conversations is received.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return a non empty vector when GetAllConversations() is called.
///    2. Call GetAllConversations API and verify that a vector containing the expected conversations is received.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetAllConversations )
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> conversations { m_conversationImpl.getConversation() };

   EXPECT_CALL( conversationManagerMock, GetAllConversations ).WillOnce( Return( conversations ) );

   auto result { ara::diag::Conversation::GetAllConversations() };

   EXPECT_FALSE( result.empty() );
   EXPECT_EQ( &result.at( 0U ).get(), &conversations.at( 0U ).get() );
}

/// @verbatim embed:rst:leading-slashes
///.. test_spec:: ConversationWithConversationManager_UT::Conversation_AraComConversationManager_GetCurrentActiveConversations
///    :id: TS_UT_ConversationWithConversationManager_UT_Conversation_AraComConversationManager_GetCurrentActiveConversations
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00693, SWS_DM_00783, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetCurrentActiveConversations returns a vector containing all active conversations.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the GetCurrentActiveConversations API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a vector containing the expected active conversations is received.
///
///    Test Steps
///    ----------
///
///    1. Instruct the conversation manager mock to return a non empty vector when GetCurrentActiveConversations() is called.
///    2. Call GetCurrentActiveConversations API and verify that a vector containing the expected active conversations is received.
/// @endverbatim
TEST_F( ConversationWithConversationManager_UT, Conversation_AraComConversationManager_GetCurrentActiveConversations )
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> conversations { m_conversationImpl.getConversation() };

   EXPECT_CALL( conversationManagerMock, GetCurrentActiveConversations ).WillOnce( Return( conversations ) );

   auto result { ara::diag::Conversation::GetCurrentActiveConversations() };

   EXPECT_FALSE( result.empty() );
   EXPECT_EQ( &result.at( 0U ).get(), &conversations.at( 0U ).get() );
}
