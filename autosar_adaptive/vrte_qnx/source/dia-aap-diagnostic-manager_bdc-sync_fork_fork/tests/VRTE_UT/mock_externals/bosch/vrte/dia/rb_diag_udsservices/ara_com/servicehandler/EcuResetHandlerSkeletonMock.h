//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLERSKELETONMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLERSKELETONMOCK_H_INCLUDED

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
class EcuResetHandlerSkeleton;

class EcuResetHandlerSkeletonMock
   : public MockDelegatee<EcuResetHandlerSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "EcuResetHandlerSkeletonMock";
   }

   static EcuResetHandlerSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<EcuResetHandlerSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( void, ctor, ( EcuResetHandlerSkeleton*, const ara::core::InstanceSpecifier& identifier ) );
   MOCK_METHOD( void, dtor, ( EcuResetHandlerSkeleton* ) );

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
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
