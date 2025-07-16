//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_CLIENTAUTHENTICATIONSTATE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_CLIENTAUTHENTICATIONSTATE_H_INCLUDED

#include "ClientAuthenticationStateFsm.h"
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationTypes.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IClientAuthenticationState.h>

#include <dia_Conversation.h>
#include <dia_defsUds.h>
#include <dia_IConversationListener.h>
#include <dia_ITimerListener.h>
#include <dia_Timer.h>

#include <cstdint>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief This class maintains the authentication state of a tester as well as its assigned roles and timers
class ClientAuthenticationState
   : public IClientAuthenticationState,
     public ukernel::ITimerListener,
     public engine::IConversationListenerImpl,
     public ClientAuthenticationStateFsm::FsmBehaviour
{
public:
   ClientAuthenticationState( uint16_t f_clientAddress, uint32_t f_authenticationTimeoutInMs );

   ~ClientAuthenticationState() override;


   /// @brief This function checks if the role passed as the argument is assigned to the client.
   /// @param f_role Requested role
   /// @return DIA_SUCCESS if the role is assigned, DIA_FAILED otherwise.
   tDiaResult hasRole( DiagnosticAuthRoleType f_role ) const override;

   /// @brief This function assigns a dynamic access list to the client.
   /// @param f_dynamicAccessList Dynamic access list to be assigned
   void assignDynamicAccessList( std::vector<DynamicAccessListType>&& f_dynamicAccessList ) override;

   /// @brief This function checks if the request is supported through dynamic access list.
   /// @param f_request UDS request
   /// @return DIA_SUCCESS if the request is supported, DIA_FAILED otherwise
   tDiaResult isRequestSupportedInDynamicList( uint32_t f_request ) const override;

   /// @brief This function sets the role on the client and sets the authentication state to "kAuthenticated".
   /// @param f_roles Roles to be set on client
   void setRolesAndAuthenticate( DiagnosticAuthRoleType f_roles ) override;

   /// @brief This function deauthenticates the client. Roles are removed and the dynamic access list is cleared.
   void executeDeauthentication() override;

   /// @brief This function overrides the role of client (supported in deauthenticated state).
   /// @param f_roles Roles to be set
   /// @param f_timeout The timeout until which the override request is active.
   void overrideDefaultRoles( DiagnosticAuthRoleType f_roles, std::uint32_t f_timeout ) override;

   /// @brief This function revokes the previously overridden default roles.
   void revokeOverriddenDefaultRoles() override;

   //! \brief Handle timer timeout
   //!
   //! \details Create evTimeoutS3 or evTimeoutP2 event according to f_id, and post that event
   //!
   //! \param[in] f_id  - Timer id
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

   /// @brief This function restarts the active timers (i.e. client inactivity timer and override default roles timer).
   void refreshTimer() override;

   /// @brief This function gets the current authentication state of the client.
   /// @return Current authentication state of the client.
   DiagnosticAuthState getState() const override;

   // Implementation of function from IConversationListenerImpl.
   void vOnConversationStatusUpdate( const engine::Conversation& f_conversation, bool f_newStatus, bool f_oldStatus ) override;
   void vOnConversationS3TimerElapsed( const engine::Conversation& f_conversation ) override;

   // Overridden functions from Fsm

   // FSM actions
   void deauthenticateClient( void* pArg ) override;
   void notifyAuthenticationStateChange( void* pArg ) override;
   void startAuthenticationTimer( void* pArg ) override;
   void stopAuthenticationTimer( void* pArg ) override;

   // FSM guards
   bool isActive( void* pArg ) override;

private:

   /// @brief: Function to get request as bytes
   static std::vector<uint8_t> getRequestAsBytes( uint32_t request );

   /// @brief Function to check if the request is supported in the dynamic access list pattern
   static bool isRequestMatchingDynamicListPattern( const std::vector<uint8_t>& f_requestAsBytes, const struct DynamicAccessListType& f_dynamicListPattern );

   /// @brief: Function to initialize conversation status
   void initConversationStatus();

   /// @brief: Function to create client inactivity timer.
   void initClientInactivityTimer();

   /// @brief: Function to create override default roles timer.
   void initOverrideDefaultRolesTimer();

   /// @brief This function starts the timer which maintains the time for overridden default roles.
   void startOverrideDefaultRoleTimer( std::uint32_t f_timeout );

   /// @brief This function stops the timer which maintains the time for overridden default roles.
   void stopOverrideDefaultRoleTimer();

   /// @brief: Source address of client
   uint16_t m_clientAddress {};

   //! Roles assigned to client
   DiagnosticAuthRoleType m_roles {};

   //! Overridden default authentication roles
   DiagnosticAuthRoleType m_overriddenDefaultRoles {};

   //! ClientAuthenticationState fsm
   std::unique_ptr<ClientAuthenticationStateFsm::Fsm> m_fsm_p { nullptr };

   //! Value of authentication timeout(in ms).
   uint32_t m_authenticationTimeoutInMs { 0U };

   //! Value of authentication timeout(in ms).
   uint32_t m_overrideDefaultRoleTimeoutInMs { 0U };

   //! Flag to denote if fsm is initialized.
   bool m_fsmInitialized { false };

   //! Flag to denote if the current activity status of diagnostic conversation
   bool m_currentActivityStatus { false };

   //! Client inactivity timer
   ukernel::Timer m_clientInactivityTimer {};

   //! Timer for overriden default roles.
   ukernel::Timer m_overrideDefaultRoleTimer {};

   //! Dynamic Access List
   DynamicAccessList m_dynamicAccessList;
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_CLIENTAUTHENTICATIONSTATE_H_INCLUDED
