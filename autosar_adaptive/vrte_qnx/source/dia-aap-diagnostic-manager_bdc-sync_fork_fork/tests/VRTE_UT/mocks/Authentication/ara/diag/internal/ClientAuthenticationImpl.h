//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONIMPL
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONIMPL

namespace ara {

namespace diag {

class ClientAuthentication::Impl final
{
public:
   Impl( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
      : m_instanceSpecifier( f_instanceSpecifier )
   {
      m_clientSourceAddress = f_clientSourceAddress;
   }

   uint16_t                     m_clientSourceAddress;
   ara::core::InstanceSpecifier m_instanceSpecifier;
};

} // namespace diag

} // namespace ara

#endif // include protection
