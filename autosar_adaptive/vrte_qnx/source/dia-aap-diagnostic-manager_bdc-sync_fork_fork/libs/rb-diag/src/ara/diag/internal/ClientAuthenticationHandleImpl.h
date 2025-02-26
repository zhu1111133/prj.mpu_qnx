//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED

#include <ara/com/types.h>
#include <ara/core/instance_specifier.h>
#include <ara/diag/client_authentication_handle.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.h>

namespace ara {

namespace diag {

/// @brief This class implements the API of ClientAuthenticationHandle Class.
class ClientAuthenticationHandle::Impl
{
public:
   /// @brief Constructor
   /// @param f_clientSourceAddress: Source address of Diagnostic Client.
   /// @param f_instanceSpecifier: Instance specifier for the ara::core interface.
   explicit Impl( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// @brief Destructor
   virtual ~Impl();

   Impl( const Impl& ) = delete;

   Impl& operator=( const Impl& ) = delete;

   Impl( Impl&& ) = delete;

   Impl& operator=( Impl&& ) = delete;

   /// @brief This method forwards the Revoke call to the Diagnostic Manager daemon over ara::com.
   /// @return ara::core::Result conataining the result.
   virtual ara::core::Result<void> Revoke();

   /// @brief This method forwards the Refresh call to the Diagnostic Manager daemon over ara::com.
   /// @return ara::core::Result containing the result.
   virtual ara::core::Result<void> Refresh();

   /// @brief This method forwards the Set call to the Diagnostic Manager daemon over ara::com.
   /// @param DynamicAccessList
   /// @return ara::core::Result containing the result.
   virtual ara::core::Result<void> Set( DiagnosticServiceDynamicAccessList );

protected:
   std::uint16_t                                                                              m_clientSourceAddress;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::proxy::AuthenticationProxy m_authenticationProxy;
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED
