//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "DynamicAccessListDiagServiceBuilderImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <ara/core/array.h>
#include <algorithm>

namespace ara {

namespace diag {

namespace {

constexpr std::uint8_t MAX_UDS_REQUEST_PATTERN_SIZE { 4U };

}

DynamicAccessListDiagServiceBuilder::Impl::Impl( DynamicAccessListDiagServiceBuilder::Byte f_value, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& f_content )
   : m_dynamicAccessListRef( f_content )
{
   ara::diag::DynamicAccessListType dynamicAccessListElement {};

   dynamicAccessListElement.bytePattern.push_back( f_value );
   dynamicAccessListElement.byteMatchOperationPattern.push_back( bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   m_dynamicAccessList.push_back( std::move( dynamicAccessListElement ) );
}

DynamicAccessListDiagServiceBuilder::Impl::Impl( DynamicAccessListDiagServiceBuilder::ByteString f_values, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& f_content )
   : m_dynamicAccessListRef( f_content )
{
   if( ( f_values.empty() ) || ( f_values.size() > MAX_UDS_REQUEST_PATTERN_SIZE ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Empty pattern or byteString has more byte patterns than supported!";
   }
   else
   {
      ara::diag::DynamicAccessListType dynamicAccessListElement {};
      dynamicAccessListElement.bytePattern.insert( dynamicAccessListElement.bytePattern.cend(), f_values.begin(), f_values.end() );
      dynamicAccessListElement.byteMatchOperationPattern.resize( f_values.size(), bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
      m_dynamicAccessList.push_back( std::move( dynamicAccessListElement ) );
   }
}

DynamicAccessListDiagServiceBuilder::Impl::~Impl() noexcept = default;

void DynamicAccessListDiagServiceBuilder::Impl::Add( DynamicAccessListDiagServiceBuilder::Byte f_value )
{
   ara::diag::DynamicAccessListType dynamicAccessListElement {};

   dynamicAccessListElement.bytePattern.push_back( f_value );
   dynamicAccessListElement.byteMatchOperationPattern.push_back( bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   m_dynamicAccessList.push_back( std::move( dynamicAccessListElement ) );
}

void DynamicAccessListDiagServiceBuilder::Impl::Add( DynamicAccessListDiagServiceBuilder::ByteString f_values )
{
   ara::diag::DynamicAccessListType dynamicAccessListElement {};

   if( ( f_values.empty() ) || ( f_values.size() > MAX_UDS_REQUEST_PATTERN_SIZE ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Empty pattern or byteString has more byte patterns than supported!";

      return;
   }
   dynamicAccessListElement.bytePattern.insert( dynamicAccessListElement.bytePattern.cend(), f_values.begin(), f_values.end() );
   dynamicAccessListElement.byteMatchOperationPattern.resize( f_values.size(), bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   m_dynamicAccessList.push_back( std::move( dynamicAccessListElement ) );
}

void DynamicAccessListDiagServiceBuilder::Impl::Build()
{
   if( m_dynamicAccessList.empty() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": No pattern available to finalize!";

      return;
   }

   for(const auto& element : m_dynamicAccessList)
   {
      if( ( element.bytePattern.size() > MAX_UDS_REQUEST_PATTERN_SIZE ) )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Invalid pattern!";

         continue;
      }
      bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType dynamicAccessList {};
      dynamicAccessList.bytePattern.fill( 0xFFU );
      dynamicAccessList.byteMatchOperationPattern.fill( bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
      std::copy( element.bytePattern.begin(), element.bytePattern.end(), dynamicAccessList.bytePattern.begin() );
      std::copy( element.byteMatchOperationPattern.begin(), element.byteMatchOperationPattern.end(), dynamicAccessList.byteMatchOperationPattern.begin() );
      m_dynamicAccessListRef.push_back( std::move( dynamicAccessList ) );
   }
}

} // namespace diag

} // namespace ara
