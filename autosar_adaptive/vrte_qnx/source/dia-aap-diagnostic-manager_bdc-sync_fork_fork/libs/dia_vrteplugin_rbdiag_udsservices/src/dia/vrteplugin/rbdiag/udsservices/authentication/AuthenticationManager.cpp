//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "AuthenticationManager.h"

#include "aradiagd_flatcfg_generated.h"
#include <dia_InterfaceManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

AuthenticationManager::AuthenticationManager( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices )
   : IAuthenticationManager()
{
   // parse roles and rights
   parseRolesAndRights( f_diaVrtePluginUdsservices );

   // register with Interface Manager
   (void) ukernel::setInterface<IAuthenticationManager>( this );
}

AuthenticationManager::~AuthenticationManager() = default;

void AuthenticationManager::parseRolesAndRights( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices )
{
   DIA_TR_SCOPE();

   // Parse authentication roles
   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto authenticationRoles = f_diaVrtePluginUdsservices.authenticationRoles();

   if( nullptr != authenticationRoles )
   {
      for(auto role: *authenticationRoles)
      {
         if( nullptr == role->name() )
         {
            DIA_TR_ERR( "No authentication role name is available" );
            continue;
         }
         static_cast<void>( m_authenticationRoles.insert( { role->name()->str(), { role->bitPosition(), role->isDefault() } } ) );

         if( role->isDefault() )
         {
            m_defaultRoles |= ( 1UL << role->bitPosition() );
         }
      }
   }
   else
   {
      DIA_TR_MIN( "No authentication roles are configured." );
   }

   // Parse service id to required roles
   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto requiredAuthenticationRolesForServiceIds = f_diaVrtePluginUdsservices.requiredAuthenticationRolesForServiceIds();

   if( nullptr != requiredAuthenticationRolesForServiceIds )
   {
      for(auto requiredAuthenticationRolesForServiceId: *requiredAuthenticationRolesForServiceIds)
      {
         static_cast<void>( m_mapServiceIdToRequiredRoles.insert( { requiredAuthenticationRolesForServiceId->serviceId(), requiredAuthenticationRolesForServiceId->requiredRoles() } ) );
      }
   }

   // Parse service instance to required roles
   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto requiredAuthenticationRolesForServiceInstances = f_diaVrtePluginUdsservices.requiredAuthenticationRolesForServiceInstances();

   if( nullptr != requiredAuthenticationRolesForServiceInstances )
   {
      for(auto requiredAuthenticationRolesForServiceInstance: *requiredAuthenticationRolesForServiceInstances)
      {
         static_cast<void>( m_mapServiceInstanceToRequiredRoles.insert( { requiredAuthenticationRolesForServiceInstance->serviceInstanceId(), requiredAuthenticationRolesForServiceInstance->requiredRoles() } ) );
      }
   }

   // Parse authentication timeout
   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto authenticationTimeout = f_diaVrtePluginUdsservices.authenticationTimeoutInMs();

   if( nullptr != authenticationTimeout )
   {
      m_authenticationTimeout = authenticationTimeout->Get( 0 )->authenticationTimeoutInMs();
   }
}

tDiaResult AuthenticationManager::validateRequest( uint16_t f_clientAddress, uint32_t f_request, AuthenticationLevel f_level ) const
{
   DIA_TR_SCOPE();

   DiagnosticAuthRoleType requiredRoles {};
   tDiaResult             authenticationResult { DIA_FAILED };

   // Fetch required roles for the request
   if( AuthenticationLevel::enServiceId == f_level )
   {
      // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
      auto iter = m_mapServiceIdToRequiredRoles.find( f_request );

      if( m_mapServiceIdToRequiredRoles.end() == iter )
      {
         // if service id is not found, this means that no authentication check is required at this level
         return DIA_SUCCESS;
      }

      requiredRoles = iter->second;
   }
   else if( AuthenticationLevel::enServiceInstance == f_level )
   {
      // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
      auto iter = m_mapServiceInstanceToRequiredRoles.find( f_request );

      if( m_mapServiceInstanceToRequiredRoles.end() == iter )
      {
         // queried service instance is not found. The service is allowed
         return DIA_SUCCESS;
      }

      requiredRoles = iter->second;
   }
   else
   {
      DIA_TR_ERR( "Invalid Authentication Level: %x ", f_level );

      return authenticationResult;
   }

   // Check if the request is allowed by default roles.
   authenticationResult = ( ( ( requiredRoles & m_defaultRoles ) != 0UL ) ) ? DIA_SUCCESS: DIA_FAILED;

   if( DIA_SUCCESS == authenticationResult )
   {
      return authenticationResult;
   }

   // Perform authentication check against role, default role and dynamic access list
   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto clientIter = m_clients.find( f_clientAddress );

   if( m_clients.end() != clientIter )
   {
      authenticationResult = clientIter->second->hasRole( requiredRoles );

      // Check further if the service can be allowed using the dynamic access list
      if( DIA_FAILED == authenticationResult )
      {
         authenticationResult = clientIter->second->isRequestSupportedInDynamicList( f_request );
      }
   }

   if( DIA_FAILED == authenticationResult )
   {
      return DIA_E_AUTHENTICATION_FAILED;
   }

   return authenticationResult;
}

