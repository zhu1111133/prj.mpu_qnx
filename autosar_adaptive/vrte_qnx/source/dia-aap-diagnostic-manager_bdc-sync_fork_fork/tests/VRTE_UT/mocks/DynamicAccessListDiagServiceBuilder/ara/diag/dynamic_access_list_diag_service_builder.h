//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DYNAMICACCESSLISTDIAGSERVICEBUILDER_ARA_DIAG_DYNAMIC_ACCESS_LIST_DIAG_SERVICE_BUILDER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DYNAMICACCESSLISTDIAGSERVICEBUILDER_ARA_DIAG_DYNAMIC_ACCESS_LIST_DIAG_SERVICE_BUILDER_H_INCLUDED

#include "ara/core/span.h"
#include "ara/core/vector.h"
#include <cstdint>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslisttype.h>
#include <mock_delegatee.h>
#include "gmock/gmock.h"

namespace ara {

namespace diag {

class DynamicAccessListDiagServiceBuilder;

class DynamicAccessListDiagServiceBuilderMock
   : public MockDelegatee<DynamicAccessListDiagServiceBuilderMock>
{
public:
   static inline const char* GetMockName()
   {
      return "DynamicAccessListDiagServiceBuilderMock";
   }

   static DynamicAccessListDiagServiceBuilderMock& GetDelegatee()
   {
      return MockDelegatee<DynamicAccessListDiagServiceBuilderMock>::GetDelegatee();
   }

   MOCK_METHOD( void, ctor, ( ) );
};

class DynamicAccessListDiagServiceBuilder final
{
public:

   using Byte       = std::uint8_t;
   using ByteString = ara::core::Span<Byte>;
   DynamicAccessListDiagServiceBuilder( Byte, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& )
   {
      DynamicAccessListDiagServiceBuilderMock::GetDelegatee().ctor();
   }

   DynamicAccessListDiagServiceBuilder( ByteString, ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& )
   {
      DynamicAccessListDiagServiceBuilderMock::GetDelegatee().ctor();
   }

   ~DynamicAccessListDiagServiceBuilder()
   {
   }
};

}  // namespace diag

}  // namespace ara

#endif // TESTS_VRTE_UT_MOCKS_DYNAMICACCESSLISTDIAGSERVICEBUILDER_ARA_DIAG_DYNAMIC_ACCESS_LIST_DIAG_SERVICE_BUILDER_H_INCLUDED
