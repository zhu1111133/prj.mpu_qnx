//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <ara/diag/external_authentication.h>
#include <ara/diag/internal/ExternalAuthenticationImpl.h>
namespace ara {

namespace diag {

ExternalAuthentication::ExternalAuthentication( ExternalAuthentication&& ) noexcept = default;

ExternalAuthentication::~ExternalAuthentication() = default;

auto ExternalAuthentication::operator=( ExternalAuthentication&& )& noexcept->ExternalAuthentication& = default;

ExternalAuthentication::ExternalAuthentication( ara::core::InstanceSpecifier instanceSpecifier, ReentrancyType reentrancyType ) noexcept
   : m_impl( std::make_shared<Impl>( instanceSpecifier ) )
{
   static_cast<void>( reentrancyType );
}

ara::core::Result<ClientAuthentication> ExternalAuthentication::Get( const ara::diag::MetaInfo& metaInfo ) const noexcept
{
   return m_impl->Get( metaInfo );
}

ara::core::Result<ClientAuthentication> ExternalAuthentication::Get( Address sourceAddress ) const noexcept
{
   return m_impl->Get( sourceAddress );
}

ara::core::Vector<ClientAuthentication> ExternalAuthentication::GetAll() const noexcept
{
   return m_impl->GetAll();
}

}  // namespace diag

}  // namespace ara