tDiaResult AuthenticationManager::createAuthRolesInBitFormat( const ara::core::Vector<ara::core::String>& f_roles, DiagnosticAuthRoleType& f_encodedRoles ) const
{
   DIA_TR_SCOPE();

   for(const auto& role: f_roles)
   {
      auto roleIter = m_authenticationRoles.find( role );

      if( m_authenticationRoles.end() == roleIter )
      {
         DIA_TR_ERR( "Provided authentication role is not available in config. Role: %s ", role.c_str() );

         return DIA_FAILED;
      }
      f_encodedRoles |= ( 1UL << roleIter->second.m_bitPosition );
   }

   return DIA_SUCCESS;
}

tDiaResult AuthenticationManager::assignRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles )
{
   DIA_TR_SCOPE();

   DiagnosticAuthRoleType encodedRoles {};

   if( DIA_FAILED == createAuthRolesInBitFormat( f_roles, encodedRoles ) )
   {
      return DIA_FAILED;
   }

   auto& clientHandle = getClientHandle( f_clientAddress );

   // Now we access the map directly as an entry is made if not made earlier
   clientHandle.setRolesAndAuthenticate( encodedRoles );

   return DIA_SUCCESS;
}

tDiaResult AuthenticationManager::assignDynamicAccessListToClient( uint16_t f_clientAddress, ara::core::Vector<DynamicAccessListType>&& f_dynamicAccessList )
{
   DIA_TR_SCOPE();

   auto iterClient = m_clients.find( f_clientAddress );

   if( ( m_clients.end() != iterClient ) && ( DiagnosticAuthState::kAuthenticated == iterClient->second->getState() ) )
   {
      iterClient->second->assignDynamicAccessList( std::move( f_dynamicAccessList ) );

      return DIA_SUCCESS;
   }

   DIA_TR_ERR( "Client is not yet authenticated. Cannot assign the dynamic access list to client!" );

   return DIA_FAILED;
}

tDiaResult AuthenticationManager::assignOverrideDefaultRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles, const int64_t f_timeout )
{
   DIA_TR_SCOPE();

   if( 0 >= f_timeout || UINT32_MAX < f_timeout )
   {
      DIA_TR_ERR( "timeout for override default role is out of range! preferred range is 1 - UINT32_MAX" );

      return DIA_FAILED;
   }

   DiagnosticAuthRoleType encodedRoles {};

   if( DIA_FAILED == createAuthRolesInBitFormat( f_roles, encodedRoles ) )
   {
      return DIA_FAILED;
   }

   auto& clientStateHandle = getClientHandle( f_clientAddress );

   clientStateHandle.overrideDefaultRoles( encodedRoles, static_cast<uint32_t>( f_timeout ) );

   return DIA_SUCCESS;
}

void AuthenticationManager::deauthenticate( uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();

   auto iterClient = m_clients.find( f_clientAddress );

   if( m_clients.end() != iterClient )
   {
      iterClient->second->executeDeauthentication();
   }
   else
   {
      DIA_TR_INF( "Client is not yet authenticated %x", f_clientAddress );
   }
}

void AuthenticationManager::getState( uint16_t f_clientAddress, DiagnosticAuthState& f_authState ) const
{
   DIA_TR_SCOPE();

   auto iterClient = m_clients.find( f_clientAddress );

   if( m_clients.end() != iterClient )
   {
      f_authState = iterClient->second->getState();
   }
   else
   {
      DIA_TR_INF( "Client is not yet authenticated. Default state is kDeauthenticated." );
      f_authState = DiagnosticAuthState::kDeAuthenticated;
   }
}

void AuthenticationManager::notifyState( uint16_t f_clientAddress, const DiagnosticAuthState& f_authState ) const
{
   DIA_TR_SCOPE();

   if( nullptr != m_authenticationStateListener_p )
   {
      m_authenticationStateListener_p->onAuthenticationStateChange( f_clientAddress, f_authState );
   }
}

void AuthenticationManager::registerAuthenticationStateListener( IAuthenticationStateListener* f_listener )
{
   DIA_TR_SCOPE();

   if( nullptr != f_listener )
   {
      m_authenticationStateListener_p = f_listener;
   }
}

void AuthenticationManager::unregisterAuthenticationStateListener()
{
   DIA_TR_SCOPE();

   m_authenticationStateListener_p = nullptr;
}

void AuthenticationManager::revoke( const uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();
   auto iterClient = m_clients.find( f_clientAddress );

   if( m_clients.end() != iterClient )
   {
      iterClient->second->executeDeauthentication();
      iterClient->second->revokeOverriddenDefaultRoles();
   }
   else
   {
      DIA_TR_WRN( "Client is not yet authenticated or override default role is not yet set for client %x", f_clientAddress );
   }
}

void AuthenticationManager::refresh( const uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();
   auto iterClient = m_clients.find( f_clientAddress );

   if( m_clients.end() != iterClient )
   {
      iterClient->second->refreshTimer();
   }
   else
   {
      DIA_TR_WRN( "Unable to refresh timers for client %x.", f_clientAddress );
   }
}

IClientAuthenticationState& AuthenticationManager::getClientHandle( uint16_t f_clientAddress )
{
   DIA_TR_SCOPE();
   auto iterClient = m_clients.find( f_clientAddress );

   if( m_clients.end() != iterClient )
   {
      return *( iterClient->second );
   }
   auto client = IClientAuthenticationState::create( f_clientAddress, m_authenticationTimeout );

   (void) m_clients.insert( { f_clientAddress, std::move( client ) } );

   return *m_clients[f_clientAddress];
}

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
