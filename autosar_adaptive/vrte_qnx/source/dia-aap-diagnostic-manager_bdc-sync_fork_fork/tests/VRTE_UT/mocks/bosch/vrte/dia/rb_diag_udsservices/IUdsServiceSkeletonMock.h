//! @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_IUDSSERVICESKELETONMOCK
#define TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_IUDSSERVICESKELETONMOCK

#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>

#include <gmock/gmock.h>

class IUdsServiceSkeletonMock
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton
{
public:
   IUdsServiceSkeletonMock()
   {
   }

   virtual ~IUdsServiceSkeletonMock()
   {
   }

   MOCK_METHOD2( registerHandler, void ( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> handler ) );
   MOCK_METHOD0( offer, void() );
   MOCK_METHOD0( stopOffer, void() );
};

#endif // include protection
