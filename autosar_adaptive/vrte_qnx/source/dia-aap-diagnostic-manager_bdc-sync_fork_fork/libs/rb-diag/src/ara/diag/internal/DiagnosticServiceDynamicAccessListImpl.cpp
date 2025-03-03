//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "DiagnosticServiceDynamicAccessListImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

DiagnosticServiceDynamicAccessList::Impl::Impl() = default;

DiagnosticServiceDynamicAccessList::Impl::~Impl() noexcept = default;

ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType> DiagnosticServiceDynamicAccessList::Impl::getDynamicAccessList()
{
   return std::move( m_dynamicAccessList );
}

ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& DiagnosticServiceDynamicAccessList::Impl::getDynamicAccessListRef()
{
   return m_dynamicAccessList;
}

void DiagnosticServiceDynamicAccessList::Impl::Reserve( std::size_t f_numberOfServiceHeads, std::size_t )
{
   m_dynamicAccessList.reserve( f_numberOfServiceHeads );
}

} // namespace diag

} // namespace ara
