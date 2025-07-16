/// @file
/// @copyright 2020 Robert Bosch GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONVERSATIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONVERSATIONIMPL_H_

#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

#include <ara/diag/conversation.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>

namespace ara {

namespace diag {

// Forward declaration
namespace internal {

namespace proxy {

class DiagnosticConversationProxy;

}

}
// Forward declaration end

//! Implementation class for ara::diag::Conversation interface (PIMPL pattern).
class Conversation::Impl
{
public:
   // RULECHECKER_comment(1,1, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using ActivityStatusNotifier = std::function<void ( ara::diag::ActivityStatusType )>;
   // RULECHECKER_comment(1,1, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using DiagnosticSessionNotifier = std::function<void ( ara::diag::SessionControlType )>;
   // RULECHECKER_comment(1,1, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using DiagnosticSecurityLevelNotifier = std::function<void ( ara::diag::SecurityLevelType )>;

   //! ctor
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   Impl( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr );

   //! dtor
   virtual ~Impl();

   //! Method that returns the Conversation interface object represented by this implementation instance.
   Conversation& getConversation();

   //! Setter method for the ara::com conversation proxy.
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setProxy( std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy );

   //! Getter method for the ara::com conversation proxy.
   ara::diag::internal::proxy::DiagnosticConversationProxy* getProxy() const;

   //! Implementation method for ara::diag::Conversation::GetActivityStatus().
   ara::core::Result<ara::diag::ActivityStatusType> implGetActivityStatus() const;

   //! Implementation method for ara::diag::Conversation::SetActivityNotifier().
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> implSetActivityNotifier( ActivityStatusNotifier notifier );

   //! Implementation method for ara::diag::Conversation::GetDiagnosticSession().
   ara::core::Result<ara::diag::SessionControlType> implGetDiagnosticSession() const;

   //! Implementation method for ara::diag::Conversation::SetDiagnosticSessionNotifier().
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> implSetDiagnosticSessionNotifier( DiagnosticSessionNotifier notifier );

   //! Implementation method for ara::diag::Conversation::GetDiagnosticSecurityLevel().
   ara::core::Result<ara::diag::SecurityLevelType> implGetDiagnosticSecurityLevel() const;

   //! Implementation method for ara::diag::Conversation::SetSecurityLevelNotifier().
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> implSetSecurityLevelNotifier( DiagnosticSecurityLevelNotifier notifier );

   //! Implementation method for ara::diag::Conversation::GetConversationIdentifier().
   ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> implGetConversationIdentifier() const;

   //! Implementation method for ara::diag::Conversation::GetDiagnosticSecurityLevelShortName().
   ara::core::Result<ara::core::StringView> implGetDiagnosticSecurityLevelShortName( SecurityLevelType securityLevel ) const;

   //! Implementation method for ara::diag::Conversation::GetDiagnosticSessionShortName().
   ara::core::Result<ara::core::StringView> implGetDiagnosticSessionShortName( SessionControlType session ) const;

private:
   std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> proxy;
   bool                                                                     isActivityStatusSubscribed;
   void activityStatusNotifierCallback() const;

   ActivityStatusNotifier activityStatusNotifier;
   bool                   isDiagnosticSessionSubscribed;
   void diagnosticSessionNotifierCallback() const;

   DiagnosticSessionNotifier diagnosticSessionNotifier;
   bool                      isDiagnosticSecurityLevelSubscribed;
   void diagnosticSecurityLevelNotifierCallback() const;

   DiagnosticSecurityLevelNotifier diagnosticSecurityLevelNotifier;
   ara::core::Result<void> registerActivityStatusCallback();
   ara::core::Result<void> registerDiagnosticSessionCallback();
   ara::core::Result<void> registerDiagnosticSecurityLevelCallback();

   Impl() = delete;

   Impl( const Impl& ) = delete;             // non construction-copyable

   Impl& operator=( const Impl& ) = delete;  // non copyable

   Impl( Impl&& ) = delete;

   Impl& operator=( Impl&& ) = delete;

   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> m_flatBufferPtr;

   /// @brief API endpoint for the application code.
   ///
   /// This needs to be the last member of the class so that it gets constructed
   /// last because its constructor gets a back-reference to \c this.
   Conversation interfaceObj;
};

} // namespace diag

} // namespace ara

#endif // include protection
