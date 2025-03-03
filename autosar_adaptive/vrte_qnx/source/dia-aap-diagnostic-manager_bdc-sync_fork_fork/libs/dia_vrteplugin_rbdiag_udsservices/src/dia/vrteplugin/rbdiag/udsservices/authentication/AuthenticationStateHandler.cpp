//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "AuthenticationStateHandler.h"
#include <dia_InterfaceManager.h>

#include <ara/core/promise.h>

using namespace bosch::vrte::dia::rb_diag_udsservices;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

AuthenticationStateHandler::AuthenticationStateHandler( const ara::core::String f_mappingShortName )
   : AuthenticationSkeleton( ara::core::InstanceSpecifier( "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_udsservices/pAuthentication__" + f_mappingShortName ) )
{
   auto result { OfferService() };

   if( !result.HasValue() )
   {
      DIA_TR_ERR( "Unable to offer AuthenticationStateHandler service." );
   }

   if( ( DIA_SUCCESS == ukernel::queryInterface<IAuthenticationManager>( &m_authenticationManager_p ) ) && ( nullptr != m_authenticationManager_p ) )
   {
      m_authenticationManager_p->registerAuthenticationStateListener( this );
   }
}

AuthenticationStateHandler::~AuthenticationStateHandler() = default;

ara::core::Future<ara_com::authentication::Outputauthenticate> AuthenticationStateHandler::authenticate( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType f_roles )
{
   DIA_TR_SCOPE();

   auto resultAuthenticate { m_authenticationManager_p->assignRolesToClient( f_clientAddress, f_roles ) };

   ara_com::authentication::Outputauthenticate outputAuthenticate { ara_com::authentication::AuthenticationResult::kFailed };

   if( resultAuthenticate == DIA_SUCCESS )
   {
      outputAuthenticate.result = ara_com::authentication::AuthenticationResult::kSuccess;
   }

   ara::core::Promise<ara_com::authentication::Outputauthenticate> promise {};

   promise.set_value( outputAuthenticate );

   return promise.get_future();
}

ara::core::Future<ara_com::authentication::OutputgetState> dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationStateHandler::getState( const uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();

   DiagnosticAuthState state { DiagnosticAuthState::kDeAuthenticated };

   m_authenticationManager_p->getState( f_clientAddress, state );

   ara_com::authentication::OutputgetState outputState { static_cast<ara_com::authentication::DiagnosticAuthState>( state ) };

   ara::core::Promise<ara_com::authentication::OutputgetState> promise {};

   promise.set_value( outputState );

   return promise.get_future();
}

void AuthenticationStateHandler::onAuthenticationStateChange( uint16_t f_clientAddress, DiagnosticAuthState f_authState )
{
   DIA_TR_SCOPE();

   ara_com::authentication::AuthenticationState authenticationState { f_clientAddress, static_cast<ara_com::authentication::DiagnosticAuthState>( f_authState ) };

   // Send the Event-Message
   auto result { m_authenticationStateNotifier.Send( authenticationState ) };

   if( !result.HasValue() )
   {
      DIA_TR_ERR( "Unable to report updated stage due to ara::com error." );
   }
}

ara::core::Future<ara_com::authentication::OutputoverrideDefaultRoles> AuthenticationStateHandler::overrideDefaultRoles( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType f_roles, const int64_t f_timeout )
{
   DIA_TR_SCOPE();

   ara_com::authentication::OutputoverrideDefaultRoles outputOverrideDefaultRoles { ara_com::authentication::AuthenticationResult::kFailed };

   if( nullptr != m_authenticationManager_p )
   {
      auto overrideDefaultRoleResult { m_authenticationManager_p->assignOverrideDefaultRolesToClient( f_clientAddress, f_roles, f_timeout ) };

      if( DIA_SUCCESS == overrideDefaultRoleResult )
      {
         outputOverrideDefaultRoles.result = ara_com::authentication::AuthenticationResult::kSuccess;
      }
   }
   else
   {
      DIA_TR_ERR( "Unable to override roles. m_authenticationManager_p is null pointer." );
   }

   ara::core::Promise<ara_com::authentication::OutputoverrideDefaultRoles> promise {};

   promise.set_value( outputOverrideDefaultRoles );

   return promise.get_future();
}

void AuthenticationStateHandler::revoke( const uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();

   if( nullptr != m_authenticationManager_p )
   {
      m_authenticationManager_p->revoke( f_clientAddress );
   }
   else
   {
      DIA_TR_ERR( "Unable to revoke roles. m_authenticationManager_p is null pointer." );
   }
}

void AuthenticationStateHandler::refresh( const uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();

   if( nullptr != m_authenticationManager_p )
   {
      m_authenticationManager_p->refresh( f_clientAddress );
   }
   else
   {
      DIA_TR_ERR( "Unable to refresh timers. m_authenticationManager_p is null pointer." );
   }
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputsetDynamicAccessList> AuthenticationStateHandler::setDynamicAccessList( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList f_accessList )
{
   DIA_TR_SCOPE();
   ara_com::authentication::OutputsetDynamicAccessList                                            outputSetDynamicAccessList { ara_com::authentication::AuthenticationResult::kFailed };
   ara::core::Vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType> accessList;

   if( ( nullptr != m_authenticationManager_p ) && ( !f_accessList.empty() ) )
   {
      for(const auto& element : f_accessList)
      {
         dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType targetListElement {};
         std::copy( element.bytePattern.begin(), element.bytePattern.end(), targetListElement.bytePattern.begin() );
         size_t index { 0U };
         std::for_each( element.byteMatchOperationPattern.begin(), element.byteMatchOperationPattern.end(),
                        [&](auto element)
                        {
                           targetListElement.byteMatchOperationPattern[index++] = static_cast<dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType>( element );
                        }
                        );
         accessList.push_back( std::move( targetListElement ) );
      }
      auto retVal = m_authenticationManager_p->assignDynamicAccessListToClient( f_clientAddress, std::move( accessList ) );

      if( DIA_SUCCESS == retVal )
      {
         outputSetDynamicAccessList.result = ara_com::authentication::AuthenticationResult::kSuccess;
      }
   }
   else
   {
      DIA_TR_ERR( "Unable to set dynamicAccessList. m_authenticationManager_p is null pointer or dynamicAccessList is empty." );
   }

   ara::core::Promise<ara_com::authentication::OutputsetDynamicAccessList> promise {};

   promise.set_value( outputSetDynamicAccessList );

   return promise.get_future();
}

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
