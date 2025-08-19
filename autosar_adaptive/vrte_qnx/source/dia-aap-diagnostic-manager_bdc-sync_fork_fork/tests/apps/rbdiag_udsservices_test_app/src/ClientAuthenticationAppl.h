//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_CLIENTAUTHENTICATIONAPPL_H_INCLUDED
#define TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_CLIENTAUTHENTICATIONAPPL_H_INCLUDED

#include "ara/core/utility.h"
#include <ara/core/optional.h>
#include "DynamicAccessListAppl.h"
#include <ara/diag/client_authentication.h>
#include <ara/diag/client_authentication_handle.h>
#include <ara/diag/external_authentication.h>
#include <chrono>
#include <cstring>
#include <map>

namespace ara {

namespace diag {

namespace swcl {

class ClientAuthenticationAppl
{
private:
   static std::shared_ptr<ClientAuthenticationAppl> m_Instance;

public:
   static std::shared_ptr<ClientAuthenticationAppl> getInstance()
   {
      std::cout << "getInstance called" << std::endl;

      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<ClientAuthenticationAppl>();
      }

      return m_Instance;
   }

   static std::shared_ptr<ClientAuthenticationAppl> getInstanceOfClientAuthenticationAppl()
   {
      std::cout << "getInstanceOfClientAuthenticationAppl called" << std::endl;

      return ClientAuthenticationAppl::getInstance();
   }

   static void deleteInstanceOfClientAuthenticationTestApp()
   {
      if( nullptr != m_Instance )
      {
         m_Instance.reset();
         m_Instance = nullptr;
      }
   }

   ClientAuthenticationAppl();

   bool authenticate( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_userRoles );
   bool overrideDefaultRoles( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_userRoles, std::chrono::milliseconds f_timeout );
   bool RefreshTimers( uint16_t f_clientAddress );
   bool Revoke( uint16_t f_clientAddress );
   uint8_t getAuthenticationState( uint16_t f_clientAddress );
   uint8_t getNotifiedAuthenticationState( uint16_t f_clientAddress );
   std::size_t getAllExternalAuthentication();
   void createDynamicAccessList( std::uint8_t sid );
   void createDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString serviceHead );
   bool setDynamicAccessList( uint16_t f_clientAddress );


   static uint16_t getClientAddress( char* f_buffer )
   {
      static constexpr uint32_t CLIENT_ADDRESS_LENGTH { 4U };
      char                      clientAddressStr[CLIENT_ADDRESS_LENGTH + 1];

      memset( clientAddressStr, '\0', sizeof( clientAddressStr ) );

      // get the client address
      memcpy( clientAddressStr, f_buffer, CLIENT_ADDRESS_LENGTH );
      auto clientAddress = std::stoi( clientAddressStr, nullptr, 16 );

      std::cout << "Got client address " << clientAddress << std::endl;

      return static_cast<uint16_t>( clientAddress );
   }

   /// @brief This structure contains the objects of client authentication and the current authentication state.
   struct ClientAuthenticationStruct
   {
      ara::core::Optional<ara::diag::ClientAuthentication>       clientAuthentication;
      ara::core::Optional<ara::diag::ClientAuthenticationHandle> clientAuthenticationHandle;
      ara::diag::ClientAuthentication::DiagnosticAuthState       authenticationState;
      bool                                                       authenticationStateChangeNotifierCalled;
   };

   std::shared_ptr<ara::diag::swc1::DiagnosticServiceDynamicAccessListAppl> getDynamicAccessListApplInstance()
   {
      return m_dynamicAccessListAppl;
   }

private:
   std::map<uint16_t, ClientAuthenticationStruct> m_clientHandles;
   ara::diag::ExternalAuthentication              m_externalAuthentication;
   auto getClientHandleIter( uint16_t f_clientAddress );

   std::shared_ptr<ara::diag::swc1::DiagnosticServiceDynamicAccessListAppl> m_dynamicAccessListAppl;
};

} // namespace swcl

} // namespace diag

} // namespace ara

#endif // TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_CLIENTAUTHENTICATIONAPPL_H_INCLUDED
