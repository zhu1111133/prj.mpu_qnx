//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_UDSSERVICEHANDLERWRAPPER_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEHANDLERWRAPPERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_UDSSERVICEHANDLERWRAPPER_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEHANDLERWRAPPERMOCK_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class UdsServiceHandlerWrapperMock
   : public dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper
{
public:
   virtual ~UdsServiceHandlerWrapperMock()
   {
   }

   MOCK_METHOD( void, process, ( dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener * udsServiceListener, ara::core::String araDiagInstanceSpecifier, dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest& udsServiceRequest ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, process, ( ara::core::String araDiagInstanceSpecifier, dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest& udsServiceRequest ) );
   MOCK_METHOD( void, cancel, ( ara::core::String araDiagInstanceSpecifier ) );
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_UDSSERVICEHANDLERWRAPPER_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEHANDLERWRAPPERMOCK_H_INCLUDED
