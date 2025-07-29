//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_UDSSERVICEHANDLERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_UDSSERVICEHANDLERMOCK_H_INCLUDED

#include <gmock/gmock.h>

#include <ara/core/promise.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

class UdsServiceHandlerMock
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler
{
public:
   virtual ~UdsServiceHandlerMock()
   {
   }

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process( uint32_t, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, ara::core::Span<const uint8_t> request_data, const ara::diag::MetaInfo& )
   {
      std::vector<uint8_t> myvector;

      myvector.assign( request_data.begin(), request_data.end() );
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( myvector ) );

      m_promise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>();
      m_promise.set_value( serviceResponse );

      return m_promise.get_future();
   }

   virtual void cancel( uint32_t )
   {
   }

   MOCK_METHOD( void, initRequestId, ( ) );

   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> m_promise;
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif /* TESTS_VRTE_UT_ARACOMUDSSERVICESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_UDSSERVICEHANDLERMOCK_H_INCLUDED */