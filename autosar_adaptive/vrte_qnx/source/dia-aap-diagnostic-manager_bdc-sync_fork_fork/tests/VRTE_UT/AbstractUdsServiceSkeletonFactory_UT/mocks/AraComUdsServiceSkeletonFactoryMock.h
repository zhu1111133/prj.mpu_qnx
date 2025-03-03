//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TEST_VRTE_UT_ABSTRACTUDSSERVICESKELETONFACTORY_UT_MOCKS_ARACOMUDSSERVICESKELETONFACTORYMOCK_H_INCLUDED
#define TEST_VRTE_UT_ABSTRACTUDSSERVICESKELETONFACTORY_UT_MOCKS_ARACOMUDSSERVICESKELETONFACTORYMOCK_H_INCLUDED

#include <mock_delegatee.h>

#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

class AraComUdsServiceSkeletonFactoryMock
   : public MockDelegatee<AraComUdsServiceSkeletonFactoryMock>
{
public:
   static inline const char* GetMockName()
   {
      return "AraComUdsServiceSkeletonFactoryMock";
   }

   static AraComUdsServiceSkeletonFactoryMock& GetDelegatee()
   {
      return MockDelegatee<AraComUdsServiceSkeletonFactoryMock>::GetDelegatee();
   }

   MOCK_METHOD( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton>, getSkeleton, ( const ara::core::InstanceSpecifier&, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType ) );
};

#endif /* TEST_VRTE_UT_ABSTRACTUDSSERVICESKELETONFACTORY_UT_MOCKS_ARACOMUDSSERVICESKELETONFACTORYMOCK_H_INCLUDED */
