//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <ara/diag/dynamic_access_list_diag_service_builder.h>
#include <ara/diag/internal/DynamicAccessListDiagServiceBuilderImpl.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslisttype.h>

namespace ara {

namespace diag {

namespace {

using namespace bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication;

} // namespace

DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder( DynamicAccessListDiagServiceBuilder::Byte value, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content ) noexcept
   : m_impl( std::make_shared<Impl>( value, content ) )
{
}

DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder( DynamicAccessListDiagServiceBuilder::ByteString value, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content ) noexcept
   : m_impl( std::make_shared<Impl>( value, content ) )
{
}

DynamicAccessListDiagServiceBuilder::~DynamicAccessListDiagServiceBuilder() noexcept = default;

DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder( DynamicAccessListDiagServiceBuilder&& other ) noexcept = default;

DynamicAccessListDiagServiceBuilder& DynamicAccessListDiagServiceBuilder::Add( Byte value ) noexcept
{
   m_impl->Add( value );

   return *this;
}

DynamicAccessListDiagServiceBuilder& DynamicAccessListDiagServiceBuilder::Add( ByteString values ) noexcept
{
   m_impl->Add( values );

   return *this;
}

void DynamicAccessListDiagServiceBuilder::Build() noexcept
{
   m_impl->Build();
}

}  // namespace diag

}  // namespace ara
