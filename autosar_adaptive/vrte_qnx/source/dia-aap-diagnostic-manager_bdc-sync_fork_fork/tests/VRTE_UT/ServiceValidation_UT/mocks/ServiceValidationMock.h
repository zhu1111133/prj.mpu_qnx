//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_SERVICEVALIDATION_UT_MOCKS_SERVICEVALIDATIONMOCK_H_INCLUDED
#define TESTS_VRTE_UT_SERVICEVALIDATION_UT_MOCKS_SERVICEVALIDATIONMOCK_H_INCLUDED

#include "ara/diag/service_validation.h"

#include <gmock/gmock.h>

using ::testing::Mock;

// Mock for ServiceValidation
class ServiceValidationMock
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationMock( const ara::core::InstanceSpecifier& specifier )
      : ServiceValidation( specifier )
   {
   }

   MOCK_METHOD(
      ara::core::Future<void>,
      Validate,
      (
         ara::core::Span<const std::uint8_t> request_data,
         const ara::diag::MetaInfo&
      ), ( override ) );

   MOCK_METHOD(
      ara::core::Future<void>,
      Confirmation,
      (
         ara::diag::ConfirmationStatusType,
         const ara::diag::MetaInfo&
      ), ( override ) );
};

#endif // TESTS_VRTE_UT_SERVICEVALIDATION_UT_MOCKS_SERVICEVALIDATIONMOCK_H_INCLUDED
