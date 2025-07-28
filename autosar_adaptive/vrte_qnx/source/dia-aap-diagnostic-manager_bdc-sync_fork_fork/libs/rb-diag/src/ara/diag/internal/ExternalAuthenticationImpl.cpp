//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ExternalAuthenticationImpl.h"

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationImpl.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/ara_com_utils.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>

namespace ara {

namespace diag {

using bosch::vrte::dia::rb_diag_common::Logger;

ExternalAuthentication::Impl::Impl( const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : m_instanceSpecifier{ f_instanceSpecifier.ToString() }
{
}

ara::core::Result<ClientAuthentication> ExternalAuthentication::Impl::Get( const ara::diag::MetaInfo& metaInfo ) const noexcept
{
   static constexpr char DIA_DEFAULT_SOURCE_ADDRESS[] { "0000" };

   auto sourceAddressOpt { metaInfo.GetValue( ara::core::StringView( "kSA" ) ) };

   auto addressStrView { sourceAddressOpt.value_or( DIA_DEFAULT_SOURCE_ADDRESS ) };

   const std::string addressStr { addressStrView.begin(), addressStrView.end() };

   if( DIA_DEFAULT_SOURCE_ADDRESS == addressStr )
   {
      return ara::core::Result<ClientAuthentication>::FromError( ara::diag::DiagErrc::kGenericError );
   }
   std::size_t          size;
   static constexpr int hexBase { 16 };
   // std::stoul might throw exception, but this will lead to std::terminate because the method is already marked as noexcept.
   unsigned long sourceAddressInt { std::stoul( addressStr, &size, hexBase ) };

   constexpr std::size_t DIA_SOURCE_ADDR_LENGTH { 4U };

   if( DIA_SOURCE_ADDR_LENGTH != size )
   {
      return ara::core::Result<ClientAuthentication>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   if( static_cast<u_long>( UINT16_MAX ) <= sourceAddressInt )
   {
      return ara::core::Result<ClientAuthentication>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   return Get( static_cast<Address>( sourceAddressInt ) );
}

ara::core::Result<ClientAuthentication> ExternalAuthentication::Impl::Get( Address sourceAddress ) const noexcept
{
   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
   auto flatBufferPtr { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

   if( ( nullptr == flatBufferPtr ) || ( nullptr == flatBufferPtr->diagnosticExternalAuthenticationIdentification() ) )
   {
      Logger::getLogger().LogError() << __func__ << ": Configuration error!";

      return ara::core::Result<ClientAuthentication>::FromError( ara::diag::DiagErrc::kConfigurationMismatch );
   }

   for( const auto& externalAuthentications : *flatBufferPtr->diagnosticExternalAuthenticationIdentification() )
   {
      if( externalAuthentications->sourceAddressCode() == ( sourceAddress & externalAuthentications->sourceAddressMask() ) )
      {
         bosch::vrte::exm::ExecutionClientExt exm {};

         // m_instanceSpecifier is guaranteed to be always valid and will not throw an exception
         auto instanceSpecifier { ara::core::InstanceSpecifier( m_instanceSpecifier + "__rAuthentication" ) };

         auto impl { std::make_shared<ara::diag::ClientAuthentication::Impl>( static_cast<std::uint16_t>( sourceAddress ), instanceSpecifier ) };

         return ara::core::Result<ClientAuthentication>::FromValue( std::move( ara::diag::ClientAuthentication( std::move( impl ) ) ) );
      }
   }
   Logger::getLogger().LogError() << __func__ << ": Configuration error!";

   return ara::core::Result<ClientAuthentication>::FromError( ara::diag::DiagErrc::kConfigurationMismatch );
}

ara::core::Vector<ClientAuthentication> ExternalAuthentication::Impl::GetAll() const noexcept
{
   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
   auto flatBufferPtr { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };
   ara::core::Vector<ClientAuthentication> clientAuthenticationVec {};

   if( ( nullptr == flatBufferPtr ) || ( nullptr == flatBufferPtr->diagnosticExternalAuthenticationIdentification() ) )
   {
      Logger::getLogger().LogError() << __func__ << ": Configuration error!";

      return clientAuthenticationVec;
   }

   bosch::vrte::exm::ExecutionClientExt exm {};
   // m_instanceSpecifier is guaranteed to be always valid and will not throw an exception
   auto instanceSpecifier { ara::core::InstanceSpecifier( m_instanceSpecifier + "__rAuthentication" ) };

   for( const auto& externalAuthentications : *flatBufferPtr->diagnosticExternalAuthenticationIdentification() )
   {
      auto impl { std::make_shared<ara::diag::ClientAuthentication::Impl>( externalAuthentications->sourceAddressCode(), instanceSpecifier ) };

      auto clientAuthentication { ara::diag::ClientAuthentication( std::move( impl ) ) };

      clientAuthenticationVec.push_back( std::move( clientAuthentication ) );
   }

   if( clientAuthenticationVec.empty() )
   {
      Logger::getLogger().LogError() << __func__ << ": Configuration error. External authentications are not configured!";
   }

   return clientAuthenticationVec;
}

} // namespace diag

} // namespace ara
