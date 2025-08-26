#ifndef TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_DIAGNOSTIC_SERVICE_DYNAMIC_ACCESS_LIST_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_DIAGNOSTIC_SERVICE_DYNAMIC_ACCESS_LIST_H_INCLUDED

#include "mock_delegatee.h"
#include <ara/diag/dynamic_access_list_diag_service_builder.h>
#include <ara/diag/internal/DiagnosticServiceDynamicAccessListImpl.h>


namespace ara {

namespace diag {

namespace internal {

// Forward declaration to protect access
class PrivateApi;

}

class DiagnosticServiceDynamicAccessListMock
   : public MockDelegatee<DiagnosticServiceDynamicAccessListMock>
{
public:
   static inline const char* GetMockName()
   {
      return "DiagnosticServiceDynamicAccessListMock";
   }

   static DiagnosticServiceDynamicAccessListMock& GetDelegatee()
   {
      return MockDelegatee<DiagnosticServiceDynamicAccessListMock>::GetDelegatee();
   }

   MOCK_METHOD( std::shared_ptr<Impl>, getImpl, ( const ara::diag::internal::PrivateApi& ) );
};

// cannot mock directly inside this class because the copy/move constructors will be ill formed so we use delegation
class DiagnosticServiceDynamicAccessList
{
public:

   DiagnosticServiceDynamicAccessList() = default;

   std::shared_ptr<Impl> getImpl( const ara::diag::internal::PrivateApi& s )
   {
      return DiagnosticServiceDynamicAccessListMock::GetDelegatee().getImpl( s );
   }
};

}  // namespace diag

}  // namespace ara

#endif // TESTS_VRTE_UT_MOCKS_DIAGNOSTICSERVICEDYNAMICACCESSLIST_ARA_DIAG_DIAGNOSTIC_SERVICE_DYNAMIC_ACCESS_LIST_H_INCLUDED
