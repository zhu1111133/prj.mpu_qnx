//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/diag/diagnostic_service_dynamic_access_list.h>
#include <ara/diag/dynamic_access_list_diag_service_builder.h>
#include <ara/diag/internal/DiagnosticServiceDynamicAccessListImpl.h>

namespace ara {

namespace diag {

DiagnosticServiceDynamicAccessList::DiagnosticServiceDynamicAccessList()
   : m_impl_sp( std::make_shared<Impl>() )
{
}

DiagnosticServiceDynamicAccessList::~DiagnosticServiceDynamicAccessList() noexcept = default;

DiagnosticServiceDynamicAccessList::DiagnosticServiceDynamicAccessList( DiagnosticServiceDynamicAccessList const& other ) noexcept = default;

DiagnosticServiceDynamicAccessList::DiagnosticServiceDynamicAccessList( DiagnosticServiceDynamicAccessList&& other ) noexcept = default;

auto DiagnosticServiceDynamicAccessList::operator=( DiagnosticServiceDynamicAccessList const& other )&->DiagnosticServiceDynamicAccessList& = default;

auto DiagnosticServiceDynamicAccessList::operator=( DiagnosticServiceDynamicAccessList&& other )&->DiagnosticServiceDynamicAccessList& = default;

void DiagnosticServiceDynamicAccessList::Reserve( std::size_t numberOfServiceHeads,
                                                  std::size_t maxServiceHeadSize ) noexcept
{
   m_impl_sp->Reserve( numberOfServiceHeads, maxServiceHeadSize );
}

DynamicAccessListDiagServiceBuilder DiagnosticServiceDynamicAccessList::MakeServiceBuilder( DynamicAccessListDiagServiceBuilder::Byte sid ) noexcept
{
   return ara::diag::DynamicAccessListDiagServiceBuilder( sid, m_impl_sp->getDynamicAccessListRef() );
}

DynamicAccessListDiagServiceBuilder DiagnosticServiceDynamicAccessList::MakeServiceBuilder( DynamicAccessListDiagServiceBuilder::ByteString serviceHead ) noexcept
{
   return ara::diag::DynamicAccessListDiagServiceBuilder( serviceHead, m_impl_sp->getDynamicAccessListRef() );
}

std::shared_ptr<DiagnosticServiceDynamicAccessList::Impl> DiagnosticServiceDynamicAccessList::getImpl( const ara::diag::internal::PrivateApi& )
{
   return m_impl_sp;
}

}  // namespace diag

}  // namespace ara
