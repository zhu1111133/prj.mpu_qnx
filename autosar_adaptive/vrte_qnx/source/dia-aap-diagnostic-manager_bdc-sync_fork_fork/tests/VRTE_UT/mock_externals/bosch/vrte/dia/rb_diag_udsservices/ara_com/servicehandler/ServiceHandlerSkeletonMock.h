//! @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLERSKELETONMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLERSKELETONMOCK_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <mock_delegatee.h>
#include <ara/core/result.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace skeleton {

// forward declaration
class ServiceHandlerSkeleton;

class ServiceHandlerSkeletonMock
   : public MockDelegatee<ServiceHandlerSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ServiceHandlerSkeletonMock";
   }

   static ServiceHandlerSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<ServiceHandlerSkeletonMock>::GetDelegatee();
   }

   // This method gets the this pointer to the ServiceHandlerSkeleton object. This can be stored to later call the process() function of the ServiceHandlerSkeleton object.
   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ServiceHandlerSkeleton* ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};

} // namespace skeleton

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLERSKELETONMOCK_H_INCLUDED
