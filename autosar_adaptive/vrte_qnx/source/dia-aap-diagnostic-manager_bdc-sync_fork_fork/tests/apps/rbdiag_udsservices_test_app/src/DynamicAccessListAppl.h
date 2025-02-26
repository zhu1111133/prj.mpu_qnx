//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_DYNAMICACCESSLISTAPPL_H_INCLUDED
#define TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_DYNAMICACCESSLISTAPPL_H_INCLUDED

#include <ara/diag/diagnostic_service_dynamic_access_list.h>

namespace ara {

namespace diag {

namespace swc1 {

class DiagnosticServiceDynamicAccessListAppl
{
private:

   DiagnosticServiceDynamicAccessList             m_dynamicAccessList {};
   ara::diag::DynamicAccessListDiagServiceBuilder m_dynamicAccessListBuilder;

public:

   DiagnosticServiceDynamicAccessListAppl( std::uint8_t sid );

   DiagnosticServiceDynamicAccessListAppl( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString serviceHead );

   DiagnosticServiceDynamicAccessList getDynamicAccessListInstance()
   {
      return m_dynamicAccessList;
   }

   void reserveMaxNumberOfPatters( std::size_t maxNumberOfPatters );
   void addByteStringPatternToDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::ByteString addPattern );
   void addBytePatternToDynamicAccessList( ara::diag::DynamicAccessListDiagServiceBuilder::Byte addPattern );
   void buildDynamicAccessList();
};

} // namespace swc1

} // namespace diag

} // namespace ara


#endif // TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_DYNAMICACCESSLISTAPPL_H_INCLUDED
