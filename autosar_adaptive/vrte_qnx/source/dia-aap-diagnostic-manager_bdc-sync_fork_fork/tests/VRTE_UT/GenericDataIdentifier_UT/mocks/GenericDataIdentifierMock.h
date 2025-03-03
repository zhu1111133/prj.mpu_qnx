//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_GENERICDATAIDENTIFIER_UT_MOCKS_GENERICDATAIDENTIFIERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_GENERICDATAIDENTIFIER_UT_MOCKS_GENERICDATAIDENTIFIERMOCK_H_INCLUDED

#include "ara/diag/generic_data_identifier.h"

#include <gmock/gmock.h>

using ::testing::Mock;

// Mock for GenericDataIdentifier
class GenericDataIdentifierMock
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericDataIdentifier( f_specifier )
   {
   }

   MOCK_METHOD(
      ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>,
      Read,
      (
         std::uint16_t dataIdentifier,
         const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler
      ), ( override ) );

   MOCK_METHOD(
      ara::core::Future<void>,
      Write,
      ( std::uint16_t dataIdentifier,
        ara::core::Span<const std::uint8_t> requestData,
        const ara::diag::MetaInfo&,
        ara::diag::CancellationHandler
      ), ( override ) );
};

// Mock that only overwrites the Read()
class GenericDataIdentifierReadOnlyMock
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierReadOnlyMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericDataIdentifier( f_specifier )
   {
   }

   MOCK_METHOD( ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>,
                Read, ( std::uint16_t, const ara::diag::MetaInfo&,
                        ara::diag::CancellationHandler ), ( override ) );
};

#endif // TESTS_VRTE_UT_GENERICDATAIDENTIFIER_UT_MOCKS_GENERICDATAIDENTIFIERMOCK_H_INCLUDED
