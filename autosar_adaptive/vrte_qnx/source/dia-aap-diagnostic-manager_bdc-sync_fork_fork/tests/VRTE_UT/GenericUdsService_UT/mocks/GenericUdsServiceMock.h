//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_GENERICUDSSERVICE_UT_MOCKS_GENERICUDSSERVICEMOCK_H_INCLUDED
#define TESTS_VRTE_UT_GENERICUDSSERVICE_UT_MOCKS_GENERICUDSSERVICEMOCK_H_INCLUDED

#include <ara/diag/generic_uds_service.h>

#include <gmock/gmock.h>

using ::testing::Mock;

// Mock for GenericUDSService
class GenericUDSServiceMock
   : public ara::diag::GenericUDSService
{
public:
   GenericUDSServiceMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericUDSService( f_specifier )
   {
   }

   MOCK_METHOD(
      ara::core::Future<OperationOutput>,
      HandleMessage,
      (
         std::uint8_t f_sid,
         ara::core::Span<const std::uint8_t> f_request_data,
         const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler f_cancellation_handler
      ), ( override ) );
};

#endif // TESTS_VRTE_UT_GENERICUDSSERVICE_UT_MOCKS_GENERICUDSSERVICEMOCK_H_INCLUDED
