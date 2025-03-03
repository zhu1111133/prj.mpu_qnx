//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_SKELETON_H_INCLUDED


#include "EcuResetHandlerSkeletonMock.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ecuresethandler_common.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace skeleton {

class EcuResetHandlerSkeleton
{
public:

   virtual ~EcuResetHandlerSkeleton() = default;

   using processResetOutput = OutputprocessReset;


   EcuResetHandlerSkeleton( const ara::core::InstanceSpecifier& f_specifier )
   {
      EcuResetHandlerSkeletonMock::GetDelegatee().ctor( this, f_specifier );
   }

   ara::core::Result<void> OfferService()
   {
      return EcuResetHandlerSkeletonMock::GetDelegatee().OfferService();
   }

   void StopOfferService()
   {
      //  Delegate the call to mock delegatee
      EcuResetHandlerSkeletonMock::GetDelegatee().StopOfferService();
   }

   virtual ara::core::Future<OutputprocessReset> processReset( const uint32_t request_id,
                                                               const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType request_type,
                                                               const uint8_t reset_type, const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info ) = 0;
   virtual void cancelReset( const uint32_t request_id )                                                                                                                                = 0;
};

} // namespace skeleton

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_SKELETON_H_INCLUDED
