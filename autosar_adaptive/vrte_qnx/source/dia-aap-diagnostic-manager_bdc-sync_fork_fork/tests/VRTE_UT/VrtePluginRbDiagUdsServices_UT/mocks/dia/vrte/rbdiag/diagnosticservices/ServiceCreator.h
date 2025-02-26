//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED
#define TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED

#include "aradiagd_flatcfg_generated.h"
#include <dia/vrte/rbdiag/diagnosticservices/AbstractServiceFactory.h>
#include <dia_types.h>

#include "gmock/gmock.h"

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

/// @brief Mock implementation of ServiceCreator class.
class ServiceCreator
{
public:
   MOCK_METHOD0( activateServices, dia::tDiaResult() );
   MOCK_METHOD0( deactivateServices, dia::tDiaResult() );
   MOCK_METHOD2( createServices, dia::tDiaResult( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices&, AbstractServiceFactory& ) );
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SERVICECREATOR_H_INCLUDED
