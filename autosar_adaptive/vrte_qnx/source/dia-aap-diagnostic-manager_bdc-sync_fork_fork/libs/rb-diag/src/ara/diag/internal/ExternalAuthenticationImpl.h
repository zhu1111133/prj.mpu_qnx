//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_EXTERNALAUTHENTICATIONIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_EXTERNALAUTHENTICATIONIMPL_H_INCLUDED

#include <ara/diag/external_authentication.h>

#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.h>

namespace ara {

namespace diag {

class ExternalAuthentication::Impl final
{
public:
   Impl( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   ara::core::Vector<ClientAuthentication> GetAll() const noexcept;
   ara::core::Result<ClientAuthentication> Get( Address sourceAddress ) const noexcept;
   ara::core::Result<ClientAuthentication> Get( const ara::diag::MetaInfo& metaInfo ) const noexcept;

private:
   ara::core::String m_instanceSpecifier {};
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_EXTERNALAUTHENTICATIONIMPL_H_INCLUDED
