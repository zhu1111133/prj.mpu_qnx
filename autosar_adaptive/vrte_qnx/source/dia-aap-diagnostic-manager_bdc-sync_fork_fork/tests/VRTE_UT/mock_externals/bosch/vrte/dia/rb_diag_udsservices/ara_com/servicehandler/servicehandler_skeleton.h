//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_SKELETON_H_INCLUDED

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_common.h"
#include "ServiceHandlerSkeletonMock.h"
#include <ara/com/types.h>
#include <ara/core/future.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace skeleton {

class ServiceHandlerSkeleton
{
public:
   explicit ServiceHandlerSkeleton( const ara::core::InstanceSpecifier& )
   {
      std::cout << "ServiceHandlerSkeleton" << std::endl;
   }

   virtual ~ServiceHandlerSkeleton() = default;

   ara::core::Result<void> OfferService()
   {
      //  Delegate the call to mock delegatee. This call passes the "this" pointer to the delegatee.
      return ServiceHandlerSkeletonMock::GetDelegatee().OfferService( this );
   }

   void StopOfferService()
   {
      //  Delegate the call to mock delegatee
      ServiceHandlerSkeletonMock::GetDelegatee().StopOfferService();
   }

   virtual void cancel( const ByteVectorType input0, const uint32_t input1 )                                                                                                                          = 0;
   virtual ara::core::Future<Outputprocess> process( const ByteVectorType input0, const uint32_t input1, const UdsServiceRequestType input2, const ByteVectorType input3, const MetaInfoType input4 ) = 0;
};

} // namespace skeleton

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_SKELETON_H_INCLUDED
