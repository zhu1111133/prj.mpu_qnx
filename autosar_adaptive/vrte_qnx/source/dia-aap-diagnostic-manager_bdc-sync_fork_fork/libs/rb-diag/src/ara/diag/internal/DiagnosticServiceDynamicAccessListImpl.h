//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED

#include <ara/diag/diagnostic_service_dynamic_access_list.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslisttype.h>

#include <ara/core/vector.h>

namespace ara {

namespace diag {

/// @brief Internal implementation of DiagnosticServiceDiagnosticDynamicAccessList class
class DiagnosticServiceDynamicAccessList::Impl
{
public:

   Impl();

   virtual ~Impl();

   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& getDynamicAccessListRef();

   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType> getDynamicAccessList();

   void Reserve( std::size_t f_numberOfServiceHeads, std::size_t f_maxServiceHeadSize );

private:

   Impl( const Impl& ) = delete;            // delete copy constructor

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // delete copy assignment operator
   Impl& operator=( Impl&& )      = delete; // delete move assignment operator

   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType> m_dynamicAccessList {};
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DIAGNOSTICSERVICEDYNAMICACCESSLISTIMPL_H_INCLUDED
