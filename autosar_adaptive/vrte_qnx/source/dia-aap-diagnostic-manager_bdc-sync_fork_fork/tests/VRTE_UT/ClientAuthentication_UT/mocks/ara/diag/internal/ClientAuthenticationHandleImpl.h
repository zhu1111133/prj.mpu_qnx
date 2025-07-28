#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED

#include <ara/diag/client_authentication_handle.h>

#include <ara/com/types.h>

#include <cstdint>

namespace ara {

namespace diag {

class ClientAuthenticationHandle::Impl
{
public:
   Impl( uint16_t, const ara::core::InstanceSpecifier& )
   {
   }

   virtual ~Impl() = default;
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPL_H_INCLUDED
