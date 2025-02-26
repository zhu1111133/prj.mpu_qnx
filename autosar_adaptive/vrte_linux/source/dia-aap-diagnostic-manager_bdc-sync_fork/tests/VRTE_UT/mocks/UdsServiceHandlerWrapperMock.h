//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#ifndef UDS_SERVICEHANDLERWRAPPERMOCK_H_INCLUDED
#define UDS_SERVICEHANDLERWRAPPERMOCK_H_INCLUDED

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>

class UdsServiceHandlerWrapperMock
   : public dia::vrteplugin::rbdiag::udsservices::IUdsServiceHandlerWrapper
{
public:
   virtual ~UdsServiceHandlerWrapperMock()
   {
   }

   MOCK_METHOD4( process, void ( dia::vrteplugin::rbdiag::udsservices::IUdsServiceListener * udsServiceListener, ara::core::String ara_diag_instance_specifier, UdsServiceRequest & udsServiceRequest ) );
   MOCK_METHOD1( cancel, void ( ara::core::String ara_diag_instance_specifier ) );
};

#endif // include protection
