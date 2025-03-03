//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#ifndef MOCKS_UDSSERVICEHANDLERWRAPPER_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IUDSSERVICEHANDLERWRAPPER_H_
#define MOCKS_UDSSERVICEHANDLERWRAPPER_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IUDSSERVICEHANDLERWRAPPER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class UdsServiceHandlerWrapperMock
   : public IUdsServiceHandlerWrapper
{
public:
   virtual ~UdsServiceHandlerWrapperMock()
   {
   }

   MOCK_METHOD( void, process, ( dia::vrteplugin::rbdiag::udsservices::IUdsServiceListener * udsServiceListener, ara::core::String araDiagInstanceSpecifier, UdsServiceRequest & udsServiceRequest ) );
   MOCK_METHOD( void, cancel, ( ara::core::String araDiagInstanceSpecifier ) );
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // MOCKS_UDSSERVICEHANDLERWRAPPER_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IUDSSERVICEHANDLERWRAPPER_H_
