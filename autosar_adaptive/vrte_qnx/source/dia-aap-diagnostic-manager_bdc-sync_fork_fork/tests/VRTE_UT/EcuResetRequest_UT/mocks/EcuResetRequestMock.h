//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUEST_UT_MOCKS_ECURESETREQUESTMOCK_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUEST_UT_MOCKS_ECURESETREQUESTMOCK_H_INCLUDED

#include <ara/diag/ecu_reset_request.h>

#include <gmock/gmock.h>

/// Mock for EcuResetRequest
class EcuResetRequestMock
   : public ara::diag::EcuResetRequest
{
public:
   EcuResetRequestMock( const ara::core::InstanceSpecifier& specifier )
      : EcuResetRequest( specifier )
   {
   }

   virtual ~EcuResetRequestMock()
   {
   }

   MOCK_METHOD( ara::core::Future<void>, EnableRapidShutdown, (
                   bool,
                   const ara::diag::MetaInfo&,
                   ara::diag::CancellationHandler ), ( override ) );

   MOCK_METHOD( ara::core::Future<void>, RequestReset, (
                   ara::diag::ResetRequestType,
                   ara::core::Optional<uint8_t> id,
                   const ara::diag::MetaInfo&,
                   ara::diag::CancellationHandler ), ( override ) );

   MOCK_METHOD( void, ExecuteReset, ( const ara::diag::MetaInfo& ), ( override ) );
};

#endif // TESTS_VRTE_UT_ECURESETREQUEST_UT_MOCKS_ECURESETREQUESTMOCK_H_INCLUDED
