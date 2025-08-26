//! @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_GENERICDATAELEMENT_UT_MOCKS_GENERICDATAELEMENTMOCK_H_INCLUDED
#define TESTS_VRTE_UT_GENERICDATAELEMENT_UT_MOCKS_GENERICDATAELEMENTMOCK_H_INCLUDED

#include "bosch/vrte/dia/generic_data_element.h"

using ::testing::_;

// mock for GenericDataElement
class GenericDataElementMock
   : public bosch::vrte::dia::GenericDataElement
{
public:
   GenericDataElementMock( const ara::core::InstanceSpecifier& specifier )
      : GenericDataElement( specifier )
   {
   }

   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::GenericDataElement::OperationOutput>, ReadGenericDataElement, ( const ara::diag::MetaInfo&, ara::diag::CancellationHandler ), ( override ) );
};

#endif // TESTS_VRTE_UT_GENERICDATAELEMENT_UT_MOCKS_GENERICDATAELEMENTMOCK_H_INCLUDED
