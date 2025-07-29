//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef ARA_DIAG_CLIENT_AUTHENTICATION_H_INCLUDED
#define ARA_DIAG_CLIENT_AUTHENTICATION_H_INCLUDED

#include <chrono>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include <ara/core/vector.h>
#include "gmock/gmock.h"
#include "mock_delegatee.h"

namespace ara {

namespace diag {

class ClientAuthenticationHandle final
{
public:

   ClientAuthenticationHandle() = default;

   ~ClientAuthenticationHandle() noexcept = default;
};


class ClientAuthentication final
{
public:

   enum class DiagnosticAuthState : std::uint8_t
   {
      kDeAuthenticated = 0x00,      ///< No Diagnostic Clients are currently authenticated
      kAuthenticated   = 0x01       ///< A Diagnostic Client is currently authen ticated
   };
   using DiagnosticAuthRole = ara::core::String;

   ~ClientAuthentication() noexcept = default;

   ara::core::Result<ClientAuthenticationHandle> Authenticate( ara::core::Vector<DiagnosticAuthRole> userRoles );
   ara::core::Result<DiagnosticAuthState> GetState();
   ara::core::Result<void> SetNotifier( std::function<void (DiagnosticAuthState)> notifier );

   class Impl;
   ClientAuthentication( std::shared_ptr<Impl> f_impl )
   {
      m_impl = f_impl;
   }

   std::shared_ptr<Impl> m_impl;
};

class ClientAuthenticationMock
   : public MockDelegatee<ClientAuthenticationMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ClientAuthenticationMock";
   }

   static ClientAuthenticationMock& GetDelegatee()
   {
      return MockDelegatee<ClientAuthenticationMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ClientAuthenticationHandle>, Authenticate, ( ara::core::Vector<ClientAuthentication::DiagnosticAuthRole> userRoles ) );
   MOCK_METHOD( ara::core::Result<ClientAuthentication::DiagnosticAuthState>, GetState, ( ) );
   MOCK_METHOD( ara::core::Result<void>, SetNotifier, ( std::function<void (ClientAuthentication::DiagnosticAuthState)> notifier ) );
};

}  // namespace diag

}  // namespace ara

#endif // include protection
