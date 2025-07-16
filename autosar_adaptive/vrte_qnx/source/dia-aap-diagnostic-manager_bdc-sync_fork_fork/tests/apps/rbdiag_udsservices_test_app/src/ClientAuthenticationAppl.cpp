//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ClientAuthenticationAppl.h"
#include <iostream>

namespace ara {

namespace diag {

namespace swcl {

std::shared_ptr<ClientAuthenticationAppl> ClientAuthenticationAppl::m_Instance = nullptr;

ClientAuthenticationAppl::ClientAuthenticationAppl()
   : m_externalAuthentication( ara::core::InstanceSpecifier( "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/rPortPrototype_ExternalAuthentication" ) )
{
}

auto ClientAuthenticationAppl::getClientHandleIter( uint16_t f_clientAddress )
{
   decltype( m_clientHandles )::iterator iter = m_clientHandles.find( f_clientAddress );

   if( m_clientHandles.end() == iter )
   {
      iter = m_clientHandles.insert( { f_clientAddress, ClientAuthenticationStruct{} } ).first;
      auto result = m_externalAuthentication.Get( f_clientAddress );

      if( result )
      {
         iter->second.clientAuthentication = std::move( result ).Value();
         ( *iter->second.clientAuthentication ).SetNotifier( [clientAddress = iter->first, & clientAuth = iter->second](ara::diag::ClientAuthentication::DiagnosticAuthState f_authState)->void
                  {
                     clientAuth.authenticationStateChangeNotifierCalled = true;
                     clientAuth.authenticationState                     = f_authState;

                     std::cout << "SetNotifier [client address = 0x" << std::hex << clientAddress << "] Authentication state changed to 0x" << std::hex << static_cast<std::uint32_t>( f_authState ) << std::endl;
                  } );
         iter->second.authenticationStateChangeNotifierCalled = false;
         std::cout << "ClientAuthenticationAppl:: setNotifier called" << std::endl;
      }
      else
      {
         auto err = result.Error();
         std::cout << "ClientAuthenticationAppl()::external_authentication::Get failed (error code " << err.Value() << ")" << std::endl;
      }
   }

   return iter;
}

uint8_t ClientAuthenticationAppl::getAuthenticationState( uint16_t f_clientAddress )
{
   std::cout << "ClientAuthenticationAppl::getAuthenticationState called for client address::0x" << std::hex << f_clientAddress << std::endl;
   auto iter = getClientHandleIter( f_clientAddress );

   if( iter->second.clientAuthentication.has_value() )
   {
      auto getStateResult = ( *iter->second.clientAuthentication ).GetState();

      if( getStateResult )
      {
         auto authState = getStateResult.Value();

         std::cout << "ClientAuthenticationAppl::getAuthenticationState()  : GetState success , authenticationState=0x" << std::hex << static_cast<std::uint32_t>( authState ) << std::endl;

         return static_cast<std::uint32_t>( authState );
      }
      else
      {
         auto err = getStateResult.Error();
         std::cout << "ClientAuthenticationAppl::getAuthenticationState(): GetState failed (error code " << err.Value() << ") fail" << std::endl;
      }
   }
   else
   {
      std::cout << "ClientAuthenticationAppl::getAuthenticationState(): clientAuthentication is not initialized" << std::endl;
   }

   return 0xFF;
}

uint8_t ClientAuthenticationAppl::getNotifiedAuthenticationState( uint16_t f_clientAddress )
{
   std::cout << "ClientAuthenticationAppl::getNotifiedAuthenticationState called for client address::0x" << std::hex << f_clientAddress << std::endl;
   auto iter = getClientHandleIter( f_clientAddress );

   if( iter->second.authenticationStateChangeNotifierCalled )
   {
      return static_cast<uint8_t>( iter->second.authenticationState );
   }

   std::cout << "ClientAuthenticationAppl::getNotifiedAuthenticationState(): notifier never called" << std::endl;

   return 0xFF;
}

bool ClientAuthenticationAppl::authenticate( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_userRoles )
{
   std::cout << "ClientAuthenticationAppl::authenticate called for client address::0x" << std::hex << f_clientAddress << std::endl;
   auto iter = getClientHandleIter( f_clientAddress );

   if( iter->second.clientAuthentication.has_value() )
   {
      auto authenticateResult = ( *iter->second.clientAuthentication ).Authenticate( f_userRoles );

      if( authenticateResult.HasValue() && ( typeid( authenticateResult.Value() ) == typeid( ara::diag::ClientAuthenticationHandle ) ) )
      {
         std::cout << "ClientAuthenticationAppl::authenticate :  Authenticate() successful " << std::endl;
         iter->second.clientAuthenticationHandle = std::move( authenticateResult ).Value();

         return true;
      }
      else
      {
         auto err = authenticateResult.Error();
         std::cout << "ClientAuthenticationAppl::authenticate, Authenticate() failed (error code " << err.Value() << ")" << std::endl;
      }
   }
   else
   {
      std::cout << "ClientAuthenticationAppl::authenticate: clientAuthentication is a NULL object" << std::endl;
   }

   return false;
}

void ClientAuthenticationAppl::createDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString serviceHead )
{
   std::cout << "ClientAuthenticationAppl::createDynamicAccessList called " << std::endl;

   m_dynamicAccessListAppl = std::make_shared<ara::diag::swc1::DiagnosticServiceDynamicAccessListAppl>( serviceHead );

   return;
}

void ClientAuthenticationAppl::createDynamicAccessList( std::uint8_t sid )
{
   std::cout << "ClientAuthenticationAppl::createDynamicAccessList called with SID: " << +sid << std::endl;

   m_dynamicAccessListAppl = std::make_shared<ara::diag::swc1::DiagnosticServiceDynamicAccessListAppl>( sid );

   return;
}

bool ClientAuthenticationAppl::setDynamicAccessList( uint16_t f_clientAddress )
{
   std::cout << "ClientAuthenticationAppl::setDynamicAccessList called for client address::0x" << std::hex << f_clientAddress << std::endl;

   auto iter = getClientHandleIter( f_clientAddress );

   if( !iter->second.clientAuthenticationHandle.has_value() )
   {
      std::cout << "ClientAuthenticationAppl::Set: clientAuthentication is a NULL object" << std::endl;

      return false;
   }

   auto setResult = ( *iter->second.clientAuthenticationHandle ).Set( m_dynamicAccessListAppl->getDynamicAccessListInstance() );

   if( !setResult.HasValue() )
   {
      std::cout << "ClientAuthenticationHandle::Set() returned with error: " << setResult.Error() << std::endl;

      return false;
   }

   return true;
}

bool ClientAuthenticationAppl::RefreshTimers( uint16_t f_clientAddress )
{
   auto iter = getClientHandleIter( f_clientAddress );

   if( !iter->second.clientAuthenticationHandle.has_value() )
   {
      std::cout << "ClientAuthenticationHandle is not initialized. Kindly call Authenticate or OverrideDefaultRoles" << std::endl;

      return false;
   }

   auto result = ( *iter->second.clientAuthenticationHandle ).Refresh();

   if( !result.HasValue() )
   {
      std::cout << "ClientAuthenticationHandle::Refresh() returned with error." << std::endl;

      return false;
   }

   return true;
}

bool ClientAuthenticationAppl::Revoke( uint16_t f_clientAddress )
{
   auto iter = getClientHandleIter( f_clientAddress );

   if( !iter->second.clientAuthenticationHandle.has_value() )
   {
      std::cout << "ClientAuthenticationHandle is nullptr. Kindly call Authenticate or OverrideDefaultRoles" << std::endl;

      return false;
   }

   auto result = ( *iter->second.clientAuthenticationHandle ).Revoke();

   if( !result.HasValue() )
   {
      std::cout << "ClientAuthenticationHandle::Revoke() returned with error." << std::endl;

      return false;
   }

   return true;
}

std::size_t ClientAuthenticationAppl::getAllExternalAuthentication()
{
   return m_externalAuthentication.GetAll().size();
}

bool ClientAuthenticationAppl::overrideDefaultRoles( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_userRoles, std::chrono::milliseconds f_timeout )
{
   std::cout << "ClientAuthenticationAppl::overrideDefaultRoles called for client address 0x:" << std::hex << f_clientAddress << std::endl;
   auto iter = getClientHandleIter( f_clientAddress );

   if( iter->second.clientAuthentication.has_value() )
   {
      auto overrideDefaultRolesResult = ( *iter->second.clientAuthentication ).OverrideDefaultRoles( f_userRoles, f_timeout );

      if( overrideDefaultRolesResult.HasValue() && ( typeid( overrideDefaultRolesResult.Value() ) == typeid( ara::diag::ClientAuthenticationHandle ) ) )
      {
         std::cout << "ClientAuthenticationAppl::overrideDefaultRoles :  OverrideDefaultRoles() successful " << std::endl;
         iter->second.clientAuthenticationHandle = std::move( overrideDefaultRolesResult ).Value();

         return true;
      }
      else
      {
         auto err = overrideDefaultRolesResult.Error();
         std::cout << "ClientAuthenticationAppl::overrideDefaultRoles, OverrideDefaultRoles() failed (error code " << err.Value() << ")" << std::endl;
      }
   }
   else
   {
      std::cout << "ClientAuthenticationAppl::overrideDefaultRoles: clientAuthentication is a NULL object" << std::endl;
   }

   return false;
}

} // namespace swcl

} // namespace diag

} // namespace ara
