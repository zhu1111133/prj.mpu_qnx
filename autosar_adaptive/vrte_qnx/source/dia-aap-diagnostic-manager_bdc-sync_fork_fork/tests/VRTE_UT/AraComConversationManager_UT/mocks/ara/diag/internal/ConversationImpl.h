/// @file
/// @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONVERSATIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONVERSATIONIMPL_H_

#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

#include <ara/diag/conversation.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>
#include <ara/diag/diag_error_domain.h>

#include <mock_delegatee.h>

namespace ara {

namespace diag {

// Forward declaration
namespace internal {

namespace proxy {

class DiagnosticConversationProxy;

}

}
// Forward declaration end

/// This Helper helps the mock `Conversation::Impl` below to mock constructor and destructor
class ConversationImplMockHelper
   : public MockDelegatee<ConversationImplMockHelper>
{
public:
   static inline const char* GetMockName()
   {
      return "ConversationImplMockHelper";
   }

   static ConversationImplMockHelper& GetDelegatee()
   {
      return MockDelegatee<ConversationImplMockHelper>::GetDelegatee();
   }

   MOCK_METHOD( void, ctor, ( Conversation::Impl&, std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr ) );
   MOCK_METHOD( void, dtor, ( Conversation::Impl& ) );
};


/// Mock for `Conversation::Impl`
class Conversation::Impl
{
public:
   //! ctor
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   Impl( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
      : interfaceObj{ *this }
   {
      ON_CALL( *this, getConversation ).WillByDefault( ::testing::ReturnRef( interfaceObj ) );
      ON_CALL( *this, implGetActivityStatus ).WillByDefault( ::testing::Return( ara::diag::ActivityStatusType::kInactive ) );
      ConversationImplMockHelper::GetDelegatee().ctor( *this, f_flatBufferPtr );
   }

   virtual ~Impl()
   {
   }

   //! Method that returns the Conversation interface object represented by this implementation instance.
   MOCK_METHOD( Conversation&, getConversation, ( ) );

   //! Setter method for the ara::com conversation proxy.
   MOCK_METHOD( void, setProxy, ( std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy ) );

   //! Implementation method for ara::diag::Conversation::GetActivityStatus().
   MOCK_METHOD( ara::core::Result<ara::diag::ActivityStatusType>, implGetActivityStatus, ( ), ( const ) );

   //! Implementation method for ara::diag::Conversation::Impl::implGetConversationIdentifier().
   MOCK_METHOD( ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>, implGetConversationIdentifier, ( ), ( const ) );

private:
   Impl() = delete;

   Impl( const Impl& ) = delete;             // non construction-copyable

   Impl& operator=( const Impl& ) = delete;  // non copyable

   Impl( Impl&& ) = delete;

   Impl& operator=( Impl&& ) = delete;

   /// @brief API endpoint for the application code.
   ///
   /// This needs to be the last member of the class so that it gets constructed
   /// last because its constructor gets a back-reference to `this`.
   Conversation interfaceObj;
};

} // namespace diag

} // namespace ara

#endif // include protection
