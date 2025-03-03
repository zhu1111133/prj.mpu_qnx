//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_SECURITYACCESS_UT_MOCKS_SECURITYACCESSMOCK_H_INCLUDED
#define TESTS_VRTE_UT_SECURITYACCESS_UT_MOCKS_SECURITYACCESSMOCK_H_INCLUDED

#include "ara/diag/security_access.h"

#include <gmock/gmock.h>

using ::testing::Mock;

// Mock for SecurityAccess
class SecurityAccessMock
   : public ara::diag::SecurityAccess
{
public:
   SecurityAccessMock( const ara::core::InstanceSpecifier& f_specifier )
      : SecurityAccess{ f_specifier }
   {
   }

   MOCK_METHOD(
      ara::core::Future<ara::core::Span<std::uint8_t>>,
      GetSeed,
      (
         ara::core::Span<const std::uint8_t> f_security_access_data_record,
         const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler f_cancellation_handler
      ), ( override ) );

   MOCK_METHOD(
      ara::core::Future<ara::diag::KeyCompareResultType>,
      CompareKey,
      (
         ara::core::Span<const std::uint8_t> f_key, const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler f_cancellation_handler
      ), ( override ) );
};

#endif /* TESTS_VRTE_UT_SECURITYACCESS_UT_MOCKS_SECURITYACCESSMOCK_H_INCLUDED */
