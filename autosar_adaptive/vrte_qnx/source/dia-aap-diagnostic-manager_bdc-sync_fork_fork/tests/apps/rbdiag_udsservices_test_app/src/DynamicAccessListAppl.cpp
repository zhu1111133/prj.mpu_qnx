//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "DynamicAccessListAppl.h"
#include <iostream>

namespace ara {

namespace diag {

namespace swc1 {

DiagnosticServiceDynamicAccessListAppl::DiagnosticServiceDynamicAccessListAppl( std::uint8_t sid )
   : m_dynamicAccessListBuilder{ std::move( m_dynamicAccessList.MakeServiceBuilder( sid ) ) }
{
}

DiagnosticServiceDynamicAccessListAppl::DiagnosticServiceDynamicAccessListAppl( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString serviceHead )
   : m_dynamicAccessListBuilder{ std::move( m_dynamicAccessList.MakeServiceBuilder( serviceHead ) ) }
{
}

void DiagnosticServiceDynamicAccessListAppl::reserveMaxNumberOfPatters( std::size_t maxNumberOfPatters )
{
   std::cout << "DiagnosticServiceDynamicAccessListAppl::reserveMaxNumberOfPatters called with maxNumberOfPatters : " << maxNumberOfPatters << std::endl;

   m_dynamicAccessList.Reserve( maxNumberOfPatters, static_cast<std::size_t>( 4U ) );

   return;
}

void DiagnosticServiceDynamicAccessListAppl::addBytePatternToDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::Byte addPattern )
{
   std::cout << "DiagnosticServiceDynamicAccessListAppl::addPatternToDynamicAccessList called with pattern : " << +addPattern << std::endl;

   m_dynamicAccessListBuilder.Add( addPattern );

   return;
}

void DiagnosticServiceDynamicAccessListAppl::addByteStringPatternToDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString addPattern )
{
   std::cout << "DiagnosticServiceDynamicAccessListAppl::addByteStringPatternToDynamicAccessList called : " << std::endl;

   for(const auto& byteStringElement : addPattern)
   {
      std::cout << +byteStringElement << " ";
   }
   std::cout << std::endl;

   m_dynamicAccessListBuilder.Add( addPattern );

   return;
}

void DiagnosticServiceDynamicAccessListAppl::buildDynamicAccessList()
{
   std::cout << "DiagnosticServiceDynamicAccessListAppl::buildDynamicAccessList called" << std::endl;

   m_dynamicAccessListBuilder.Build();

   return;
}

} // namespace swc1

} // namespace diag

} // namespace ara
