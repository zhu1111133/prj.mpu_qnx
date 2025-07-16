//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARAUDSSERVICEHANDLER_UT_MOCKS_ARAUDSSERVICEHANDLERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_ARAUDSSERVICEHANDLER_UT_MOCKS_ARAUDSSERVICEHANDLERMOCK_H_INCLUDED

#include "ara/diag/internal/AraUdsServiceHandler.h"

#include <gmock/gmock.h>

using ::testing::Mock;

// mock for AraUdsServiceHandler
class AraUdsServiceHandlerMock
   : public ara::diag::internal::AraUdsServiceHandler
{
public:
   AraUdsServiceHandlerMock( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier )
      : AraUdsServiceHandler( f_ara_diag_instance_specifier )
   {
   }

   MOCK_METHOD( void, implRegisterHandler, ( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ), ( override ) );
   MOCK_METHOD( void, implOffer, ( ), ( override ) );
   MOCK_METHOD( void, implStopOffer, ( ), ( override ) );

   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, implProcess,
                (
                   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
                   ara::core::Span<const uint8_t> f_requestData,
                   const ara::diag::MetaInfo& f_metaInfo,
                   ara::diag::CancellationHandler f_cancellationHandler
                ), ( override ) );

   const ara::core::InstanceSpecifier& get_ara_diag_instance_specifier()
   {
      return m_ara_diag_instance_specifier;
   }
};

#endif /* TESTS_VRTE_UT_ARAUDSSERVICEHANDLER_UT_MOCKS_ARAUDSSERVICEHANDLERMOCK_H_INCLUDED */
